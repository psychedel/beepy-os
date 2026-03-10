/*
 * fixradiotap - normalize nexmon BCM43430 radiotap headers in pcap files
 *
 * Nexmon firmware for BCM43430A1 produces malformed radiotap headers:
 *   - it_len may be zero (firmware bug in some versions)
 *   - it_present has vendor namespace bit (bit 29) set, causing aircrack-ng,
 *     aireplay-ng and wireshark to skip/misparse almost all frames
 *   - Extended present bitmask words (bit 31 set) may follow
 *
 * This tool reads a DLT_IEEE802_11_RADIO pcap, strips the nexmon radiotap
 * header from each frame and replaces it with a minimal valid 8-byte header,
 * leaving the 802.11 frame data intact.  Output is suitable for aircrack-ng,
 * aireplay-ng, wireshark, etc.
 *
 * Usage: fixradiotap input.pcap output.pcap
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <endian.h>

#define DLT_IEEE802_11_RADIO 127
#define PCAP_MAGIC           0xa1b2c3d4
#define PCAP_MAGIC_SWAP      0xd4c3b2a1
#define MAX_PKT              65536

struct pcap_file_hdr {
    uint32_t magic;
    uint16_t version_major;
    uint16_t version_minor;
    int32_t  thiszone;
    uint32_t sigfigs;
    uint32_t snaplen;
    uint32_t linktype;
};

struct pcap_pkt_hdr {
    uint32_t ts_sec;
    uint32_t ts_usec;
    uint32_t caplen;
    uint32_t origlen;
};

/* Read exactly n bytes, return 0 on EOF/error */
static int readn(FILE *f, void *buf, size_t n)
{
    return fread(buf, 1, n, f) == n ? 1 : 0;
}

static uint16_t le16(const uint8_t *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint32_t swap32(uint32_t v)
{
    return ((v & 0xff) << 24) | (((v >> 8) & 0xff) << 16) |
           (((v >> 16) & 0xff) << 8) | (v >> 24);
}

static uint32_t u32_from_ph(uint32_t v, int swap)
{
    return swap ? swap32(v) : v;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.pcap output.pcap\n", argv[0]);
        return 1;
    }

    FILE *fin = fopen(argv[1], "rb");
    if (!fin) { perror(argv[1]); return 1; }

    FILE *fout = fopen(argv[2], "wb");
    if (!fout) { perror(argv[2]); fclose(fin); return 1; }

    struct pcap_file_hdr fh;
    if (!readn(fin, &fh, sizeof(fh))) {
        fprintf(stderr, "Failed to read pcap global header\n");
        return 1;
    }

    int swap = 0;
    if (fh.magic == PCAP_MAGIC_SWAP) {
        swap = 1;
    } else if (fh.magic != PCAP_MAGIC) {
        fprintf(stderr, "Not a pcap file (magic=0x%08x)\n", fh.magic);
        return 1;
    }

    uint32_t linktype = u32_from_ph(fh.linktype, swap);
    if (linktype != DLT_IEEE802_11_RADIO) {
        fprintf(stderr, "linktype=%u, expected %u (DLT_IEEE802_11_RADIO)\n",
                linktype, DLT_IEEE802_11_RADIO);
        return 1;
    }

    fwrite(&fh, sizeof(fh), 1, fout);

    static uint8_t buf[MAX_PKT];
    int total = 0, fixed = 0, dropped = 0;

    struct pcap_pkt_hdr ph;
    while (readn(fin, &ph, sizeof(ph))) {
        uint32_t caplen  = u32_from_ph(ph.caplen, swap);
        uint32_t origlen = u32_from_ph(ph.origlen, swap);

        if (caplen > MAX_PKT) {
            fprintf(stderr, "Packet %d: caplen=%u > %d, skipping\n",
                    total + 1, caplen, MAX_PKT);
            fseek(fin, caplen, SEEK_CUR);
            dropped++;
            continue;
        }

        if (!readn(fin, buf, caplen)) {
            fprintf(stderr, "Truncated pcap at packet %d\n", total + 1);
            break;
        }

        total++;

        if (caplen < 8) {
            /* Too short to even have a radiotap header — write unchanged */
            fwrite(&ph, sizeof(ph), 1, fout);
            fwrite(buf, 1, caplen, fout);
            continue;
        }

        /* Parse radiotap header (always little-endian regardless of pcap swap) */
        uint16_t it_len     = le16(buf + 2);
        uint32_t it_present = le32(buf + 4);

        /*
         * Nexmon fix decision:
         *  1. it_len == 0 → firmware bug, can't locate 802.11 frame
         *  2. it_len > caplen → malformed, 802.11 data would be past packet end
         *  3. Vendor namespace bit (bit 29 of any present word) → unknown to tools
         *  4. Any extended present word (bit 31 set) → may confuse some tools
         *
         * If any condition triggers, rebuild with minimal radiotap.
         * Otherwise pass the frame through unchanged.
         */
        int needs_fix = 0;

        if (it_len == 0 || it_len > caplen)
            needs_fix = 1;

        if (!needs_fix) {
            /* Walk extension chain (bit 31 of each present word = more follows) */
            uint32_t pw = it_present;
            uint32_t pw_off = 4;
            while (pw & (1u << 31)) {
                if (pw & (1u << 29)) { needs_fix = 1; break; }
                pw_off += 4;
                if (pw_off + 4 > it_len) break;
                pw = le32(buf + pw_off);
            }
            if (pw & (1u << 29))
                needs_fix = 1;
        }

        if (!needs_fix) {
            fwrite(&ph, sizeof(ph), 1, fout);
            fwrite(buf, 1, caplen, fout);
            continue;
        }

        fixed++;

        /*
         * If it_len was bogus, we can't reliably locate the 802.11 frame.
         * For nexmon BCM43430 the typical header is 8..24 bytes; if it_len
         * is >= 8 and <= caplen we trust it.  Otherwise drop the packet.
         */
        if (it_len == 0 || it_len > caplen) {
            /* Try a fallback: nexmon on BCM43430 often uses it_len=8 */
            if (caplen >= 8)
                it_len = 8;
            else {
                dropped++;
                fixed--;
                continue;
            }
        }

        uint8_t  *dot11     = buf + it_len;
        uint32_t  dot11_len = caplen - it_len;

        if (dot11_len < 2) {
            /* 802.11 frame too short after stripping radiotap */
            dropped++;
            fixed--;
            continue;
        }

        /* Minimal valid 8-byte radiotap header, no fields present */
        uint8_t  new_rt[8] = { 0, 0, 8, 0, 0, 0, 0, 0 };
        uint32_t new_caplen  = 8 + dot11_len;
        uint32_t new_origlen = (origlen > caplen) ?
                               origlen - it_len + 8 : new_caplen;

        struct pcap_pkt_hdr new_ph = ph;
        if (swap) {
            new_ph.caplen  = swap32(new_caplen);
            new_ph.origlen = swap32(new_origlen);
        } else {
            new_ph.caplen  = new_caplen;
            new_ph.origlen = new_origlen;
        }

        fwrite(&new_ph, sizeof(new_ph), 1, fout);
        fwrite(new_rt, 1, 8, fout);
        fwrite(dot11, 1, dot11_len, fout);
    }

    fclose(fin);
    fclose(fout);

    fprintf(stderr, "fixradiotap: %d packets, %d fixed, %d dropped\n",
            total, fixed, dropped);
    return 0;
}
