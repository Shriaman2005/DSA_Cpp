#include <iostream>
#include <queue>
#include <climits>
#include <vector>
using namespace std;

// Har edge ka destination (v) aur weight (wt) store karta hai
class edge {
public:
    int v, wt;
    edge(int v, int wt) : v(v), wt(wt) {}
};

void dijkstra(int src, vector<vector<edge>> g, int V) {
    // Sabhi nodes ki distance pehle infinity set karo
    vector<int> dist(V, INT_MAX);
    dist[src] = 0; // Source ki distance zero hogi

    // Min-heap: {distance, node} — sabse chhoti distance pehle niklegi
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0, src}); // Source se shuru karo

    while (pq.size() > 0) {
        // Abhi tak ki sabse kam distance wala node uthao
        int u = pq.top().second;
        pq.pop();

        // Us node ke saare neighbours check karo
        for (edge e : g[u]) {
            // Agar naya rasta pehle wale se chhota hai toh update karo
            if (dist[e.v] > dist[u] + e.wt) {
                dist[e.v] = dist[u] + e.wt;
                pq.push({dist[e.v], e.v}); // Updated distance ke saath queue mein daalo
            }
        }
    }

    // Har node ki shortest distance print karo
    for (int i = 0; i < V; i++)
        cout << dist[i] << " ";
    cout << endl;
}

int main() {
    int V = 6; // 6 nodes ka graph
    vector<vector<edge>> g(V); // Adjacency list

    // Directed weighted edges add karo
    g[0].push_back(edge(1, 2));
    g[0].push_back(edge(2, 4));
    g[1].push_back(edge(2, 1));
    g[1].push_back(edge(3, 7));
    g[2].push_back(edge(4, 3));
    g[3].push_back(edge(5, 1));
    g[4].push_back(edge(3, 2));
    g[4].push_back(edge(5, 5));

    dijkstra(0, g, V); // Node 0 se shortest path nikalo
    return 0;
}