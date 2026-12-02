#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int solve1(string path){
    fstream fin(path);
    string program;fin>>program;
    size_t cur=0;
    string pattern="roygbv";
    int ans=0;
    for(auto i:program){
        size_t nxt=pattern.find(i);
        ans+=(nxt-cur+5)%6+1;
        cur=nxt;
    }
    return ans;
}

int solve2(string path){
    fstream fin(path);
    string program;fin>>program;
    string pattern="rvbgyo";
    vector<int> cnt(6);
    for(auto i:program){
        cnt[pattern.find(i)]++;
    }
    int ans=cnt[0]*6,prev=0;
    for(int i=1;i<6;i++)if(cnt[i]){
        ans-=i-prev;
        ans+=cnt[i]*6;
        prev=i;
    }
    return ans;
}

int main(){
    cout<<"Part1:\n";
    cout<<solve1("test0.txt")<<endl;
    cout<<solve1("test1.txt")<<endl;
    cout<<solve1("test2.txt")<<endl;
    cout<<solve1("test3.txt")<<endl;
    cout<<solve1("input.txt")<<endl;
    cout<<"Part2:\n";
    cout<<solve2("test4.txt")<<endl;
    cout<<solve2("test5.txt")<<endl;
    cout<<solve2("test6.txt")<<endl;
    cout<<solve2("input.txt")<<endl;
}