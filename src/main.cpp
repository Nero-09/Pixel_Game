
#include <raylib.h>
#include <string>

#include "map/tileMap.hpp"
#include "player/player.hpp"
#include "collision/collision.hpp"
#include "npc/npc.hpp"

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
    Camera2D camera = { 0 };
    camera.target = (Vector2){ player.position.x + 20.0f, player.position.y + 20.0f };
    // camera.offset = (Vector2){ GetRenderWidth()/2.0f, GetRenderHeight()/2.0f };
    camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 2.0f;


    // Sets the FPS
    SetTargetFPS(60);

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
        camera.target = (Vector2){ player.position.x + 20, player.position.y + 20 };
        camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };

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
