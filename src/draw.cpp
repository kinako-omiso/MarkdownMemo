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

    return true;
}


bool fileHeader_draw(SDL_Renderer *renderer, const SDL_FRect *fileHeaderRect, const SDL_FRect *OpenFileButtonRect, const SDL_FRect *SaveFileButtonRect){
    if (fileHeaderRect == nullptr){
        std::cerr << "fileHeaderRect == nullptr" << '\n';
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 163, 204, 209, 255);
    SDL_RenderFillRect(renderer, fileHeaderRect);

    if (SaveFileButtonRect == nullptr){
        std::cerr << "SaveFilebuttonRect == nullptr" << '\n';
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderRect(renderer, SaveFileButtonRect);
    
    
    if (OpenFileButtonRect == nullptr){
        std::cerr << "OpenfileButtonRect == nullptr" << '\n';
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderRect(renderer, OpenFileButtonRect);

    return true;
}

bool Header_draw(SDL_Renderer *renderer,const SDL_FRect *currentFileRect, const SDL_FRect *fileplusButtonRect){
    if (currentFileRect == nullptr){
        std::cerr << "currentFileRect == nullptr" << '\n';
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderRect(renderer, currentFileRect);

    if (fileplusButtonRect == nullptr){
        std::cerr << "fileplusButtonRect == nullptr" << '\n';
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderRect(renderer, fileplusButtonRect);

    return true;
}