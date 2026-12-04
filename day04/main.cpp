#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int solve0(string code){
    for(int i=1;i<=code.size();i++){
        bool ok=true;
        for(int j=0;j<i;j++){
            char cur='?';
            for(int k=j;k<code.size();k+=i){
                if(code[k]!='?'){
                    if(cur!='?'&&cur!=code[k]){
                        ok=false;
                        break;
                    }else{
                        cur=code[k];
                    }
                }
            }
            if(!ok)break;
        }
        if(ok)return i;
    }
}


int solve1(string path){
    int ans=0;
    fstream fin(path);
    string line;
    while(fin>>line){
        ans+=solve0(line);
    }
    return ans;
}

int solve2(string path){
    fstream fin(path);
    string line,lines;
    while(fin>>line){
        lines+=line;
    }
    return solve0(lines);
}

int main(){
    cout<<"Part1:\n";
    cout<<solve1("test0.txt")<<"\n";
    cout<<solve1("input.txt")<<"\n";
    cout<<"Part2:\n";
    cout<<solve2("test1.txt")<<"\n";
    cout<<solve2("input.txt")<<"\n";
}