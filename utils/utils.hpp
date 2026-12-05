#pragma once
#include <vector>
#include <string>
using namespace std;

vector<string> split(string s,char c){
    vector<string> ret={""};
    for(auto i:s){
        if(i==c)ret.push_back("");
        else ret.back()+=i;
    }
    return ret;
}

inline char is_num(char c){return c>='0'&&c<='9';}