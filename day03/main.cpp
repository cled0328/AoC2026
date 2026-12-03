#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>
using namespace std;
namespace fs=filesystem;

long solve1(string path){
    long ret=0;
    fstream fin(path);
    vector<string> inputs;
    string temp;
    while(getline(fin,temp)){
        inputs.push_back(temp);
    }
    int n=inputs.size(),m=inputs[0].length();
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++)if(inputs[i][j]=='#'){
            for(int k=1;i+k<n&&j+k<m;k++){
                if(inputs[i+k][j]=='#'&&inputs[i][j+k]=='#'&&inputs[i+k][j+k]=='#'){
                    ret++;
                }
            }
        }
    }
    return ret;
};
long solve2(string path){
    long ret=0;
    fstream fin(path);
    vector<string> inputs;
    string temp;
    while(getline(fin,temp)){
        inputs.push_back(temp);
    }
    int n=inputs.size(),m=inputs[0].length();
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++)if(inputs[i][j]=='#'){
            for(int k=1;i+k<n&&j+k<m;k++){
                for(int l=0;j-l>=0&&i+k+l<n;l++){
                    if(inputs[i+k][j-l]=='#'&&inputs[i+l][j+k]=='#'&&inputs[i+k+l][j+k-l]=='#'){
                        ret++;
                    }
                }
            }
        }
    }
    return ret;
};
int main(){
    fs::path cur=".";
    cout<<"Part1:\n";
    for(auto file:fs::directory_iterator(cur)){
        if(file.path().extension()==".txt"){
            string fname=file.path().filename();
            cout<<fname<<":\n";
            cout<<solve1(fname)<<"\n";
        }
    }
    cout<<"Part2:\n";
    for(auto file:fs::directory_iterator(cur)){
        if(file.path().extension()==".txt"){
            string fname=file.path().filename();
            cout<<fname<<":\n";
            cout<<solve2(fname)<<"\n";
        }
    }
}