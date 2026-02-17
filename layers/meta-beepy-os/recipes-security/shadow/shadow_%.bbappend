EXTRA_USERS_PARAMS = "\
    useradd -p '\$6\$salt\$hash' beepy; \
    usermod -a -G wheel,audio,video beepy; \
"

# openssl passwd -6