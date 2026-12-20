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

textState analysis(std::queue<char>&q,textState state){
    char c;
    c = q.front();
    if(c == '#' && state == 0){
        q.pop();
        return PreBold1;
    }
    if(c == ' ' && state == 1){
        q.pop();
        return Bold1;
    }
    if(c == '#' && state == 1){
        q.pop();
        return PreBold2;
    }
    if(c == ' ' && state == 3){
        q.pop();
        return Bold2;
    }
    if(c == '#' && state == 3){
        q.pop();
        return PreBolld3;
    }
    if(c == ' ' && state == 5){
        q.pop();
        return Bold3;
    }
    if(state == 2 || state == 4 || state == 6){
        if(c==' ' || c == '\n'){
            q.pop();
            return Normal;
        }else{
            q.pop();
            return state;
        }
    }
    if (!q.empty()){
        q.pop();
    }
    return state;

    
}
