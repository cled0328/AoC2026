#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
#include <queue>
#include "../utils/utils.hpp"
using namespace std;

long push(long num,string button){
    if(button.size()<3){
        cerr<<"invalid input "<<button<<"\n";
        return num;
    }
    if(button[1]=='*'){
        if(!is_num(button[2])){
            cerr<<"invalid input "<<button<<"\n";
        }
        return num*(button[2]-'0');
    }
    if(button[1]=='/'){
        if(!is_num(button[2])){
            cerr<<"invalid input "<<button<<"\n";
        }
        return num/(button[2]-'0');
    }
    if(button=="[oct]"){
        long ret=0,base=1;
        while(num){
            ret+=base*(num%8);
            num/=8;
            base*=10;
        }
        return ret;
    }
    if(button=="[bksp]"){
        return num/10;
    }
    if(button[2]=='-'){
        if(button.size()!=6||!is_num(button[1])||!is_num(button[4])){
            cerr<<"invalid input "<<button<<"\n";
        }
        string cur=to_string(num);
        for(auto &i:cur)if(i==button[1]){
            i=button[4];
        }
        return stoll(cur);
    }
    if(is_num(button[1])){
        return num*10+button[1]-'0';
    }
    cerr<<"invalid input "<<button<<"\n";
    return num;
}

long solve1(string path){
    fstream fin(path);
    string in;
    vector<string> buttons;
    while(fin>>in)buttons.push_back(in);
    int n=buttons.size();
    unordered_set<long> st={0};
    for(int i=0;i<n;i++){
        long v1=push(0,buttons[i]);
        st.insert(v1);
        for(int j=0;j<n;j++){
            long v2=push(v1,buttons[j]);
            st.insert(v2);
            for(int k=0;k<n;k++){
                long v3=push(v2,buttons[k]);
                st.insert(v3);
            }
        }
    }
    long ans=0;
    for(auto i:st)ans+=i;
    return ans;
}

long solve2(string path){
    fstream fin(path);
    string in;
    vector<string> buttons;
    while(fin>>in)buttons.push_back(in);
    int n=buttons.size();
    vector<bool> vis(10000);
    queue<int> bfs;
    bfs.push(0);
    vis[0]=true;
    while(!bfs.empty()){
        int x=bfs.front();
        bfs.pop();
        for(auto but:buttons){
            long nxt=push(x,but);
            if(nxt>=10000||vis[nxt])continue;
            vis[nxt]=true;
            bfs.push(nxt);
        }
    }
    long ans=0;
    for(int i=0;i<10000;i++)if(vis[i])ans+=i;
    return ans;
}

int main(){
    cout<<"Part1:\n";
    cout<<solve1("test0.txt")<<"\n";
    cout<<solve1("input.txt")<<"\n";
    cout<<"Part2:\n";
    cout<<solve2("test0.txt")<<"\n";
    cout<<solve2("input.txt")<<"\n";
}