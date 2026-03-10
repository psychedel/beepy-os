#PACKAGECONFIG:remove = "x11"
#PACKAGECONFIG:append:class-target = " wayland alsa opengl kmsdrm"
#PACKAGECONFIG:remove:class-nativesdk = " wayland"

#PACKAGECONFIG:remove:class-target = " x11 pulseaudio pipewire"
#PACKAGECONFIG:remove:class-nativesdk = " wayland alsa pulseaudio"
#PACKAGECONFIG:append:class-target = " wayland alsa opengl kmsdrm"

PACKAGECONFIG:remove:class-target = " x11 pulseaudio pipewire"
PACKAGECONFIG:remove:class-nativesdk = " wayland alsa pulseaudio"
PACKAGECONFIG:append = " wayland alsa opengl gles2"
#PACKAGECONFIG:remove = " x11"
