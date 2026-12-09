#ifndef DB_H
#define DB_H



int DbSetup(void);

void DbClose(void);

int CheckUserExists(const char* username, const char* password);

int AddUser(const char* username, const char* password);

void LogOutUser(void);

void LogInUser(void);



// Defining enums
//--------------------------------------------------------------------------------------------------
typedef enum {
    EXISTS,
    DOESNT_EXIST,
    IS_LOGGED_IN,
} CheckUserExistsCode;



// Defining global variables
//--------------------------------------------------------------------------------------------------
extern const char* users_username;



#endif // DB_H
