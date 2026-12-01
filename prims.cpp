#include <bits/stdc++.h>
using namespace std;

class Edge{
public:
    int from, to, weight;

    bool operator<(const Edge& other)const{
        return weight > other.weight;
    }
};

void prim(int n, vector<vector<pair<int, int>>>& adj){
    vector<int> parent(n+1, -1);
    vector<int> key(n+1, -1);

    priority_queue<Edge> pq;
    vector<Edge> mst;

    parent[1] = 1;
    key[1] = 0;

    for(int i=0; i<adj[1].size(); i++){
        pq.push({1, adj[1][i].first, adj[1][i].second});
    }

    while(!pq.empty()){
        Edge current;
        current = pq.top();
        pq.pop();
        if(parent[current.to] != -1){
            continue;
        }
        mst.push_back(current);
        key[current.to] = current.weight;
        parent[current.to] = current.from;
        int u = current.to;

        for(int i=0; i<adj[u].size(); i++){
            if(parent[adj[u][i].first] == -1)
                pq.push({u, adj[u][i].first, adj[u][i].second});
        }
    }

    int sum = 0;
    for(int i=1; i<=n; i++){
        sum += key[i];
    }
    cout << "Minimum Weight : " << sum << endl;

    cout << "Edges in the mst : " << endl;
    for(auto v : mst)
        cout << v.from << " " << v.to << " " << v.weight << endl;
}

int main()
{
    int n,e;
    cin >> n >> e;
    vector<vector<pair<int, int>>> adj(n+1);

    for(int i=0; i<e; i++){
        int u,v,w;
        cin >> u >> v >> w;
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }
    
    prim(n, adj);

    return 0;
}