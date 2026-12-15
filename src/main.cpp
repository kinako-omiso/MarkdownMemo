#include <SDL3/SDL_main.h>
#include "SDL_all.h"

int main(int argc, char* argv[]){
    SDL_Window *window;
    bool bQuit;

    SDL_Init(SDL_INIT_VIDEO);
    
    //ウィンドウの作成
    window = SDL_CreateWindow("MarkdownMemo", SCREEN_WIDTH, SCREEN_HEIGHT,SDL_WINDOW_RESIZABLE);
    if (window == NULL){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Can't Create Window: %s\n",SDL_GetError());
    }

     while (!bQuit) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                bQuit = true;
            }
        }

        // ここでゲームの処理やフレームの表示などを行う
    }

    SDL_DestroyWindow(window);
    return 0;
}