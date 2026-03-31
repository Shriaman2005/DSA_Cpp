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
        l = new list<int>[V]; // adjacency list for directed graph
    }

    void addEdge(int u, int v)
    {
        l[u].push_back(v); // directed edge: u → v
    }

    void topoSort()
    {
        vector<int> res; // stores topological order

        // Step 1: calculate in-degree of every node
        vector<int> indeg(V, 0);
        for (int u = 0; u < V; u++)
        {
            for (int v : l[u])
            {
                indeg[v]++; // v has one more incoming edge
            }
        }

        // Step 2: push all nodes with in-degree 0 into queue (no dependencies)
        queue<int> q;
        for (int i = 0; i < V; i++)
        {
            if (indeg[i] == 0) q.push(i);
        }

        // Step 3: BFS-style processing (Kahn's Algorithm)
        while (q.size() > 0)
        {
            int curr = q.front();
            q.pop();

            res.push_back(curr); // curr is processed, add to result

            // reduce in-degree of all neighbors
            for (int v : l[curr])
            {
                indeg[v]--;
                if (indeg[v] == 0) // all dependencies of v are resolved
                {
                    q.push(v);
                }
            }
        }

        // Note: if res.size() != V, graph has a cycle (no valid topo order)

        for (int val : res)
        {
            cout << val << " ";
        }
        cout << endl;
    }
};

int main()
{
    graph g(6);

    // directed edges (dependency: right depends on left)
    g.addEdge(3, 1);
    g.addEdge(2, 3);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(5, 0);
    g.addEdge(5, 2);

    g.topoSort(); // expected output: 4 5 0 2 3 1 (one valid order)
    return 0;
}