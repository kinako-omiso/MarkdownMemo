#include <SDL3/SDL_main.h>
#include "SDL_all.h"
#include "draw.h"
#include "function.h"
#include<stdio.h>
#include"queue.h"
#include <iostream>
#include <fstream>
#include<string>

struct Tab{
    std::string filepath;
    std::string title;
};

std::string filegetstring(const std::string filepath){
    std::ifstream ifs(filepath);
    if(!ifs){
        //fprintf(stderr,"Can't Open File!a");
        return "";
    }
    std::string str((std::istreambuf_iterator<char>(ifs)),std::istreambuf_iterator<char>());
    return str;
}

void popBackUTF8(std::string& str) {
    if (str.empty()) return;

    // 2バイト目以降（継続バイト: 10xxxxxx）をすべて消す
    while (!str.empty() && (static_cast<unsigned char>(str.back()) & 0xC0) == 0x80) {
        str.pop_back();
    }
    // 最後にその文字の先頭バイトを1つ消す
    if (!str.empty()) {
        str.pop_back();
    }
}

void deleteLastCharFromFile(const std::string& filepath) {
    std::ifstream ifs(filepath);
    if (!ifs) return;
    std::stringstream ss;
    ss << ifs.rdbuf();
    std::string content = ss.str();
    ifs.close();
    popBackUTF8(content);
    std::ofstream ofs(filepath);
    ofs << content;
    ofs.close();
}

std::string loadFile(const std::string& filepath) {
    std::ifstream ifs(filepath); 
    if (!ifs) {
        return ""; // 開けなかったら空文字を返す
    }

    std::stringstream ss;
    ss << ifs.rdbuf(); // ファイルの中身を丸ごと流し込む
    return ss.str();   // std::string として取り出す
}


int main(int argc, char* argv[]){
    //変数宣言
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    bool bQuit=false; //ループ終了flag
    int isCurrentTabIndex = -1;
    int fileDialogIndex = -1;

    // タブ機能
    std::vector<Tab> tabs;

    //入力
    SDL_FPoint mouse = {0, 0};
    SDL_MouseButtonFlags mouseFlag = 0;
    Uint64 startTicks = 0;
    Uint64 endTicks = 0;
    Uint64 passedTicks = 0;
    std::string currentfilepath = "";
    std::string fileDialogpath = "";
    const char *doc_path = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);
    Sint32 fileNumber = SDL_rand(100000000);


    // Rect
    // メニュー
    SDL_FRect headerRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    SDL_FRect writeRect = {0, SCREEN_HEIGHT/30, SCREEN_WIDTH/2 - 2, SCREEN_HEIGHT - SCREEN_HEIGHT/30};
    SDL_FRect readDekaRect = {SCREEN_WIDTH/2 + 2, SCREEN_HEIGHT/30, SCREEN_WIDTH/2 - 2, SCREEN_HEIGHT - SCREEN_HEIGHT/30};
    
    //ファイルヘッダー
    SDL_FRect fileHeader = {headerRect.x, headerRect.h, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    SDL_FRect opFButtonRect = {headerRect.x, headerRect.h, SCREEN_WIDTH/16, SCREEN_HEIGHT/30};
    SDL_FRect saveFButtonRect = {opFButtonRect.x + opFButtonRect.w, headerRect.h, SCREEN_WIDTH, SCREEN_HEIGHT/30};
    SDL_FRect opFileFontRect = {0,0,0,0};
    float opbu_w = 0;
    float opbu_h = 0;
    SDL_Surface *suf_opfile = nullptr;
    SDL_Texture *tex_opfile = nullptr; 
    //ヘッダー
    SDL_FRect currentFileRect = {headerRect.x, headerRect.y, SCREEN_WIDTH/6, headerRect.h};
    SDL_FRect fileplusButtonRect = {currentFileRect.w + 20, currentFileRect.y + currentFileRect.h/4, currentFileRect.h/2, currentFileRect.h/2};
    SDL_FRect buffer = {0,0,0,0};

    SDL_Rect inputArea = {0,0,200, 400};//IME

    //フォント
    TTF_Font *Normalfont = nullptr;
    TTF_Font *Bold1font = nullptr;
    TTF_Font *Bold2font = nullptr;
    TTF_Font *Bold3font = nullptr;

    // テキスト
    std::string bufferText = "";
    std::string composition = "";

    //write領域
    SDL_Surface *writeSurface = nullptr;
    SDL_Texture *writeTexture = nullptr;
    SDL_Color writeColor = {0,0,0,255};
    int wrapWidth = writeRect.w;//折り返し幅
    std::string content = "";
    float texW = 0.0f;
    float texH = 0.0f;
    SDL_FRect dstRect = {0,0,0,0}; //描画する文字
    SDL_FRect writeGatiRect = { writeRect.x +  10, writeRect.y + fileHeader.h +10, writeRect.w -20, writeRect.h -20};//内側

    //Read領域
    //SDL_Surface *readSurface = nullptr;
    SDL_Texture *readTexture = nullptr;
    SDL_FRect readRect = {readDekaRect.x +10, readDekaRect.y + fileHeader.h +10, readDekaRect.w -20, readDekaRect.h -20};
    int RrapWidth = readRect.w;//折り返し幅
    SDL_FPoint lineIndex = { readRect.x, readRect.y};
    textState state = Normal;
    char chartext;
    TTF_Font *buffont;
    
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    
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
    
    //フォントのロード
    Normalfont = TTF_OpenFont("font/Sawarabi_Mincho/SawarabiMincho-Regular.ttf", NORMALFS);
    Bold1font = TTF_OpenFont("font/YasashisaAntiqueFont2/07YasashisaAntique.otf", Bold1FS);
    Bold2font = TTF_OpenFont("font/YasashisaAntiqueFont2/07YasashisaAntique.otf", Bold2FS);
    Bold3font = TTF_OpenFont("font/YasashisaAntiqueFont2/07YasashisaAntique.otf", Bold3FS);

    //テキスト入力の有効化
    SDL_StartTextInput(window);
    SDL_SetTextInputArea(window, &inputArea, 0);
    
    // ボタンのテクスチャ作成
    suf_opfile = TTF_RenderText_Blended(Bold2font, "ファイル", 0, {255,255,255,255});
    tex_opfile = SDL_CreateTextureFromSurface(renderer, suf_opfile);
    SDL_DestroySurface(suf_opfile);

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
            
            //テキスト入力イベント
            if (event.type == SDL_EVENT_TEXT_INPUT) {
                {
                    std::ofstream ofs(currentfilepath, std::ios::app);
                    ofs << event.text.text; // bufferTextに溜めず直接書き込む
                } // ここで自動close
                composition.clear();
                content = loadFile(currentfilepath);

                if (writeTexture) SDL_DestroyTexture(writeTexture);
                writeTexture = nullptr;
                if (!content.empty()) {
                    writeSurface = TTF_RenderText_Blended_Wrapped(Normalfont, content.c_str(), 0, writeColor, wrapWidth);
                    if (writeSurface) {
                        writeTexture = SDL_CreateTextureFromSurface(renderer, writeSurface);
                        SDL_DestroySurface(writeSurface);
                    }
                }
            }
            else if (event.type == SDL_EVENT_TEXT_EDITING) {
                composition = event.edit.text;
                content = loadFile(currentfilepath);
                std::string text = content + composition;

                if (writeTexture) SDL_DestroyTexture(writeTexture);
                writeTexture = nullptr;
                if (!text.empty()) {
                    writeSurface = TTF_RenderText_Blended_Wrapped(Normalfont, text.c_str(), 0, writeColor, wrapWidth);
                    if (writeSurface) {
                        writeTexture = SDL_CreateTextureFromSurface(renderer, writeSurface);
                        SDL_DestroySurface(writeSurface);
                    }
                }
            }
            else if (event.type == SDL_EVENT_KEY_DOWN) {
                if (composition.empty() && isCurrentTabIndex >= 0) {
                    if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER) {
                        std::ofstream ofs(currentfilepath, std::ios::app);
                        ofs << '\n';
                    }
                    else if (event.key.key == SDLK_BACKSPACE) {
                        deleteLastCharFromFile(currentfilepath);
                    }

                    content = loadFile(currentfilepath);
                    if (writeTexture) SDL_DestroyTexture(writeTexture);
                    writeTexture = nullptr;
                    if (!content.empty()) {
                        writeSurface = TTF_RenderText_Blended_Wrapped(Normalfont, content.c_str(), 0, writeColor, wrapWidth);
                        if (writeSurface) {
                            writeTexture = SDL_CreateTextureFromSurface(renderer, writeSurface);
                            SDL_DestroySurface(writeSurface);
                        }
                    }
                }
            }
        }
        //std::cout << bufferText << ":" << composition << '\n';


        //update
        //std::cout << mouse.x << "," << mouse.y << ","<< mouseFlag <<'\n';
        
        if (isCurrentTabIndex >= 0 && isCurrentTabIndex < static_cast<int>(tabs.size())) {
            currentfilepath = tabs[isCurrentTabIndex].filepath;
            content = loadFile(currentfilepath);
            writeSurface = TTF_RenderText_Blended_Wrapped( Normalfont, (content + composition).c_str(), 0, writeColor, wrapWidth);
            writeTexture = SDL_CreateTextureFromSurface(renderer, writeSurface);
            SDL_DestroySurface(writeSurface);
        }

        // ファイルダイアログの判定
        if (SDL_PointInRectFloat(&mouse, &opFButtonRect) == true && mouseFlag == SDL_BUTTON_LEFT)
        {   
            std::cout << "Can fileOpen" << '\n';
            SDL_ShowOpenFileDialog(callback, &fileDialogpath, window, filters, 2, doc_path, false);
            tabs.push_back({fileDialogpath, fileDialogpath});
            fileDialogIndex = tabs.size() -1;
        }
        //ファイルのパスが返ってきたら格納(非同期処理のため)
        if (fileDialogIndex > 0 && fileDialogpath != ""){
            tabs[fileDialogIndex].filepath = fileDialogpath;
            fileDialogIndex = -1;
        }


        //ファイルから読み出し
        lineIndex = { readRect.x, readRect.y };
        std::string str = filegetstring(currentfilepath);
        std::queue<char>q;
        int j=0;
        while(str[j]!='\0'){
            q.push(str.at(j));
            j++;
        }
        

        //ファイルを新しく開くボタンの判定
        if (SDL_PointInRectFloat(&mouse, &fileplusButtonRect)== true && mouseFlag == SDL_BUTTON_LEFT){
            std::cout << "Can new tab" << '\n';
            fileNumber = SDL_rand(100000000);
            fileNewOpen(fileNumber, currentfilepath); //参照渡し
            tabs.push_back({currentfilepath, std::to_string(fileNumber) + ".md"});
        }
        // ボタンを追従させる
        if (tabs.size() > 0){
            buffer = getTabRect(tabs.size());
            fileplusButtonRect = {buffer.x + 20, buffer.y + buffer.h/4, buffer.h/2, buffer.h/2};
        }

        //タブの移動を判定
        if (SDL_PointInRectFloat(&mouse, &headerRect) == true && mouseFlag == SDL_BUTTON_LEFT){
            for (int i = 0; i < static_cast<int>(tabs.size()); i++) {
                SDL_FRect rect = getTabRect(i);
                if (SDL_PointInRectFloat(&mouse, &rect) == true){
                    currentfilepath = tabs[i].filepath;
                    isCurrentTabIndex = i;
                }
            }
        }
        //タブの消去
        if (mouseFlag == SDL_BUTTON_LEFT){
            for (int i = 0; i < static_cast<int>(tabs.size()); i++) {
                SDL_FRect rect = getDeleteRect(i, getTabRect(i));
                if (SDL_PointInRectFloat(&mouse, &rect) == true){
                    tabs.erase(tabs.begin() + i); //Vector配列から消し、左の要素を詰める
                    isCurrentTabIndex = i-1;
                    if (tabs.empty()) {
                        isCurrentTabIndex = -1; // タブが0個になったら -1
                    } else if (i == 0) {
                        isCurrentTabIndex = 0;  // 0番を消したら、繰り上がった新しい0番を選ぶ
                    } else {
                        isCurrentTabIndex = i - 1; // それ以外は1つ左を選ぶ
                    }
                    break;
                }
            }
        }

        std::cout << currentfilepath << '\n';
        inputArea = {int(mouse.x), int(mouse.y), inputArea.w, inputArea.h};




        // draw
        Menu_draw(renderer, &headerRect, &writeRect, &readDekaRect);
        fileHeader_draw(renderer, &fileHeader,&opFButtonRect, &saveFButtonRect);
        Header_draw(renderer, &currentFileRect, &fileplusButtonRect);
        

        //タブの描画
        for (int i = 0; i < static_cast<int>(tabs.size()); i++){
            SDL_FRect rect = getTabRect(i);
            if (i == isCurrentTabIndex){
                SDL_SetRenderDrawColor(renderer, 163, 204, 209, 255);
                SDL_RenderFillRect(renderer, &rect);
            }else{
                SDL_SetRenderDrawColor(renderer, 191, 218, 221, 200);
                SDL_RenderFillRect(renderer, &rect);
            }
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderRect(renderer, &rect);
        }
        //タブ内の×ボタンの描画
        for (int i = 0; i < static_cast<int>(tabs.size()); i++){
            SDL_FRect rect = getDeleteRect(i, getTabRect(i));
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderFillRect(renderer, &rect);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderRect(renderer, &rect);
        }      
        
        //テキストテクスチャの描画
        //Write領域
        SDL_GetTextureSize(writeTexture, &texW, &texH);
        dstRect = {writeGatiRect.x, writeGatiRect.y, texW, texH};
        SDL_RenderTexture(renderer, writeTexture, NULL, &dstRect);
        //read領域
        state = Normal;
        buffont = Normalfont;
        while(q.empty()==0){
            chartext = q.front();
            state = analysis(q , state);
            if (state == PreBold1 || state == PreBold2 || state == PreBolld3) {
                continue;
            }
            if ((state == PreBold1 || state == PreBold2 || state == PreBolld3) && chartext == ' ') {
                continue;
            }

            char buf[2] = { chartext, '\0' };
            if (chartext != '\n'){
                if (state == Bold1){
                    buffont = Bold1font;
                }else if (state == Bold2){
                    buffont = Bold2font;
                }else if (state == Bold3){
                    buffont = Bold3font;
                }else{
                    buffont = Normalfont;
                }
            }
            text_draw(renderer,  buffont,  lineIndex, readRect, RrapWidth, buf);
            
        }

        SDL_RenderTexture(renderer, tex_opfile, NULL, &opFButtonRect);
        
        SDL_RenderPresent(renderer);//反映
        bufferText = "";
        composition = "";
        
        

        SDL_DestroyTexture(writeTexture);
        //FPS管理
        endTicks = SDL_GetTicks();

        if (passedTicks < FRAMETIME){
            SDL_Delay(FRAMETIME - passedTicks);
        }
    }
    
    SDL_DestroyTexture(tex_opfile);
    SDL_DestroyTexture(writeTexture);
    SDL_StopTextInput(window);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    return 0;
}