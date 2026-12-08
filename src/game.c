#include "include/game.h"

#include "raylib.h"
#include "raygui.h"

#include "include/global_vars.h"
#include "include/network.h"
#include <string.h>



// Defining enums
//--------------------------------------------------------------------------------------------------
typedef enum {
    LOGIN_SCREEN,
    MAIN_MENU,
    LOBBY_JOIN,
    GAME,
    PAUSE,
} WindowCode;



// Defining global variables
//--------------------------------------------------------------------------------------------------
static Texture logo;
static WindowCode current_window = LOGIN_SCREEN;
static const char* network_setup_error;



// Defining functions
//--------------------------------------------------------------------------------------------------
static void GameLoad();
static void GameUnload();
static void DrawLoginScreen();
static void DrawMainMenu();
static void DrawLobbyJoin();
static void DrawGame();
static void DrawPause();



//--------------------------------------------------------------------------------------------------
// Declaring functions
//--------------------------------------------------------------------------------------------------
// Game setup/close
//--------------------------------------------------------------------------------------------------
void GameSetup()
{
    network_setup_error = NetworkSetup();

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
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Hello World from Raylib");

    // Set text size for raygui elements
    GuiSetStyle(DEFAULT, TEXT_SIZE, GUI_TEXT_SIZE);

    GameLoad();
}


void GameClose()
{
    GameUnload();
    // Destroy the window and cleanup the OpenGL context
    CloseWindow();
}


static void GameLoad()
{
    // Loading textures
    //----------------------------------------------------------------------------------------------
    logo = LoadTexture("assets/logo.png");
    if (!IsTextureValid(logo)) {
        TraceLog(LOG_ERROR, "Couldn't load Texture!");
    }
}


static void GameUnload()
{
    NetworkClose();

    // Cleanup
    //----------------------------------------------------------------------------------------------
    // Unload textures
    UnloadTexture(logo);
}


// Game loop
//--------------------------------------------------------------------------------------------------
void UpdateDrawFrame()
{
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
    case PAUSE:
        DrawPause();
        break;
    }
}


static void DrawLoginScreen()
{
    current_window = MAIN_MENU;
}


static void DrawMainMenu()
{
    BeginDrawing();

        ClearBackground(DARKGRAY);

        const Vector2 logo_pos = { (float)(WINDOW_WIDTH - logo.width) * 0.5f, 100 };
        DrawTexture(logo, (int)logo_pos.x, (int)logo_pos.y, WHITE);

        static const int BUTTON_WIDTH = 300;
        const float button_x_pose = (float)logo_pos.x + (float)(logo.width - BUTTON_WIDTH) * 0.5f;
        const float button_y_pose = logo_pos.y + (float)logo.height + 150.f;

        if (strlen(network_setup_error))
            GuiSetState(STATE_DISABLED);
        if (GuiButton((Rectangle){ button_x_pose
                                 , button_y_pose
                                 , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                     , "Join Lobby"))
        {
            current_window = LOBBY_JOIN;
        }
        if (strlen(network_setup_error))
            GuiSetState(STATE_NORMAL);
        if (GuiButton((Rectangle){ button_x_pose
                                 , button_y_pose + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2)
                                 , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                     , "Create Lobby"))
        {
            current_window = GAME;
        }
        if (GuiButton((Rectangle){ button_x_pose
                                 , button_y_pose + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2) * 4
                                 , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                     , "Log Out"))
        {
            current_window = LOGIN_SCREEN;
        }
        if (GuiButton((Rectangle){ button_x_pose
                                 , button_y_pose + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2) * 5
                                 , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                     , "Quit to Desktop"))
        {
            window_should_close = true;
        }

        if (strlen(network_setup_error))
            DrawText(network_setup_error, 20, WINDOW_HEIGHT - 30, GUI_TEXT_SIZE, RED);

    EndDrawing();
}


static void DrawLobbyJoin()
{
    BeginDrawing();

        ClearBackground(DARKPURPLE);

    EndDrawing();
}


static void DrawGame()
{
    BeginDrawing();

        ClearBackground(DARKGREEN);
        DrawText("Hello...", 100, 100, GUI_TEXT_SIZE, WHITE);

    EndDrawing();
}


static void DrawPause()
{
    current_window = GAME;
}
