#include "include/db.h"

#include <string.h>
#include <unistd.h>

#include <raylib.h>
#include <sqlite3.h>

#include "include/global_vars.h"



// Defining global variables
//--------------------------------------------------------------------------------------------------
const char* users_username = NULL;
static sqlite3* db = NULL;



// Defining functions
//--------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------
// Declaring functions
//--------------------------------------------------------------------------------------------------
// Db setup/close
//--------------------------------------------------------------------------------------------------
int DbSetup(void)
{
    TraceLog(LOG_INFO, "DbSetup: setting up database");

    if (sqlite3_open_v2("game_data.db", &db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, NULL) != SQLITE_OK)
        return DB_ERR_OPEN;

    const char* create_person_table = "CREATE TABLE IF NOT EXISTS Users("
                                      "username TEXT PRIMARY KEY        NOT NULL,"
                                      "password              TEXT       NOT NULL,"
                                      "color        UNSIGNED TINYINT(3) NOT NULL,"
                                      "is_logged_in          BOOL       NOT NULL);";

    char* error_msg;
    int status = sqlite3_exec(db, create_person_table, NULL, 0, &error_msg);
    if (status != SQLITE_OK) {
        TraceLog(LOG_ERROR, "DbSetup: %s", error_msg);
        sqlite3_free(error_msg);
        return DB_ERR_CREATE_TEBLE;
    }

    return 0;
}


void DbClose(void)
{
    TraceLog(LOG_INFO, "DbClose: closing database");

    LogOutUser();

    sqlite3_close(db);
}


// User management
//--------------------------------------------------------------------------------------------------
void LogOutUser(void)
{
    if (users_username != NULL)
    {
        const char* create_person_table = TextFormat("UPDATE Users "
                                                     "SET is_logged_in = 'FALSE' AND "
                                                     "WHERE username = '%s';", users_username);

        sqlite3_exec(db, create_person_table, NULL, NULL, NULL);
        users_username = NULL;
    }
}


void LogInUser(void)
{
    if (users_username != NULL)
    {
        const char* create_person_table = TextFormat("UPDATE Users "
                                                     "SET is_logged_in = 'TRUE' AND "
                                                     "WHERE username = '%s';", users_username);

        sqlite3_exec(db, create_person_table, NULL, NULL, NULL);
    }
}


static int Callback(void* data, int argc, char** argv, char** azColName)
{
    char** callback_return = (char**)data;
    *callback_return = argv[0] ? argv[0] : "";

    return 0;
}


int CheckUserExists(const char* username, const char* password)
{
    const char* create_person_table = TextFormat("SELECT is_logged_in FROM Users WHERE "
                                                 "Username = '%s' AND "
                                                 "Password = '%s';", username, password);

    char* error_msg = NULL;
    char* callback_return = NULL;
    int status = sqlite3_exec(db, create_person_table, Callback, &callback_return, &error_msg);
    if (status != SQLITE_OK) {
        TraceLog(LOG_ERROR, "CkeckUserExists: %s", error_msg);
        sqlite3_free(error_msg);
        return DB_ERR_SELECT_USR;
    }

    if (callback_return == NULL || strlen(callback_return) == 0)
        return DOESNT_EXIST;

    if (TextToInteger(callback_return))
        return IS_LOGGED_IN;
    else
        return EXISTS;
}


int AddUser(const char* username, const char* password)
{
    const char* create_person_table = TextFormat("INSERT INTO Users VALUES("
                                                 "'%s', '%s', '%d %d %d', TRUE);"
                                               , username, password
                                                , GetRandomValue(0, 5) * 50
                                                , GetRandomValue(0, 5) * 50
                                                , GetRandomValue(0, 5) * 50);

    char* error_msg;
    int status = sqlite3_exec(db, create_person_table, NULL, 0, &error_msg);
    if (status != SQLITE_OK) {
        TraceLog(LOG_ERROR, "AddUser: %s", error_msg);
        sqlite3_free(error_msg);
        return DB_ERR_ADD_USR;
    }

    return 0;
}
