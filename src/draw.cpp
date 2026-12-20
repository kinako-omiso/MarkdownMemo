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

#include <cstring>

bool text_draw(SDL_Renderer *renderer, TTF_Font *font, SDL_FPoint& lineIndex, const SDL_FRect readRect, const int& RrapWidth, const char *text) {
    if (!text || text[0] == '\0') return false;

    if (std::strcmp(text, "\n") == 0) {
        lineIndex.x = readRect.x;
        lineIndex.y += TTF_GetFontLineSkip(font);
        return true;
    }

    SDL_Color readColor = {0, 0, 0, 255};
    SDL_Surface *readSurface = TTF_RenderText_Blended_Wrapped(font, text, 0, readColor, RrapWidth);
    if (!readSurface) return false;

    SDL_Texture *readTexture = SDL_CreateTextureFromSurface(renderer, readSurface);
    SDL_DestroySurface(readSurface); 
    if (!readTexture) return false;

    float texW = 0, texH = 0;
    SDL_GetTextureSize(readTexture, &texW, &texH);

    // 描画位置計算
    SDL_FRect textRect = {0, 0, 0, 0};

    if (lineIndex.x   + texW <= readRect.x + RrapWidth) {
        textRect = {lineIndex.x , lineIndex.y, texW, texH};
        lineIndex.x = textRect.x + texW;
    } else {
        textRect = {readRect.x, lineIndex.y + texH, texW, texH};
        lineIndex.x = textRect.x + texW;
        lineIndex.y = textRect.y;
    }

    SDL_RenderTexture(renderer, readTexture, NULL, &textRect);
    SDL_DestroyTexture(readTexture);
    return true;
}