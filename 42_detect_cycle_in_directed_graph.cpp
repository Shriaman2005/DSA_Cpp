#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <stack>
using namespace std;

class graph{
    int V;
    list<int> *l;

public:
    graph(int V){
        this->V = V;
        l = new list<int> [V];
    }

    void addedge(int u,int v){
        l[u].push_back(v);
    }

    bool isCycleDirDFS(int curr, vector<bool> &vis, vector<bool> &recPath){
        vis[curr] = true;
        recPath[curr] = true;

        for(int v : l[curr]){
            if(!vis[v]){
                if(isCycleDirDFS(v,vis,recPath)) return true;
            }
            else if(recPath[v]) return true;
        }
        recPath[curr] = false;
        return false;
    }

    bool isCycle(){
        vector<bool> vis(V,false);
        vector<bool> recPath(V,false);//recurssion path

        for(int i=0; i<V;i++)
        {
            if(!vis[i]){
                if(isCycleDirDFS(i,vis,recPath)) return true;
            }
        }
        return false;
    }
};



int main()
{
    graph g(4);

    g.addedge(1,0);
    g.addedge(0,2);
    g.addedge(2,3);
    g.addedge(3,0);

    cout<<g.isCycle()<<endl;
    return 0;
}