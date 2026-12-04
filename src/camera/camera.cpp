#include "./camera.hpp"

void cameraPosition(Vector2 playerPosition, int getScreenWidth, int getScreenHeight){
    Camera2D camera = { 0 };
    camera.target = (Vector2){ playerPosition.x + 20.0f, playerPosition.y + 20.0f };
    camera.offset = (Vector2){ getScreenWidth / 2.0f, getScreenHeight / 2.0f};
    camera.rotation = 0;
    camera.zoom = 2.0f;
}

void moveObjectsWithMouse(Vector2 objectPosition){

    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
        objectPosition = GetMousePosition();
    }

}