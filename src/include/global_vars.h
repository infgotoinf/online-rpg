#ifndef GLOBAL_VARS_H
#define GLOBAL_VARS_H

#include <stdbool.h>



// Defining constants
//--------------------------------------------------------------------------------------------------
#define WINDOW_WIDTH 1440
#define WINDOW_HEIGHT 810
#define FPS 60

#define GUI_TEXT_SIZE 20
#define GUI_TEXT_MARGIN 10



// Defining enums
//--------------------------------------------------------------------------------------------------
typedef enum {
    NET_ERR_GETADDRINFO = -1,
    NET_ERR_BIND = -2,
    NET_ERR_LISTEN = -3,
    NET_ERR_CURL_EASY_INIT = -4,
    NET_ERR_CONNECT = -5,

    DB_ERR_OPEN = -10,
    DB_ERR_CREATE_TEBLE = -11,
    DB_ERR_ADD_USR = -12,
    DB_ERR_SELECT_USR = -13,
} ErrorCode;



// Defining global variables
//--------------------------------------------------------------------------------------------------
extern bool window_should_close;



#endif // GLOBAL_VARS_H
