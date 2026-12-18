#include <SDL3/SDL_main.h>
#include "SDL_all.h"
#include "draw.h"

int main(int argc, char* argv[]){
    //変数宣言
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    bool bQuit; //ループ終了flag

    // Rect
    SDL_FRect headerRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    SDL_FRect writeRect = {0, SCREEN_HEIGHT/30, SCREEN_WIDTH/2 - 2, SCREEN_HEIGHT - SCREEN_HEIGHT/30};
    SDL_FRect readRect = {SCREEN_WIDTH/2 + 2, SCREEN_HEIGHT/30, SCREEN_WIDTH/2 - 2, SCREEN_HEIGHT - SCREEN_HEIGHT/30};

    SDL_Init(SDL_INIT_VIDEO);
    
    //ウィンドウの作成
    window = SDL_CreateWindow("MarkdownMemo", SCREEN_WIDTH, SCREEN_HEIGHT,SDL_WINDOW_RESIZABLE); //+SDL_WINDOW_TRANSPARENT
    if (window == NULL){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Can't Create Window: %s\n",SDL_GetError());
        return 1;
    }
    renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == NULL){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Can't Create Render: %s\n",SDL_GetError());
        return 1;
    }

    while (!bQuit) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                bQuit = true;
            }
        }

        Menu_draw(renderer, &headerRect, &writeRect, &readRect);
        
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    return 0;
}