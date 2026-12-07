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

vector<long long> stoll(vector<string> s){
    vector<long long> ret;
    for(auto i:s)ret.push_back(stoll(i));
    return ret;
}

//returns one solution or a empty vector
vector<double> gauss_elim(vector<vector<double>> mat,vector<double> y){
    int n=mat.size();
    int m=mat.front().size();
    int offset=0;
    for(int i=0;i<m;i++){
        for(int j=i+1;j<n;j++){
            if(abs(mat[j][i+offset])>abs(mat[i][i+offset])){
                swap(mat[i],mat[j]);
                swap(y[i],y[j]);
            }
        }
        if(abs(mat[i][i+offset])<1e-9){
            for(int j=i;j<n;j++){
                mat[j][i+offset]=0;
            }
            offset++;
            i--;
            continue;
        }
        for(int j=i+offset+1;j<m;j++){
            mat[i][j]/=mat[i][i+offset];
        }
        y[i]/=mat[i][i+offset];
        mat[i][i+offset]=1;
        for(int j=i+1;j<n;j++){
            y[j]-=mat[j][i+offset]*y[i];
            for(int k=m-1;k>=i+offset;k--){
                mat[j][k]-=mat[j][i]*mat[i][k];
            }
        }
    }
    vector<double> ret(m);
    for(int i=n;i--;){
        int fst=m;
        for(int j=0;j<m;j++){
            if(mat[i][j]){
                fst=j;
                break;
            }
        }
        if(fst==m){
            if(y[i]>1e-9)return {};
            continue;
        }
        assert(mat[i][fst]==1);
        for(int j=0;j<i;j++){
            y[j]-=y[i]*mat[j][fst];
            mat[j][i]=0;
        }
        ret[fst]=y[i];
    }
    return ret;
}

inline char is_num(char c){return c>='0'&&c<='9';}