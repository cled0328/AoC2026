#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <fstream>
#include <unordered_map>
#include <cassert>
#include <queue>
#include <cmath>
#include <utility>
#include <algorithm>
#include "../utils/utils.hpp"
using namespace std;
struct Graph{
    unordered_map<int,int> index;
    vector<int> id;
    vector<vector<int>> eg;

    int get_index(int qid){
        if(!index.count(qid)){
            index[qid]=id.size();
            eg.push_back({});
            id.push_back(qid);
        }
        return index[qid];
    }
};

Graph read_input(string path){
    Graph g;
    fstream fin(path);
    string in;
    while(getline(fin,in)){
        const auto uvs=split(in,'-');
        assert(uvs.size()==2);
        const int u=stoi(uvs[0]);
        const int ui=g.get_index(u);
        auto vs=split(uvs[1],',');
        auto vis=stoll(vs);
        for(auto v:vis){
            const int vi=g.get_index(v);
            g.eg[ui].push_back(vi);
            g.eg[vi].push_back(ui);
        }
    }
    return g;
};

struct CornerDistances{
    vector<int> corners;
    vector<vector<int>> dis;
    CornerDistances(const Graph &g){
        for(int i=0;i<g.eg.size();i++)if(g.eg[i].size()==2){
            corners.push_back(i);
        }
        assert(corners.size()==4);
        dis.resize(corners.size());
        queue<int> bfs;
        for(int i=0;i<corners.size();i++){
            dis[i].resize(g.id.size(),-1);
            const int c=corners[i];
            dis[i][c]=0;
            bfs.push(c);
            while(!bfs.empty()){
                auto x=bfs.front();bfs.pop();
                for(auto nx:g.eg[x])if(dis[i][nx]==-1){
                    dis[i][nx]=dis[i][x]+1;
                    bfs.push(nx);
                }
            }
        }
    }
};

int solve(string path){
    Graph g=read_input(path);
    const int n=g.id.size();
    CornerDistances cd(g);
    for(int i=0;i<n;i++){
        bool ok=true;
        for(int j=1;j<4;j++){
            if(cd.dis[j-1][i]!=cd.dis[j][i]){
                ok=false;
                break;
            }
        }
        if(ok)return g.id[i];
    }
    return -1;
}

pair<int,int> solve2(string path,vector<double> cords,int goal){
    assert(cords.size()==6);
    Graph g=read_input(path);
    const int n=g.id.size();
    CornerDistances cd(g);
    int xi=0,yi=1;
    {
        int md=cd.dis[0][cd.corners[1]];
        for(int i=2;i<4;i++){
            if(md>cd.dis[0][cd.corners[i]]){
                md=cd.dis[0][cd.corners[i]];
                yi=i;
            }
        }
    }
    vector<vector<double>> mat(6,vector<double>(6));
    {
        for(int i=1;i<=3;i++){
            assert(g.index.count(i));
            const double d0=cd.dis[xi][g.index.at(i)];
            const double d1=cd.dis[yi][g.index.at(i)];
            mat[i*2-2]={d0,d1,1,0,0,0};
            mat[i*2-1]={0,0,0,d0,d1,1};
        }
        auto cp=gauss_elim(mat,cords);
        assert(cp.size()==6);
        assert(g.index.count(goal));
        const double d0=cd.dis[xi][g.index.at(goal)];
        const double d1=cd.dis[yi][g.index.at(goal)];
        const double xg=d0*cp[0]+d1*cp[1]+cp[2];
        const double yg=d0*cp[3]+d1*cp[4]+cp[5];
        return {round(xg),round(yg)};
    }
}

int main(){
    cout<<"Part1:\n";
    cout<<solve("test0.txt")<<"\n";
    cout<<solve("input.txt")<<"\n";
    cout<<"Part2:\n";
    auto [t0x,t0y]=solve2("test0.txt",{11,20,10,22,12,20},7);
    cout<<t0x<<" "<<t0y<<"\n";
    auto [ix,iy]=solve2("input.txt",{47,30,29,59,56,35},2026);
    cout<<ix<<" "<<iy<<"\n";
}