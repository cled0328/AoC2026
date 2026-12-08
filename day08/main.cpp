#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
using namespace std;

char solve0(const string &seed,long long idx){
    const long long slen=seed.length();
    if(idx<slen)return seed[idx];
    long long x=floor(sqrt((idx-slen)*2));
    while(x*(x-1)/2+slen>idx)x--;
    while(x*(x+1)/2+slen<=idx)x++;
    long long rem=x*(x+1)/2+slen-1-idx;
    return solve0(seed,x+rem-1);
}

tuple<string,int,int> input(string path){
    fstream fin(path);
    string seed;
    int start,len;
    string _;
    fin>>_>>seed;
    fin>>_>>_>>start;
    fin>>_>>_>>len;
    start--;
    return {seed,start,len};
}

string solve1(string path){
    auto [seed,start,len]=input(path);
    string ret;
    for(int i=start;i<start+len;i++)ret+=solve0(seed,i);
    return ret;
}

string solve2(string path){
    auto [seed,start,len]=input(path);
    string ret;
    for(int i=start;i<start+len;i++)ret+=solve0(seed,i+100000000000000);
    return ret;
}

int main(){
    cout<<"Part1:\n";
    cout<<solve1("test0.txt")<<"\n";
    cout<<solve1("input.txt")<<"\n";    
    cout<<"Part2:\n";
    cout<<solve2("test0.txt")<<"\n";
    cout<<solve2("input.txt")<<"\n";
}