
#include <raylib.h>
// #include "rlgl.h"
#include "raymath.h"

#include "map/tileMap.hpp"
#include "player/player.hpp"
#include "collision/collision.hpp"
#include "npc/npc.hpp"

#include "animatedStuff/animation.hpp"

int main(){
    const int screenWidth = 800;
    const int screenHeight = 800;

    // Make the window resizable before initializing it.
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Pixel Game");

    // ================================
    // Load The Map
    // ================================
    std::vector<TileSheet>tilesheets;
    json map;
    int mapWidth = 0;
    int mapHeight = 0;

    loadMap(map, tilesheets, mapWidth, mapHeight);
    
    // ==========================================
    // Names of the components of the map
    // ==========================================
    std::vector<std::string> behindPlayer = {"Ground", "Bush and Fence", "House", "Shop", "Pond", "Hiding Ground"};
    std::vector<std::string> abovePlayer  = {"Trees"};

    Color BackgroundCharcoal = { 40, 40, 40, 255 };

    // ==========================================
    // PLAYER
    // ==========================================

    Player player;
    loadPlayerTexture(player);


    // ===================================================
    // Collisions
    // ====================================================

    std::vector<Rectangle> solids = getCollisionRects(map);


    // ======================================
    // Npc
    // ======================================

    Npc npc;
    loadNpcTexture(npc);
   
    // =======================================
    // Camera
    // =======================================
    // cameraPosition(player.position, GetScreenWidth(), GetScreenHeight());
    Camera2D camera = { 0 };
    camera.target = (Vector2){ player.position.x + 20.0f, player.position.y + 20.0f };
    camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 2.0f;

    // ============================================
    // Environment Animations
    // ============================================
    PondAnimation pondAnimation;
    loadAnimationTexture(pondAnimation, map);


    // Sets the FPS
    SetTargetFPS(60);
    bool editMode = false;

    // ==========================================
    // MAIN GAME LOOP
    // ==========================================

    while(!WindowShouldClose()){

        float deltaTime = GetFrameTime();


        // Save the player's position before movement.
        // 1. Remember where we were
        Vector2 oldPos = player.position;

        // 2. Move
        movePlayerWithKeyboard(player, deltaTime);
        runNpcWizardAnimation(npc, map);
        runPondAnimation(pondAnimation);

        // 3. Build the hitbox at the NEW position
        Rectangle hitbox = { player.position.x + 24, player.position.y + 39, 16, 10 };

        // 4. Inside a wall? Undo the move.
        if(hitsSolid(hitbox, solids)){
            player.position = oldPos;
        }

        // Make the window fullscreen when
        if(IsKeyPressed(KEY_F11)){
            ToggleFullscreen();
            IsWindowMaximized();
        }



        // ==========================================
        // Camera angle that follows the player
        // ==========================================

        // Camera Movement with Mouse

        if(IsKeyDown(KEY_F1)){
            editMode = !editMode;
        }
    
        if(editMode){
            // Free camera: drag with middle mouse
            if(IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)){
                Vector2 delta = GetMouseDelta();
                delta = Vector2Scale(delta, -1.0f/camera.zoom);
                camera.target = Vector2Add(camera.target, delta);
            }
            
            // Zoom based on mouse wheel
            Vector2 renderScale = { (float)GetRenderWidth()/GetScreenWidth(), (float)GetRenderHeight()/GetScreenHeight() };
            float wheel = GetMouseWheelMove();
            if (wheel != 0)
            {
                // Get the world point that is under the mouse
                Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);

                // Set the offset to where the mouse is, mouse is scaled to viewport space, but offset is in unscaled pixels
                 camera.offset = Vector2Multiply(GetMousePosition(), renderScale);

                // Set the target to match, so that the camera maps the world space point
                // under the cursor to the screen space point under the cursor at any zoom
                camera.target = mouseWorldPos;


                // Zoom increment
                // Uses log scaling to provide consistent zoom speed
                float scale = 0.2f*wheel;
                camera.zoom = Clamp(expf(logf(camera.zoom)+scale), 0.125f, 64.0f);
            }
        }

        else {
            // Normal mode: follow the player
            camera.target = (Vector2){ player.position.x + 20, player.position.y + 20 };
            camera.zoom = 2.0f;
            camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };

        }

  
  
        

      
        // ==========================================
        // DRAWING
        // ==========================================

        BeginDrawing();

        // Clear the previous frame.
        // This prevents old frame contents from remaining visible.
        ClearBackground(BackgroundCharcoal);

        BeginMode2D(camera);

        // Draws Everything behind the player
        for(const auto &behind: behindPlayer){
            drawTileLayer(map, behind, mapWidth, tilesheets);
        }
        
        // Animated Environment
        drawPond(pondAnimation);
     
        // Npc
        DrawTexturePro(
            npc.npcWizardTexture,
            npc.npcWizardRec,
            {545, 770, 40, 100},
            {0, 0},
            0.0f,
            WHITE
        );

        // Draws the Player
        if(player.isPlayerWalking){
            DrawTextureRec(player.walkTexture, player.walkFrameRec, player.position, WHITE);
        } 

        else if(player.isFacingUp){
            DrawTextureRec(player.walkUpTexture, player.walkUpFrameRec, player.position, WHITE);
        }
        
        else if(player.isFacingDown){
            DrawTextureRec(player.walkDownTexture, player.walkDownFrameRec, player.position, WHITE);
        }

        else{
            DrawTextureRec(player.idleTexture, player.idleFrameRec,player.position,WHITE);
        }

        // Draws everything in front of the player
        for(const auto &name : abovePlayer){
            drawTileLayer(map, name, mapWidth, tilesheets);
        }

        EndMode2D();

        DrawFPS(10, 10);
        // DrawText("Press F1 to enter edit mode and F2 to exit.", 100, 10, 30, WHITE);


        // Finish drawing this frame.
        EndDrawing();
    }

    // ==========================================
    // CLEANUP
    // ==========================================

    unloadPlayer(player);

    // Release every loaded texture from GPU memory.
    for(const TileSheet& sheet: tilesheets){
        UnloadTexture(sheet.texture);
    }

    CloseWindow();
    return 0;
}
