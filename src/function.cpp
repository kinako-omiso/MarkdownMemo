#include "SDL_all.h"

extern const SDL_DialogFileFilter filters[] = {
    { "Markdown files",  "md" },
    { "All files",   "*" }
};

void SDLCALL callback(void* userdata, const char* const* filelist, int filter)
{
    if (!filelist) {
        SDL_Log("エラーが発生した: %s", SDL_GetError());
        return;
    } else if (!*filelist) {
        SDL_Log("ユーザはファイルを選択しなかった.");
        SDL_Log("多くの場合はダイアログをキャンセルした.");
        return;
    }

    while (*filelist) {
        SDL_Log("選択したファイルのフルパス名: '%s'", *filelist);
        *static_cast<std::string*>(userdata) = *filelist;
        filelist++;
    }

    if (filter < 0) {
        SDL_Log("システムがファイルのフィルタに対応していない, "
                "またはユーザがフィルタを使用しなかった.");
    } else if (filter < SDL_arraysize(filters)) {
        SDL_Log("ユーザが選択したフィルタは'%s' (%s).",
                filters[filter].pattern, filters[filter].name);
    }
}

bool fileNewOpen(Sint32 i){
    std::string fileNumber = std::to_string(i);
    std::string filename = "Memo/" + fileNumber + ".md";

    std::fstream ofs(filename, std::ios::app);
    if (!ofs){
        std::cerr << "Can't open file!" << std::endl;
        return false;    
    }
    ofs << "Hello world!" << '\n';

    return true;
}