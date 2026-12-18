#include "SDL_all.h"

bool Menu_draw(SDL_Renderer *renderer, const SDL_FRect *headerRect, const SDL_FRect *writeRect, const SDL_FRect *readRect){
    // Header
    if (headerRect == nullptr){
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 191, 218, 221, 200);
    SDL_RenderFillRect(renderer, headerRect);

    // Write
    if (writeRect == nullptr){
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, writeRect);

    // Read
    if (readRect == nullptr){
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, readRect);

    //反映
    SDL_RenderPresent(renderer);
    return true;
}