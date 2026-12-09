#include "include/game.h"

#include <string.h>

#include <raylib.h>
#include <raygui.h>

#include "include/global_vars.h"
#include "include/network.h"
#include "include/db.h"



// Defining enums
//--------------------------------------------------------------------------------------------------
typedef enum {
    LOGIN_SCREEN,
    MAIN_MENU,
    LOBBY_JOIN,
    GAME,
} WindowCode;



// Defining global variables
//--------------------------------------------------------------------------------------------------
static Texture logo;
static WindowCode current_window = LOGIN_SCREEN;
static const char* error_info = "";



// Defining functions
//--------------------------------------------------------------------------------------------------
static void GameLoad(void);
static void GameUnload(void);
static void DrawErrors(void);
static void DrawWait(void);
static void DrawLoginScreen(void);
static void DrawMainMenu(void);
static void DrawLobbyJoin(void);
static void DrawGame(void);



//--------------------------------------------------------------------------------------------------
// Declaring functions
//--------------------------------------------------------------------------------------------------
// Game setup/close
//--------------------------------------------------------------------------------------------------
void GameSetup(void)
{
    TraceLog(LOG_INFO, "GameSetup: setting up the game");

    error_info = ErrorInfo(NetworkSetup());

    error_info = ErrorInfo(DbSetup());

    // Configuration and initialisation
    //----------------------------------------------------------------------------------------------
    // Set window config flags
    SetConfigFlags(
            FLAG_VSYNC_HINT          // Try enabling V-Sync on GPU
            | FLAG_WINDOW_HIGHDPI    // Support HighDPI
            | FLAG_MSAA_4X_HINT      // Try enabling MSAA 4x (smoothes image, but may cause issues)
            // | FLAG_FULLSCREEN_MODE   // Run program in fullscreen
            // | FLAG_WINDOW_RESIZABLE  // Allow resizable window
            // | FLAG_WINDOW_ALWAYS_RUN // Allow windows running while minimized
            // | FLAG_WINDOW_MINIMIZED  // Minimize window (iconify)
            // | FLAG_WINDOW_MAXIMIZED  // Maximize window (expanded to monitor)
    );

    // Create the window and OpenGL context
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "UwU Online MMO");

    // Set text size for raygui elements
    GuiSetStyle(DEFAULT, TEXT_SIZE, GUI_TEXT_SIZE);

    GameLoad();
}


void GameClose(void)
{
    TraceLog(LOG_INFO, "GameClose: closing the game");

    NetworkClose();

    DbClose();

    GameUnload();
    // Destroy the window and cleanup the OpenGL context
    CloseWindow();
}


static void GameLoad(void)
{
    // Loading textures
    //----------------------------------------------------------------------------------------------
    logo = LoadTexture("assets/logo.png");
    if (!IsTextureValid(logo)) {
        TraceLog(LOG_ERROR, "Couldn't load Texture!");
    }
}


static void GameUnload(void)
{
    // Cleanup
    //----------------------------------------------------------------------------------------------
    // Unload textures
    UnloadTexture(logo);
}


// Game loop
//--------------------------------------------------------------------------------------------------
void UpdateDrawFrame(void)
{
    BeginDrawing();
        switch (current_window) {
        case LOGIN_SCREEN:
            DrawLoginScreen();
            break;
        default:
        case MAIN_MENU:
            DrawMainMenu();
            break;
        case LOBBY_JOIN:
            DrawLobbyJoin();
            break;
        case GAME:
            DrawGame();
            break;
        }
        DrawErrors();

        if (GuiButton((Rectangle){ WINDOW_WIDTH - GUI_TEXT_SIZE - GUI_TEXT_MARGIN * 2
                                 , GUI_TEXT_MARGIN
                                 , GUI_TEXT_SIZE + GUI_TEXT_MARGIN, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                     , "#113#"))
        {
            window_should_close = true;
        }

    EndDrawing();
}



const char* ErrorInfo(int error_code)
{
    const char* error_messege;
    switch (error_code) {
    case NET_ERR_GETADDRINFO:
        error_messege = "Error in getaddrinfo\n";
        break;
    case NET_ERR_BIND:
        error_messege = "Error in bind\n";
        break;
    case NET_ERR_LISTEN:
        error_messege = "Error in listen\n";
        break;
    case NET_ERR_CURL_EASY_INIT:
        error_messege = "Error in curl_easy_init\n";
        break;
    case NET_ERR_CONNECT:
        error_messege = "Error in connect\n";
        break;
    case DB_ERR_OPEN:
        error_messege = "Error in sqlite3_open_v2\n";
        break;
    case DB_ERR_CREATE_TEBLE:
        error_messege = "Error in sqlite3_exec while creating table\n";
        break;
    default:
        return "";
    }

    TraceLog(LOG_ERROR, "ErrorInfo: %s", error_messege);
    return error_messege;
}



static void DrawErrors(void)
{
    if (strlen(error_info))
        DrawText(error_info, 20, WINDOW_HEIGHT - 30 - (GUI_TEXT_SIZE + GUI_TEXT_MARGIN), GUI_TEXT_SIZE, RED);
}


static void DrawWait(void)
{
    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0,0,55,200});
    DrawText("Wait...", (WINDOW_WIDTH - MeasureText("Wait...", GUI_TEXT_SIZE)) * 0.5f
                      , WINDOW_HEIGHT * 0.5f, GUI_TEXT_SIZE * 2, BLUE);
    EndDrawing(); // Ugly hack to update screen so the text draws while it "genereting connection code"
                  // With this thing it should be drawn last, that makes it very ugly and bad, but does the job
}


static void DrawLoginScreen(void)
{
    ClearBackground(DARKBLUE);

    static bool show_account_create_window = false;
    if (show_account_create_window)
        GuiSetState(STATE_DISABLED);

    static bool error_user_is_logged_in = false;
    static bool username_text_box_edit_mode = false;
    static bool password_text_box_edit_mode = false;
    static char username_buffer[32];
    static char password_buffer[32];
    static const float TEXTBOX_SIZE_X = GUI_TEXT_SIZE * 16;
    static const float TEXTBOX_SIZE_Y = GUI_TEXT_SIZE + GUI_TEXT_MARGIN;
    static const float TEXTBOX_POS_X = (WINDOW_WIDTH - TEXTBOX_SIZE_X) * 0.5f;
    static const float TEXTBOX_POS_Y = (WINDOW_HEIGHT - TEXTBOX_SIZE_Y) * 0.5f;

    static const Rectangle USERNAME_TEXTBOX_RECT = { TEXTBOX_POS_X, TEXTBOX_POS_Y, TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y };
    DrawRectangleRec(USERNAME_TEXTBOX_RECT, LIGHTGRAY);
    if (GuiTextBox(USERNAME_TEXTBOX_RECT, username_buffer, 32, username_text_box_edit_mode)) username_text_box_edit_mode = !username_text_box_edit_mode;

    DrawText("Username:", TEXTBOX_POS_X - GUI_TEXT_MARGIN - GUI_TEXT_SIZE * 5
                        , USERNAME_TEXTBOX_RECT.y + GUI_TEXT_MARGIN * 0.5f, GUI_TEXT_SIZE, WHITE);

    static const Rectangle PASSWORD_TEXTBOX_RECT = { TEXTBOX_POS_X, TEXTBOX_POS_Y + TEXTBOX_SIZE_Y + GUI_TEXT_MARGIN, TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y };
    DrawRectangleRec(PASSWORD_TEXTBOX_RECT, LIGHTGRAY);
    if (GuiTextBox(PASSWORD_TEXTBOX_RECT, password_buffer, 32, password_text_box_edit_mode)) password_text_box_edit_mode = !password_text_box_edit_mode;

    DrawText("Password:", TEXTBOX_POS_X - GUI_TEXT_MARGIN - GUI_TEXT_SIZE * 5
                        , PASSWORD_TEXTBOX_RECT.y + GUI_TEXT_MARGIN * 0.5f, GUI_TEXT_SIZE, WHITE);

    if (strlen(password_buffer) == 0 || strlen(username_buffer) == 0)
        GuiSetState(STATE_DISABLED);

    if (GuiButton((Rectangle){ TEXTBOX_POS_X
                             , TEXTBOX_POS_Y + (TEXTBOX_SIZE_Y + GUI_TEXT_MARGIN) * 3
                             , TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y }
                 , "Log In"))
    {
        error_user_is_logged_in = false;
        int status =  CheckUserExists(username_buffer, password_buffer);
        switch (status) {
        case EXISTS:
            current_window = MAIN_MENU;
            users_username = username_buffer;
            LogInUser();
            break;
        case DOESNT_EXIST:
            show_account_create_window = true;
            break;
        case IS_LOGGED_IN:
            error_user_is_logged_in = true;
            break;
        default:
            error_info = ErrorInfo(status);
        }
    }
    if (strlen(password_buffer) == 0 || strlen(username_buffer) == 0)
        GuiSetState(STATE_NORMAL);

    if (error_user_is_logged_in)
        DrawText("Someone is currently logged in this account! (or I messed up with db)"
                , TEXTBOX_POS_X
                - MeasureText("Someone is currently logged in this account! (or I messed up with db)", GUI_TEXT_SIZE) * 0.5f
                , TEXTBOX_POS_Y + (TEXTBOX_SIZE_Y + GUI_TEXT_MARGIN) * 4
                , GUI_TEXT_SIZE, RED);

    if (show_account_create_window) {
        GuiSetState(STATE_NORMAL);
        int button_active = -1;

        static const int button_width = 600;
        static const int button_height = 200;
        GuiMessageBox((Rectangle){ (WINDOW_WIDTH - button_width) * 0.5f
                                 , (WINDOW_HEIGHT - button_height) * 0.5f
                                 , button_width, button_height }
                     , "#191#Accont Creation Confirmation"
                     , TextFormat("This accont doesn't exist, create a new one?\n"
                                  "Username: %s\n"
                                  "Password: %s", username_buffer, password_buffer)
                     , "No;Yes", &button_active);

        if (button_active == 0 || button_active == 1)
            show_account_create_window = false;
        else if (button_active == 2) {
            AddUser(username_buffer, password_buffer);
            users_username = username_buffer;
            LogInUser();
        }
    }
}


static void DrawMainMenu(void)
{
    ClearBackground(DARKGRAY);

    const Vector2 logo_pos = { (float)(WINDOW_WIDTH - logo.width) * 0.5f, 100 };
    DrawTexture(logo, (int)logo_pos.x, (int)logo_pos.y, WHITE);

    DrawText(TextFormat("Account: %s", users_username), 20, 20, GUI_TEXT_SIZE, WHITE);

    static const int BUTTON_WIDTH = 300;
    const float button_x_pos = (float)logo_pos.x + (float)(logo.width - BUTTON_WIDTH) * 0.5f;
    const float button_y_pos = logo_pos.y + (float)logo.height + 150.f;

    if (GuiButton((Rectangle){ button_x_pos
                             , button_y_pos + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2) * 4
                             , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                 , "Log Out"))
    {
        current_window = LOGIN_SCREEN;
        LogOutUser();
    }
    if (GuiButton((Rectangle){ button_x_pos
                             , button_y_pos + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2) * 5
                             , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                 , "Quit to Desktop"))
    {
        window_should_close = true;
    }

    if (GuiButton((Rectangle){ button_x_pos
                             , button_y_pos
                             , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                 , "Join Lobby"))
    {
        current_window = LOBBY_JOIN;
    }
    if (GuiButton((Rectangle){ button_x_pos
                             , button_y_pos + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2)
                             , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                 , "Create Lobby"))
    {
        DrawWait();
        if (strlen(error_info = GenConnectionCode()) < 7)
        {
            current_window = GAME;
            StartServer();
        }
    }
}


static void DrawLobbyJoin(void)
{
    ClearBackground(DARKBROWN);

    // DrawRectangle(, int posY, int width, int height, Color color)
    static bool text_box_edit_mode = false;
    static char input_buffer[32];
    static const float TEXTBOX_SIZE_X = GUI_TEXT_SIZE * 16;
    static const float TEXTBOX_SIZE_Y = GUI_TEXT_SIZE + GUI_TEXT_MARGIN;
    static const float TEXTBOX_POS_X = (WINDOW_WIDTH - TEXTBOX_SIZE_X) * 0.5f;
    static const float TEXTBOX_POS_Y = (WINDOW_HEIGHT - TEXTBOX_SIZE_Y) * 0.5f;
    static const float BOX_SIZE = 200.0f;
    DrawRectangle(WINDOW_WIDTH * 0.5f - BOX_SIZE * 2, WINDOW_HEIGHT * 0.5f - BOX_SIZE
                 , BOX_SIZE * 4, BOX_SIZE * 2
                 , (Color){0,0,0,100});

    DrawText("Room code:", TEXTBOX_POS_X
                         , TEXTBOX_POS_Y - GUI_TEXT_SIZE - GUI_TEXT_MARGIN, GUI_TEXT_SIZE, WHITE);

    if (GuiButton((Rectangle){ TEXTBOX_POS_X - (GUI_TEXT_SIZE * 6) - GUI_TEXT_MARGIN
                             , TEXTBOX_POS_Y
                             , GUI_TEXT_SIZE * 6, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                 , "Paste"))
    {
        const char* clipboard_text = GetClipboardText();
        if (clipboard_text != NULL && strlen(clipboard_text) < 32)
            TextCopy(input_buffer, clipboard_text);
    }

    static const Rectangle TEXTBOX_RECT = { TEXTBOX_POS_X, TEXTBOX_POS_Y, TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y };
    DrawRectangleRec(TEXTBOX_RECT, LIGHTGRAY);

    if (GuiTextBox(TEXTBOX_RECT, input_buffer, 32, text_box_edit_mode)) text_box_edit_mode = !text_box_edit_mode;

    if (GuiButton((Rectangle){ TEXTBOX_POS_X
                             , TEXTBOX_POS_Y + TEXTBOX_SIZE_Y + GUI_TEXT_MARGIN
                             , TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y }
                 , "Join"))
    {
        DrawWait();
        int status;
        if ((status = ConnectToServer(input_buffer)) != 0)
            error_info = ErrorInfo(status);
        else {
            error_info = "";
            current_window = GAME;
            server_code = input_buffer;
        }
    }
}


static void DrawGame(void)
{
    ClearBackground(DARKGREEN);

    static const float TEXT_X_POS = WINDOW_WIDTH - GUI_TEXT_SIZE * 20;
    static const float TEXT_Y_POS = WINDOW_HEIGHT - (GUI_TEXT_SIZE + GUI_TEXT_MARGIN) * 2 - 20;
    static const float BUTTON_WIDTH = 200;
    DrawText(TextFormat("Room code: %s", server_code), TEXT_X_POS, TEXT_Y_POS, GUI_TEXT_SIZE, WHITE);
    if (GuiButton((Rectangle){ TEXT_X_POS
                             , TEXT_Y_POS + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2)
                             , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                 , "Copy to Clipboard"))
    {
        SetClipboardText(server_code);
    }
}
