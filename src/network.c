#include "include/network.h"

#include <raylib.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <curl/curl.h>



// Defining constants
//--------------------------------------------------------------------------------------------------
#define TCP_PORT "2006"
#define UDP_PORT "2007"
#define LISTEN_BACKLOG 10



// Defining enums
//--------------------------------------------------------------------------------------------------
typedef enum {
    NET_ERR_GETADDRINFO = -1,
    NET_ERR_BIND = -2,
    NET_ERR_LISTEN = -3,
    NET_ERR_CURL_EASY_INIT = -4,
} NetErrorCode;



// Defining global variables
//--------------------------------------------------------------------------------------------------
const char* server_code;
static int socket_tcp;
static int socket_udp;
static CURL *curl;
static int clients_tcp[LISTEN_BACKLOG];
static int clients_udp[LISTEN_BACKLOG];
static const char* urls[] = {
    "https://api64.ipify.org",
    "https://ipecho.net/plain",
    "https://checkip.amazonaws.com"
};
static const int url_number = sizeof(urls) / sizeof(char*);



// Defining functions
//--------------------------------------------------------------------------------------------------
static int BindSocket(const char* port, int socktype);
static size_t WriteIpData(char *buffer, size_t size, size_t nmemb, void *userp);
static char* ServerIpToCode(char ip[]);
static char* CodeToServerIp(char code[]);



//--------------------------------------------------------------------------------------------------
// Declaring functions
//--------------------------------------------------------------------------------------------------
// Network setup/close
//--------------------------------------------------------------------------------------------------
int NetworkSetup()
{
    TraceLog(LOG_INFO, "NetworkSetup: setting up network");

    socket_tcp = BindSocket(TCP_PORT, SOCK_STREAM);
    if (socket_tcp < 0) return socket_tcp;

    socket_udp = BindSocket(UDP_PORT, SOCK_DGRAM);
    if (socket_udp < 0) return socket_udp;

    curl = curl_easy_init();
    if (curl == NULL)
        return NET_ERR_CURL_EASY_INIT;

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteIpData);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_IPRESOLVE, CURL_IPRESOLVE_V4);

    return 0;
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


void NetworkClose()
{
    TraceLog(LOG_INFO, "NetworkClose: closing network");

    curl_easy_cleanup(curl);

    close(socket_tcp);
    close(socket_udp);
}


const char* NetworkErrorInfo(int error_code)
{
    switch (error_code) {
    case NET_ERR_GETADDRINFO:
        return "Error in getaddrinfo\n";
    case NET_ERR_BIND:
        return "Error in bind\n";
    case NET_ERR_LISTEN:
        return "Error in listen\n";
    case NET_ERR_CURL_EASY_INIT:
        return "Error in curl_easy_init\n";
    default:
        return "";
    }
}


// Client server
//--------------------------------------------------------------------------------------------------
static size_t WriteIpData(char *buffer, size_t size, size_t nmemb, void *userp)
{
    server_code = ServerIpToCode(buffer);
    // server_code = CodeToServerIp(ServerIpToCode(buffer));
    return size * nmemb;
}


static char* ServerIpToCode(char ip[])
{
    for(size_t i=0,c=1L;i<strlen(ip)-1L;c+=++i){ip[i]=(char)((size_t)ip[i]+c);}return ip;
}


static char* CodeToServerIp(char code[])
{
    for(size_t i=0,c=1L;i<strlen(code)-1L;c+=++i){code[i]=(char)((size_t)code[i]-c);}return code;
}


const char* GenConnectionCode()
{
    CURLcode result = curl_easy_perform(curl);
    for (int i = 0; i < url_number; ++i)
    {
        curl_easy_setopt(curl, CURLOPT_URL, urls[i]);
        result = curl_easy_perform(curl);

        if (result == CURLE_OK)
            break;
    }

    if (result != CURLE_OK)
        return TextFormat("Curl request failed: %s\n", curl_easy_strerror(result));

    return "";
}


int StartServer()
{
    if (listen(socket_tcp, LISTEN_BACKLOG) == -1)
        return NET_ERR_LISTEN;

    if (listen(socket_udp, LISTEN_BACKLOG) == -1)
        return NET_ERR_LISTEN;

    return 0;
}


void StopServer()
{
    close(socket_tcp);
    close(socket_udp);

    for (int i = 0; i < LISTEN_BACKLOG; ++i)
    {
        close(clients_tcp[i]);
        close(clients_udp[i]);
    }
}
