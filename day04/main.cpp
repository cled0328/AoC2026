#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <atcoder/modint>
#include <atcoder/convolution>
using namespace std;
using mint=atcoder::modint998244353;

int solve00(string code){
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

int solve01(string code){
    int n=code.length();
    vector<mint> cnt(n);
    for(int i=0;i<n;i++)if(code[i]!='?')cnt[i]++;
    vector<bool> ok(n+1,true);
    for(int i=0;i<26;i++){
        vector<mint> cur(n);
        for(int j=0;j<n;j++)if(code[j]-'a'==i){
            cur[n-1-j]=1;
            cnt[j]--;
        }
        auto conv=atcoder::convolution(cnt,cur);
        for(int j=0;j<n-1;j++){
            if(conv[j].val()!=0)ok[n-1-j]=false;
        }
        for(int j=0;j<n;j++){
            cnt[j]+=cur[n-1-j];
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=i*2;j<n;j+=i){
            if(!ok[j]){
                ok[i]=false;
                break;
            }
        }
        if(ok[i])return i;
    }
}

int solve1(string path){
    int ans=0;
    fstream fin(path);
    string line;
    while(fin>>line){
        ans+=solve00(line);
    }
    return ans;
}

int solve2(string path){
    fstream fin(path);
    string line,lines;
    while(fin>>line){
        lines+=line;
    }
    return solve00(lines);
}

int main(){
    cout<<"Part1:\n";
    cout<<solve1("test0.txt")<<"\n";
    cout<<solve1("input.txt")<<"\n";
    cout<<"Part2:\n";
    cout<<solve2("test1.txt")<<"\n";
    cout<<solve2("input.txt")<<"\n";
}