#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <cassert>
#include <queue>
#include <map>
using namespace std;

vector<vector<int>> calc_dist(vector<string> &region,const int n,const int m){
    vector<vector<int>> dis(n,vector<int>(m,-1));
    queue<pair<int,int>> bfs;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(region[i][j]=='S'){
                dis[i][j]=0;
                bfs.push({i,j});
            }
        }
    }
    while(!bfs.empty()){
        const auto [x,y]=bfs.front();
        bfs.pop();
        const int dx[5]={0,1,0,-1};
        for(int d=0;d<4;d++){
            const int nx=x+dx[d],ny=y+dx[d+1];
            if(nx<0||nx>=n||ny<0||ny>=m)continue;
            if(region[nx][ny]=='#'||dis[nx][ny]!=-1)continue;
            dis[nx][ny]=dis[x][y]+1;
            bfs.push({nx,ny});
        }
    }
    return dis;
}


long long solve_region1(vector<string> region){
    long long ret=0;
    assert(!region.empty());
    const int n=region.size(),m=region.front().size();
    vector<vector<int>> dis=calc_dist(region,n,m);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(region[i][j]=='@')ret+=dis[i][j];
        }
    }
    return ret;
}


long long solve1(string path){
    fstream fin(path);
    string in;
    vector<vector<string>> regions(1);
    while(getline(fin,in)){
        if(in.length()==0||in[0]!='#'){
            if(!regions.back().empty())regions.push_back({});
        }else{
            regions.back().push_back(in);
        }
    }
    if(regions.back().empty())regions.pop_back();
    long long ans=1;
    for(auto i:regions){
        ans*=solve_region1(i);
    }
    return ans;
}

pair<long long,string> solve_region2(vector<string> region){
    assert(!region.empty());
    const int n=region.size(),m=region.front().size();
    vector<vector<int>> dis=calc_dist(region,n,m);
    map<vector<pair<int,int>>,int> mdis;
    map<vector<pair<int,int>>,string> mpth;
    auto compare=[](pair<int,vector<pair<int,int>>> &x,pair<int,vector<pair<int,int>>> &y){
        return x.first>y.first;
    };
    priority_queue<pair<int,vector<pair<int,int>>>,vector<pair<int,vector<pair<int,int>>>>,decltype(compare)> astar(compare); 
    vector<pair<int,int>> start;
    int sdis=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(region[i][j]=='@'){
                start.push_back({i,j});
                sdis=max(sdis,dis[i][j]);
            }
        }
    }
    mdis[start]=0;
    astar.push({sdis,start});
    mpth[start]="";
    while(!astar.empty()){
        auto [f,cur]=astar.top();astar.pop();
        int curh=0;
        for(auto [i,j]:cur)curh=max(curh,dis[i][j]);
        if(mdis[cur]+curh<f)continue;
        const int dx[5]={0,1,0,-1};
        for(int d=0;d<4;d++){
            vector<pair<int,int>> nxt;
            int nh=0;
            for(auto [x,y]:cur){
                const int nx=x+dx[d],ny=y+dx[d+1];
                if(nx<0||nx>=n||ny<0||ny>=m||region[nx][ny]=='#'){
                    nxt.push_back({x,y});
                    nh=max(nh,dis[x][y]);
                }else{
                    nxt.push_back({nx,ny});
                    nh=max(nh,dis[nx][ny]);
                }
            }
            if(!mdis.count(nxt)||mdis[nxt]>mdis[cur]+1){
                mdis[nxt]=mdis[cur]+1;
                mpth[nxt]=mpth[cur]+"RDLU"[d];
                if(nh==0){
                    return {mdis[nxt],mpth[nxt]};
                }
                astar.push({mdis[nxt]+nh,nxt});
            }
        }
    }
    return {1,""};
}

long long solve2(string path){
    fstream fin(path);
    string in;
    vector<vector<string>> regions(1);
    while(getline(fin,in)){
        if(in.length()==0||in[0]!='#'){
            if(!regions.back().empty())regions.push_back({});
        }else{
            regions.back().push_back(in);
        }
    }
    if(regions.back().empty())regions.pop_back();
    long long ans=1;
    for(int i=0;i<regions.size();i++){
        cout<<"Region "<<i+1<<":\n";
        auto [ia,ip]=solve_region2(regions[i]);
        cout<<ia<<" instructions.\n"<<ip<<"\n";
        ans*=ia;
    }
    return ans;
}

int main(){
    cout<<"Part1:\n";
    cout<<"test0.txt: "<<solve1("test0.txt")<<"\n";
    cout<<"input.txt: "<<solve1("input.txt")<<"\n";
    cout<<"Part2:\n";
    cout<<"test0.txt:\n"<<solve2("test0.txt")<<"\n";
    cout<<"input.txt:\n"<<solve2("input.txt")<<"\n";
}