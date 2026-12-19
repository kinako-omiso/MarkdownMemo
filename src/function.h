#ifndef function_h_
#define function_h_

#include "SDL_all.h"
extern const SDL_DialogFileFilter filters[];
extern void SDLCALL callback(void* userdata, const char* const* filelist, int filter);
bool fileNewOpen(Sint32 i, std::string &currentfilepath);
SDL_FRect getTabRect(int i);
SDL_FRect getDeleteRect(int i , const SDL_FRect& tabRect);
#endif 