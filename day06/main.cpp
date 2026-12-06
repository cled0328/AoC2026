#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include "../utils/utils.hpp"
using namespace std;
int solve(string path){
    fstream fin(path);
    string in;
    unordered_map<int,int> index;
    vector<int> id;
    vector<vector<int>> eg;
    while(getline(fin,in)){
        auto uvs=split(in,'-');
        assert(uvs.size()==2);
        int u=stoi(uvs[0]);
        int ui;
        if(!index.count(u)){
            index[u]=id.size();
            ui=id.size();
            eg.push_back({});
            id.push_back(u);
        }else ui=index[u];
        auto vs=split(uvs[1],',');
        auto vis=stoll(vs);
        for(auto v:vis){
            int vi;
            if(!index.count(v)){
                index[v]=id.size();
                vi=id.size();
                id.push_back(v);
                eg.push_back({});
            }else vi=index[v];
            eg[ui].push_back(vi);
            eg[vi].push_back(ui);
        }
    }
    const int n=id.size();
    vector<int> corners;
    for(int i=0;i<n;i++)if(eg[i].size()==2){
        corners.push_back(i);
    }
    assert(corners.size()==4);
    vector<vector<int>> dis(4,vector<int>(n,-1));
    queue<int> bfs;
    for(int i=0;i<4;i++){
        const int c=corners[i];
        dis[i][c]=0;
        bfs.push(c);
        while(!bfs.empty()){
            auto x=bfs.front();bfs.pop();
            for(auto nx:eg[x])if(dis[i][nx]==-1){
                dis[i][nx]=dis[i][x]+1;
                bfs.push(nx);
            }
        }
    }
    for(int i=0;i<n;i++){
        bool ok=true;
        for(int j=1;j<4;j++){
            if(dis[j-1][i]!=dis[j][i]){
                ok=false;
                break;
            }
        }
        if(ok)return id[i];
    }
    return -1;
}

pair<int,int> solve2(string path,vector<int> cords,int goal){
    assert(cords.size()==6);
    fstream fin(path);
    string in;
    unordered_map<int,int> index;
    vector<int> id;
    vector<vector<int>> eg;
    while(getline(fin,in)){
        auto uvs=split(in,'-');
        assert(uvs.size()==2);
        int u=stoi(uvs[0]);
        int ui;
        if(!index.count(u)){
            index[u]=id.size();
            ui=id.size();
            eg.push_back({});
            id.push_back(u);
        }else ui=index[u];
        auto vs=split(uvs[1],',');
        auto vis=stoll(vs);
        for(auto v:vis){
            int vi;
            if(!index.count(v)){
                index[v]=id.size();
                vi=id.size();
                id.push_back(v);
                eg.push_back({});
            }else vi=index[v];
            eg[ui].push_back(vi);
            eg[vi].push_back(ui);
        }
    }
    const int n=id.size();
    vector<int> corners;
    for(int i=0;i<n;i++)if(eg[i].size()==2){
        corners.push_back(i);
    }
    assert(corners.size()==4);
    vector<vector<int>> dis(4,vector<int>(n,-1));
    queue<int> bfs;
    for(int i=0;i<4;i++){
        const int c=corners[i];
        dis[i][c]=0;
        bfs.push(c);
        while(!bfs.empty()){
            auto x=bfs.front();bfs.pop();
            for(auto nx:eg[x])if(dis[i][nx]==-1){
                dis[i][nx]=dis[i][x]+1;
                bfs.push(nx);
            }
        }
    }
    int xi=0,yi=1;
    {
        int md=dis[0][corners[1]];
        for(int i=2;i<4;i++){
            if(md>dis[0][corners[i]]){
                md=dis[0][corners[i]];
                yi=i;
            }
        }
    }
    vector<vector<double>> mat(6,vector<double>(6));
    {
        for(int i=1;i<=3;i++){
            const int d0=dis[xi][index[i]];
            const int d1=dis[yi][index[i]];
            mat[i*2-2]={d0,d1,1,0,0,0};
            mat[i*2-1]={0,0,0,d0,d1,1};
        }
        vector<double> cp(6);
        for(int i=0;i<6;i++)cp[i]=cords[i];
        for(int i=0;i<6;i++){
            if(abs(mat[i][i])<1e-5){
                bool ng=true;
                for(int j=i+1;j<n;j++){
                    if(abs(mat[j][i])>=1e-5){
                        ng=false;
                        swap(mat[i],mat[j]);
                        swap(cp[i],cp[j]);
                        break;
                    }
                }
                if(ng){
                    cerr<<"rank of the matrix is too low\n";
                    return {-1,-1};
                }
            }
            for(int j=i+1;j<6;j++){
                mat[i][j]/=mat[i][i];
            }
            cp[i]/=mat[i][i];
            mat[i][i]=1;
            for(int j=i+1;j<6;j++){
                cp[j]-=mat[j][i]*cp[i];
                for(int k=5;k>=i;k--){
                    mat[j][k]-=mat[j][i]*mat[i][k];
                }
            }
        }
        for(int i=6;i--;){
            for(int j=0;j<i;j++){
                cp[j]-=cp[i]*mat[j][i];
                mat[j][i]=0;
            }
        }
        const int d0=dis[xi][index[goal]];
        const int d1=dis[yi][index[goal]];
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