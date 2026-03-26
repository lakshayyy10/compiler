#include<iostream>
#include<map>
#include<set>
using namespace std;

map<char,set<char>> firstSet,followSet;
map<char,string> prod;

int main(){
    int n;
    cout<<"Enter number of productions:";
    cin>>n;

    for(int i=0;i<n;i++){
        string p;
        cin>>p;
        prod[p[0]]=p.substr(3);
    }

    for(auto g:prod){
        firstSet[g.first].insert(g.second[0]);
    }

    for(auto g:firstSet){
        cout<<"FIRST("<<g.first<<")={ ";
        for(auto x:g.second) cout<<x<<" ";
        cout<<"}\n";
    }

    followSet[prod.begin()->first].insert('$');

    for(auto g:followSet){
        cout<<"FOLLOW("<<g.first<<")={ ";
        for(auto x:g.second) cout<<x<<" ";
        cout<<"}\n";
    }
}
