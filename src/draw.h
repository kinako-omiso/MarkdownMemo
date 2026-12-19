#ifndef draw_h_
#define draw_h_
#include "SDL_all.h"
bool Menu_draw(SDL_Renderer *renderer, const SDL_FRect *headerRect, const SDL_FRect *writeRect, const SDL_FRect *readRect);
bool fileHeader_draw(SDL_Renderer *renderer, const SDL_FRect *fileHeaderRect, const SDL_FRect *OpenFileButtonRect, const SDL_FRect *SaveFileButtonRect);
bool Header_draw(SDL_Renderer *renderer,const SDL_FRect *currentFileRect, const SDL_FRect *fileplusButtonRect);
#endif 