#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

#include "raylib.h"

#include "include/global_vars.h"
#include "include/game.h"



bool window_should_close = false;



//--------------------------------------------------------------------------------------------------
// Main function
//--------------------------------------------------------------------------------------------------
int main ()
{
    GameSetup();

    //----------------------------------------------------------------------------------------------
    // Main loop
    //----------------------------------------------------------------------------------------------
#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, FPS, 1);
#else
    SetTargetFPS(FPS);

    while (!WindowShouldClose() && !window_should_close) // Detect window close button
    {
        UpdateDrawFrame();
    }
#endif

    GameClose();

    return 0;
}
