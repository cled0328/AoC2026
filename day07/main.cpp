#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <fstream>
#include <cassert>
#include "../utils/utils.hpp"
using namespace std;
struct Graph{
    unordered_map<string,int> index;
    vector<string> id;
    vector<vector<long double>> mat;
    vector<long double> b[2];
    vector<long double> cords[2];
    Graph(string path){
        string in;
        fstream fin(path);
        while(getline(fin,in)){
            const auto vi1=split(in,' ');
            const int idx0=getindex(vi1[0]);
            if(vi1[2]=="at"){
                const auto vi2=split(vi1[3],',');
                const auto vi2i=stoll(vi2);
                mat.push_back(vector<long double>(id.size()));
                mat.back()[idx0]=1;
                for(int i=0;i<2;i++){
                    b[i].push_back(vi2i[i]);
                }
            }else if(vi1[2]=="between"){
                const int idx1=getindex(vi1[3]);
                const int idx2=getindex(vi1[5]);
                mat.push_back(vector<long double>(id.size()));
                mat.back()[idx0]=2;
                mat.back()[idx1]=-1;
                mat.back()[idx2]=-1;
                for(int i=0;i<2;i++){
                    b[i].push_back(0);
                }
            }else if(vi1[3]=="from"){
                const auto vi2=split(vi1[2],',');
                const auto vi2i=stoll(vi2);
                const int idx1=getindex(vi1[4]);
                mat.push_back(vector<long double>(id.size()));
                mat.back()[idx0]=1;
                mat.back()[idx1]=-1;
                for(int i=0;i<2;i++){
                    b[i].push_back(vi2i[i]);
                }
            }
        }
    }

    void build(){
        for(int i=0;i<2;i++){
            cords[i]=gauss_elim(mat,b[i]);
            assert(cords[i].size());
        }
    }

    int getindex(string qid){
        if(!index.count(qid)){
            index[qid]=id.size();
            for(auto &i:mat){
                i.push_back(0);
            }
            id.push_back(qid);
        }
        return index[qid];
    }

    void printcords(string qid){
        int qidx=index.at(qid);
        cout<<cords[0][qidx]<<","<<cords[1][qidx]<<"\n";
    }
};

int main(){
    Graph test0("test0.txt");
    test0.build();
    test0.printcords("SHOVEL");
    Graph input("input.txt");
    input.build();
    input.printcords("SHOVEL");
    input.printcords("X");
}