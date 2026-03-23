#include <iostream>
#include <list>
#include <queue>
#include <vector>
using namespace std;

class graph
{
    int V;
    list<int> *l;

public:
    graph(int V)
    {
        this->V = V;
        l = new list<int>[V];
    }

    void addedge(int u, int v)
    {
        l[u].push_back(v);
        l[v].push_back(u);
    }

    void printadjlist()
    {
        for (int i = 0; i < V; i++)
        {
            cout << i << " : ";
            for (int neighbour : l[i])
            {
                cout << neighbour << " ";
            }
            cout << endl;
        }
    }

    void BFS()
    {
        queue<int> q;
        vector<bool> visited(V, false);

        q.push(0);
        visited[0] = true;

        while (q.size() > 0)
        {
            int u = q.front(); // queue ke agge wala node lo
            q.pop();           // usse queue se nikaal do
            cout << u << " ";  // print karo (process ho gaya ye node)
            for (int v : l[u]) // l[u] = adjacency list of u (matlab u ke saare neighbours)
            {
                if (!visited[v]) // agar v abhi tak visit nahi hua
                {
                    visited[v] = true; // mark kar do — duplicate avoid karne ke liye
                    q.push(v);         // queue mein daalo future processing ke liye
                }
            }
        }
        cout << endl;
    }

    void DFS_helper(int u, vector<bool> &visited)
    {
        cout << u << " ";
        visited[u] = true;
        for (int v : l[u])
        {
            if (!visited[v])
            {
                DFS_helper(v, visited);
            }
        }
    }

    void DFS()
    {
        int src =0;
        vector<bool> visited(V,false);
        DFS_helper(src,visited);
    }

    bool isCycleUndirectedDFS(int src, int par, vector<bool> &vis)
    {
        vis[src] = true;
        list<int> neighbors = l[src];
        for(int v: neighbors)
        {
            if(!vis[v])
            {
                if(isCycleUndirectedDFS(v,src,vis)) return true;
            }
            else if(v != par)
            {
                return true;
            }
            
        }
        return false;
    }
    bool isCycle()
    {
        vector<bool> vis(V,false);

        for(int i=0; i<V; i++)
        {
            if(!vis[i])
            {
                if(isCycleUndirectedDFS(i,-1,vis)) return true;
            }
        }
        return false;
    }
}; 

int main()
{
    graph g(5);

    g.addedge(0, 1);
    g.addedge(1, 2);
    g.addedge(1, 3);
    // g.addedge(2, 3);
    g.addedge(2, 4);
    g.printadjlist();
    cout << endl;
    cout<<"BFS:- ";
    g.BFS();
    cout<<"DFS:- ";
    g.DFS();
    cout<<endl;
    cout<< g.isCycle();
    cout<<endl;
    return 0;
}