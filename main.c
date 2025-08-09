#define CLAY_IMPLEMENTATION
#include "clay/clay.h"
#include "clay/renderers/raylib/clay_renderer_raylib.c"
#include "example-layout.c"

void HandleClayErrors(Clay_ErrorData errorData) {
    printf("%s", errorData.errorText.chars);
}

Clay_RenderCommandArray CreateLayout(Clay_Context* context, ClayRaylibExample_Data *data) {
    // Run once per frame
    Clay_SetCurrentContext(context);
    
    if (IsWindowResized()) { // On HIGHDPI, GetScreen functions from Raylib return the correct size at first but after a resize, not the good scale. Maybe physical VS logical size and maybe related to https://github.com/raysan5/raylib/issues/1982
    // maybe GLFW has corrected the width and height between sep 2021 and now aug 2025 and the fix in raylib is now a bug ?
    // on Windows, certainly in Linux, maybe not on MacOS
        Vector2 scale = GetWindowScaleDPI();
        Clay_SetLayoutDimensions((Clay_Dimensions) {
                .width = GetScreenWidth() / scale.x,
                .height = GetScreenHeight() / scale.y
        });
    }
    
    Vector2 mousePosition = GetMousePosition();
    mousePosition.y -= data->yOffset;
    Vector2 scrollDelta = GetMouseWheelMoveV();
    Clay_SetPointerState(
            (Clay_Vector2) { mousePosition.x, mousePosition.y },
            IsMouseButtonDown(0)
    );
    Clay_UpdateScrollContainers(
            true,
            (Clay_Vector2) { scrollDelta.x, scrollDelta.y },
            GetFrameTime()
    );
    return ClayRaylibExample_CreateLayout(data);
}

int main(void) {
    Clay_Raylib_Initialize(800, 600, "Clay Raylib example", FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);

    Font fonts[1];
    fonts[FONT_ID_BODY_16] = LoadFontEx("resources/Roboto-Regular.ttf", 48, 0, 400);
    SetTextureFilter(fonts[FONT_ID_BODY_16].texture, TEXTURE_FILTER_BILINEAR);

    uint64_t clayRequiredMemory = Clay_MinMemorySize();

    Clay_Arena clayMemoryTop = Clay_CreateArenaWithCapacityAndMemory(clayRequiredMemory, malloc(clayRequiredMemory));
    Clay_Context *clayContextTop = Clay_Initialize(clayMemoryTop, (Clay_Dimensions) {
       .width = GetScreenWidth(),
       .height = GetScreenHeight()
    }, (Clay_ErrorHandler) { HandleClayErrors });
    ClayRaylibExample_Data dataTop = ClayRaylibExample_Initialize();
    Clay_SetMeasureTextFunction(Raylib_MeasureText, fonts);

    while (!WindowShouldClose()) {
        Clay_RenderCommandArray renderCommandsTop = CreateLayout(clayContextTop, &dataTop);
        BeginDrawing();
        ClearBackground(BLACK);
        Clay_Raylib_Render(renderCommandsTop, fonts);
        EndDrawing();
    }

    Clay_Raylib_Close();
}
