#ifndef NETWORK_H
#define NETWORK_H



int NetworkSetup();

void NetworkClose();

const char* NetworkErrorInfo(int error_code);

const char* GenConnectionCode();

int StartServer();

void StopServer();

int ConnectToServer(char* code);

void DisconnectFromServer();



// Defining global variables
//--------------------------------------------------------------------------------------------------
extern const char* server_code;



#endif // NETWORK_H
