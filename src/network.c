#include "include/network.h"

#include <raylib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>



int socket_tcp;
int socket_udp;



// Defining constants
//--------------------------------------------------------------------------------------------------
#define ERR_SIZE 256



// Defining enums
//--------------------------------------------------------------------------------------------------
typedef enum {
    NET_ERR_GETADDRINFO = -1,
    NET_ERR_BIND = -2,
} NetErrorCode;




// Defining functions
//--------------------------------------------------------------------------------------------------
static int BindSocket(const char* port, int socktype);
static const char* HandleNetworkError(NetErrorCode error_code);



const char* NetworkSetup()
{
    socket_tcp = BindSocket(TCP_PORT, SOCK_STREAM);
    if (socket_tcp < 0) return HandleNetworkError(socket_tcp);

    socket_udp = BindSocket(UDP_PORT, SOCK_DGRAM);
    if (socket_udp < 0) return HandleNetworkError(socket_udp);

    return "";
}


static int BindSocket(const char* port, int socktype)
{
    struct addrinfo hints, *addrs;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = socktype;
    hints.ai_flags = AI_PASSIVE;

    int status;
    if ((status = getaddrinfo(NULL, port, &hints, &addrs)) != 0)
        return NET_ERR_GETADDRINFO;

    int sfd;
    struct addrinfo *ai;
    for (ai = addrs; ai != NULL; ai = ai->ai_next)
    {
        sfd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);

        if (sfd == -1)
            continue;

        if (bind(sfd, ai->ai_addr, ai->ai_addrlen) != -1)
            break; // Success

        close(sfd);
    }

    freeaddrinfo(addrs);

    if (ai == NULL)
        return NET_ERR_BIND;

    return sfd;
}


static const char* HandleNetworkError(NetErrorCode error_code)
{
    switch (error_code) {
    default:
    case NET_ERR_GETADDRINFO:
        return "Got error in getaddrinfo\n";
    case NET_ERR_BIND:
        return "Couldn't bind\n";
    }
}


void NetworkClose()
{
    close(socket_tcp);
    close(socket_udp);
}
