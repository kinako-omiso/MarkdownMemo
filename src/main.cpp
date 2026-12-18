#include <SDL3/SDL_main.h>
#include "SDL_all.h"
#include<stdio.h>

int main(int argc, char* argv[]){
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    bool bQuit=false;

    SDL_Init(SDL_INIT_VIDEO);
    
    //ウィンドウの作成
    window = SDL_CreateWindow("MarkdownMemo", SCREEN_WIDTH, SCREEN_HEIGHT,SDL_WINDOW_RESIZABLE);
    if (window == NULL){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Can't Create Window: %s\n",SDL_GetError());
        return 1;
    }
    renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == NULL){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Can't Create Render: %s\n",SDL_GetError());
        return 1;
    }
    char *a;
    fprintf(stderr,"aaa");
    while (!bQuit) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                bQuit = true;
            }
        }
 

        SDL_SetRenderDrawColor(renderer,0,255,255,255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
        //fprintf(stderr,"aaa");
        //fscanf("%d",);
        
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    return 0;
}