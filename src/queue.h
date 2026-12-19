#define MAXSIZE 10000
#include <string>
#include <iostream>
#include <fstream>
#include <queue>

enum textState{
    Normal,
    PreBold1,
    Bold1,
    PreBold2,
    Bold2,
    PreBolld3,
    Bold3
};

int analysis(std::queue<char>&q,textState state){
    char c;
    c = q.front();
    if(c == '#' && state == 0){
        q.pop();
        return 1;
    }
    if(c == ' ' && state == 1){
        q.pop();
        return 2;
    }
    if(c == '#' && state == 1){
        q.pop();
        return 3;
    }
    if(c == ' ' && state == 3){
        q.pop();
        return 4;
    }
    if(c == '#' && state == 3){
        q.pop();
        return 5;
    }
    if(c == ' ' && state == 3){
        q.pop();
        return 6;
    }
    if(state == 2 || state == 4 || state == 6){
        if(c==' ' || c == '\n'){
            q.pop();
            return 0;
        }else{
            q.pop();
            return state;
        }
    }
    q.pop();
    return state;

    
}
