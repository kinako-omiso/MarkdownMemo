#include <SDL3/SDL_main.h>
#include "SDL_all.h"
#include "draw.h"
#include "function.h"

int main(int argc, char* argv[]){
    //変数宣言
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    bool bQuit; //ループ終了flag

    //入力
    SDL_FPoint mouse = {0, 0};
    SDL_MouseButtonFlags mouseFlag = 0;
    Uint64 startTicks = 0;
    Uint64 endTicks = 0;
    Uint64 passedTicks = 0;
    std::string filelist = "";
    const char *doc_path = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);
    Sint32 fileNumber = SDL_rand(100000000); 

    // Rect
    // メニュー
    SDL_FRect headerRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    SDL_FRect writeRect = {0, SCREEN_HEIGHT/30, SCREEN_WIDTH/2 - 2, SCREEN_HEIGHT - SCREEN_HEIGHT/30};
    SDL_FRect readRect = {SCREEN_WIDTH/2 + 2, SCREEN_HEIGHT/30, SCREEN_WIDTH/2 - 2, SCREEN_HEIGHT - SCREEN_HEIGHT/30};
    //ファイルヘッダー
    SDL_FRect fileHeader = {headerRect.x, headerRect.h, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    SDL_FRect opFButtonRect = {headerRect.x, headerRect.h, SCREEN_WIDTH/16, SCREEN_HEIGHT/30};
    SDL_FRect saveFButtonRect = {opFButtonRect.x + opFButtonRect.w, headerRect.h, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    //ヘッダー
    SDL_FRect currentFileRect = {headerRect.x, headerRect.y, SCREEN_WIDTH/6, headerRect.h};
    SDL_FRect fileplusButtonRect = {currentFileRect.w + 20, currentFileRect.y + currentFileRect.h/4, currentFileRect.h/2, currentFileRect.h/2};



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
        //FPS管理
        startTicks = SDL_GetTicks();
        SDL_Event event;
        
        // イベント
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                bQuit = true;
            }
            mouseFlag = SDL_GetMouseState(&mouse.x, &mouse.y);
        }
        //update
        //std::cout << mouse.x << "," << mouse.y << ","<< mouseFlag <<'\n';
        // ファイルダイアログの判定
        if (SDL_PointInRectFloat(&mouse, &opFButtonRect) == true && mouseFlag == SDL_BUTTON_LEFT)
        {   
            std::cout << "Can fileOpen" << '\n';
            SDL_ShowOpenFileDialog(callback, &filelist, window, filters, 2, doc_path, false);
        }

        //ファイルを新しく開くボタンの判定
        if (SDL_PointInRectFloat(&mouse, &fileplusButtonRect)== true && mouseFlag == SDL_BUTTON_LEFT){
            std::cout << "Can new tab" << '\n';
            fileNumber = SDL_rand(100000000);
            fileNewOpen(fileNumber);
        }






        // draw
        Menu_draw(renderer, &headerRect, &writeRect, &readRect);
        fileHeader_draw(renderer, &fileHeader,&opFButtonRect, &saveFButtonRect);
        Header_draw(renderer, &currentFileRect, &fileplusButtonRect);

        SDL_RenderPresent(renderer);//反映


        //FPS管理
        endTicks = SDL_GetTicks();
        if (passedTicks < FRAMETIME){
            SDL_Delay(FRAMETIME - passedTicks);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    return 0;
}