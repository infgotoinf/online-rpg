#include "include/game.h"

#include <string.h>

#include "raylib.h"
#include "raygui.h"

#include "include/global_vars.h"
#include "include/network.h"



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
static const char* network_setup_error = "";
static const char* network_error = "";



// Defining functions
//--------------------------------------------------------------------------------------------------
static void GameLoad();
static void GameUnload();
static void DrawLoginScreen();
static void DrawMainMenu();
static void DrawLobbyJoin();
static void DrawGame();



//--------------------------------------------------------------------------------------------------
// Declaring functions
//--------------------------------------------------------------------------------------------------
// Game setup/close
//--------------------------------------------------------------------------------------------------
void GameSetup()
{
    TraceLog(LOG_INFO, "GameSetup: setting up the game");

    network_setup_error = NetworkErrorInfo(NetworkSetup());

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
    GuiSetStyle(DEFAULT, TEXT_SIZE, GUI_TEXT_SIZE);

    GameLoad();
}


void GameClose()
{
    TraceLog(LOG_INFO, "GameClose: closing the game");

    NetworkClose();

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
            DrawText(network_setup_error, 20, WINDOW_HEIGHT - 30, GUI_TEXT_SIZE, RED);
        if (strlen(network_error))
            DrawText(network_error, 20, WINDOW_HEIGHT - 30 - (GUI_TEXT_SIZE + GUI_TEXT_MARGIN), GUI_TEXT_SIZE, RED);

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
            DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0,0,55,200});
            DrawText("Wait...", (WINDOW_WIDTH - MeasureText("Wait...", GUI_TEXT_SIZE)) * 0.5f
                              , WINDOW_HEIGHT * 0.5f, GUI_TEXT_SIZE * 2, BLUE);
            EndDrawing(); // Ugly hack to update screen so the text draws while it "genereting connection code"
                          // With this thing it should be drawn last, that makes it very ugly and bad, but does the job
            if (strlen(network_error = GenConnectionCode()) < 7)
            {
                current_window = GAME;
                StartServer();
            }
        }

    EndDrawing();
}


static void DrawLobbyJoin()
{
    BeginDrawing();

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
            if (clipboard_text != NULL && TextLength(clipboard_text) < 32) TextCopy(input_buffer, clipboard_text);
        }

        static const Rectangle TEXTBOX_RECT = { TEXTBOX_POS_X, TEXTBOX_POS_Y, TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y };
        DrawRectangleRec(TEXTBOX_RECT, LIGHTGRAY);

        if (GuiTextBox(TEXTBOX_RECT, input_buffer, 32, text_box_edit_mode)) text_box_edit_mode = !text_box_edit_mode;

        if (GuiButton((Rectangle){ TEXTBOX_POS_X
                                 , TEXTBOX_POS_Y + TEXTBOX_SIZE_Y + GUI_TEXT_MARGIN
                                 , TEXTBOX_SIZE_X, TEXTBOX_SIZE_Y }
                     , "Join"))
        {
            const char* clipboard_text = GetClipboardText();
            if (clipboard_text != NULL && TextLength(clipboard_text) < 32) TextCopy(input_buffer, clipboard_text);
        }

    EndDrawing();
}


static void DrawGame()
{
    BeginDrawing();

        ClearBackground(DARKGREEN);

        static const float TEXT_X_POS = WINDOW_WIDTH - TEXT_SIZE * 20;
        static const float TEXT_Y_POS = 20;
        static const float BUTTON_WIDTH = 200;
        DrawText(TextFormat("Room code: %s", server_code), TEXT_X_POS, TEXT_Y_POS, GUI_TEXT_SIZE, WHITE);
        if (GuiButton((Rectangle){ TEXT_X_POS
                                 , TEXT_Y_POS + (GUI_TEXT_SIZE + GUI_TEXT_MARGIN * 2)
                                 , BUTTON_WIDTH, GUI_TEXT_SIZE + GUI_TEXT_MARGIN }
                     , "Copy to Clipboard"))
        {
            SetClipboardText(server_code);
        }

    EndDrawing();
}
