/* The Vita has no UNIX sockets: the address type, so code that asks for one compiles (socket() refuses it). */
#ifndef TTYD_VITA_SYS_UN_H
#define TTYD_VITA_SYS_UN_H
#include <sys/socket.h>
struct sockaddr_un {
    sa_family_t sun_family;
    char sun_path[108];
};
#endif
