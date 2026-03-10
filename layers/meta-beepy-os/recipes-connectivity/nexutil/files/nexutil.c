/*
 * nexutil - send nexmon ioctls to the brcmfmac nexmon kernel patch
 * via NETLINK_USER (family 31).
 *
 * Usage:
 *   nexutil -m <mode>   set WLC_SET_MONITOR
 *     0 = disabled
 *     1 = 802.11 frames (no radiotap)
 *     2 = 802.11 frames with radiotap headers  <-- use this
 *     5 = UDP encapsulation (legacy nexmon)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <errno.h>
#include <sys/socket.h>
#include <linux/netlink.h>

#define NETLINK_USER        31
#define NEXUDP_IOCTL         0

#define WLC_GET_MONITOR    107  /* BRCMF_C_GET_MONITOR */
#define WLC_SET_MONITOR    108  /* BRCMF_C_SET_MONITOR */

struct nexudp_header {
    char nex[3];
    char type;
    int  securitycookie;
} __attribute__((packed));

struct nexudp_ioctl_header {
    struct nexudp_header nexudphdr;
    unsigned int cmd;
    unsigned int set;
    char payload[];
} __attribute__((packed));

static int nl_sock = -1;

static int nexmon_open(void)
{
    struct sockaddr_nl addr;

    nl_sock = socket(AF_NETLINK, SOCK_RAW, NETLINK_USER);
    if (nl_sock < 0) {
        perror("socket(NETLINK_USER)");
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.nl_family = AF_NETLINK;
    addr.nl_pid    = getpid();

    if (bind(nl_sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(nl_sock);
        nl_sock = -1;
        return -1;
    }
    return 0;
}

static void nexmon_close(void)
{
    if (nl_sock >= 0) {
        close(nl_sock);
        nl_sock = -1;
    }
}

static int nexmon_cmd(unsigned int cmd, unsigned int is_set,
                      void *payload, size_t payload_len)
{
    size_t hdr_len  = sizeof(struct nexudp_ioctl_header);
    size_t data_len = hdr_len + payload_len;
    size_t nlmsg_sz = NLMSG_LENGTH(data_len);

    struct nlmsghdr          *nlh = calloc(nlmsg_sz, 1);
    struct nexudp_ioctl_header *h;
    struct sockaddr_nl dst = { .nl_family = AF_NETLINK };
    struct iovec  iov  = { nlh, nlmsg_sz };
    struct msghdr msg  = {
        .msg_name    = &dst,
        .msg_namelen = sizeof(dst),
        .msg_iov     = &iov,
        .msg_iovlen  = 1,
    };
    char ack[256];
    int  ret;

    if (!nlh) return -ENOMEM;

    nlh->nlmsg_len   = nlmsg_sz;
    nlh->nlmsg_pid   = getpid();
    nlh->nlmsg_flags = 0;

    h = (struct nexudp_ioctl_header *)NLMSG_DATA(nlh);
    memcpy(h->nexudphdr.nex, "NEX", 3);
    h->nexudphdr.type          = NEXUDP_IOCTL;
    h->nexudphdr.securitycookie = 0;
    h->cmd = cmd;
    h->set = is_set;
    if (payload && payload_len)
        memcpy(h->payload, payload, payload_len);

    ret = sendmsg(nl_sock, &msg, 0);
    free(nlh);

    if (ret < 0) {
        perror("sendmsg");
        return -1;
    }

    recv(nl_sock, ack, sizeof(ack), 0);
    return 0;
}

static void usage(const char *prog)
{
    fprintf(stderr,
        "Usage: %s -m <mode>\n"
        "  -m <mode>  WLC_SET_MONITOR value:\n"
        "               0  disabled\n"
        "               1  802.11 (no radiotap)\n"
        "               2  radiotap (recommended)\n"
        "               5  UDP encapsulation\n"
        "  -g         get current monitor mode\n"
        "  -h         this help\n",
        prog);
}

int main(int argc, char *argv[])
{
    int opt;
    int mode     = -1;
    int do_get   = 0;

    while ((opt = getopt(argc, argv, "m:gh")) != -1) {
        switch (opt) {
        case 'm': mode   = atoi(optarg); break;
        case 'g': do_get = 1;            break;
        case 'h': usage(argv[0]);        return 0;
        default:  usage(argv[0]);        return 1;
        }
    }

    if (mode < 0 && !do_get) {
        usage(argv[0]);
        return 1;
    }

    if (nexmon_open() < 0)
        return 1;

    if (do_get) {
        int val = 0;
        char ack[256];
        struct nlmsghdr *nlh_rx;
        struct nexudp_ioctl_header *resp;

        /* Send GET request; nexmon_cmd already called recv() internally
         * but discarded the payload. Re-open the socket to capture it. */
        nexmon_close();
        if (nexmon_open() < 0) return 1;
        {
            size_t hdr_len  = sizeof(struct nexudp_ioctl_header);
            size_t data_len = hdr_len + sizeof(val);
            size_t nlmsg_sz = NLMSG_LENGTH(data_len);
            struct nlmsghdr *nlh = calloc(nlmsg_sz, 1);
            struct nexudp_ioctl_header *h;
            struct sockaddr_nl dst = { .nl_family = AF_NETLINK };
            struct iovec  iov  = { nlh, nlmsg_sz };
            struct msghdr msg  = {
                .msg_name    = &dst,
                .msg_namelen = sizeof(dst),
                .msg_iov     = &iov,
                .msg_iovlen  = 1,
            };
            nlh->nlmsg_len   = nlmsg_sz;
            nlh->nlmsg_pid   = getpid();
            nlh->nlmsg_flags = 0;
            h = (struct nexudp_ioctl_header *)NLMSG_DATA(nlh);
            memcpy(h->nexudphdr.nex, "NEX", 3);
            h->nexudphdr.type          = NEXUDP_IOCTL;
            h->nexudphdr.securitycookie = 0;
            h->cmd = WLC_GET_MONITOR;
            h->set = 0;
            memcpy(h->payload, &val, sizeof(val));
            sendmsg(nl_sock, &msg, 0);
            free(nlh);
        }
        recv(nl_sock, ack, sizeof(ack), 0);
        nlh_rx = (struct nlmsghdr *)ack;
        resp   = (struct nexudp_ioctl_header *)NLMSG_DATA(nlh_rx);
        memcpy(&val, resp->payload, sizeof(val));
        printf("monitor mode: %d\n", val);
    } else {
        if (nexmon_cmd(WLC_SET_MONITOR, 1, &mode, sizeof(mode)) < 0) {
            fprintf(stderr, "Failed to set monitor mode %d\n", mode);
            nexmon_close();
            return 1;
        }
        printf("monitor mode set to %d\n", mode);
    }

    nexmon_close();
    return 0;
}
