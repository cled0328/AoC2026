#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;
long solve1(string path){
    fstream fin(path);
    vector<int> inputs;
    int in;
    vector<pair<long,int>> cnt(1001);
    for(int i=0;i<1001;i++)cnt[i].second=i;
    while(fin>>in){
        inputs.push_back(in);
        cnt[in].first++;
    }
    sort(cnt.rbegin(),cnt.rend());
    return cnt[0].second*cnt[1].second*cnt[2].second;
}
long solve2(string path){
    fstream fin(path);
    vector<int> inputs;
    int in;
    vector<pair<long,int>> cnt(1001);
    for(int i=0;i<1001;i++)cnt[i].second=i;
    while(fin>>in){
        inputs.push_back(in);
        cnt[in].first++;
    }
    sort(cnt.begin(),cnt.end());
    cnt.erase(cnt.begin(),lower_bound(cnt.begin(),cnt.end(),make_pair(1l,0)));
    return cnt[0].second*cnt[1].second*cnt[2].second;
}
int main(){
    cout<<solve1("test.txt")<<"\n";
    cout<<solve1("input.txt")<<"\n";
    cout<<solve2("test.txt")<<"\n";
    cout<<solve2("input.txt")<<"\n";
}