#ifndef NETWORK_H
#define NETWORK_H



const char* NetworkSetup();

void NetworkClose();



// Defining constants
//--------------------------------------------------------------------------------------------------
#define TCP_PORT "2006"
#define UDP_PORT "2007"



// Defining global variables
//--------------------------------------------------------------------------------------------------
extern int socket_tcp;
extern int socket_udp;



#endif // NETWORK_H
