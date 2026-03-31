//Leetcode 210

class Solution {
public:
    // DFS se cycle detect karta hai directed graph mein
    // recpath = current DFS path pe kaunse nodes hain
    bool isCycleDFS(int src, vector<bool>&vis, vector<bool>&recpath, vector<vector<int>>& edges)
    {
        vis[src] = true;
        recpath[src] = true; // current path mein daala

        for(int i = 0; i < edges.size(); i++)
        {
            int v = edges[i][0]; // edge ka source
            int u = edges[i][1]; // edge ka destination

            // sirf woh edges dhundh jo src se NIKLE (src == u matlab src pe aane wali edge)
            // wait — yahan src==u matlab src destination hai, toh v -> src edge hai
            if(src == u)
            {
                if(!vis[v])
                {
                    // v abhi visit nahi hua, aage badho
                    if(isCycleDFS(v, vis, recpath, edges)) return true;
                }
                else if(recpath[v])
                {
                    // v current path mein already hai = cycle mili!
                    return true;
                }
            }
        }

        recpath[src] = false; // backtrack — is node ka kaam khatam
        return false;
    }

    // Standard DFS-based topological sort
    // Jab node ke saare neighbors process ho jaayein, stack mein daalo
    void topoOrder(int src, vector<bool> &vis, stack<int> &s, vector<vector<int>>&edges)
    {
        vis[src] = true;

        for(int i = 0; i < edges.size(); i++)
        {
            int v = edges[i][0];
            int u = edges[i][1];

            if(src == u) // src destination hai, toh v -> src edge hai
            {
                if(!vis[v])
                {
                    topoOrder(v, vis, s, edges); // pehle dependency visit karo
                }
            }
        }

        s.push(src); // saari dependencies process ho gayi, ab src push karo
    }

    vector<int> findOrder(int n, vector<vector<int>>& edges) {
        vector<bool> vis(n, false);
        vector<bool> recpath(n, false);
        vector<int> ans;

        // Step 1: Cycle check — agar cycle hai toh valid order possible nahi
        for(int i = 0; i < n; i++)
        {
            if(!vis[i])
            {
                if(isCycleDFS(i, vis, recpath, edges))
                {
                    return ans; // empty return = impossible
                }
            }
        }

        // Step 2: Topo sort ke liye vis reset karo
        stack<int> s;
        vis.assign(n, false);

        for(int i = 0; i < n; i++)
        {
            if(!vis[i])
            {
                topoOrder(i, vis, s, edges);
            }
        }

        // Step 3: Stack se nikaalke answer banao (LIFO = reverse post-order = topo order)
        while(s.size() > 0)
        {
            ans.push_back(s.top());
            s.pop();
        }

        return ans;
    }
};

/*
Ek cheez note kar — tera edge traversal src == u check pe based hai, 
matlab tu edges ko destination se source ki taraf traverse kar raha hai. 
Kaam karta hai, but O(V × E) ho jaata hai har node ke liye poora edge list scan karne ki wajah se. 
Adjacency list hoti toh O(V + E) milta.
*/