#include <bits/stdc++.h>
using namespace std;

int INF = 1e9;

class Edge{
public:
    int from, to, weight;
};

void printPath(vector<int> par, int i){
    stack<int> stk;
    stk.push(i);

    while(par[i] != -1){
        stk.push(par[i]);
        i = par[i];
    }

    while(!stk.empty()){
        cout << stk.top() << "->";
        stk.pop();
    }
    cout << " END" << endl;
}

void bellmanFord(int n, int source, vector<vector<pair<int, int>>> adj){
    vector<Edge> edges;

    for(int i=1; i<=n; i++){
        for(auto e : adj[i]){
            edges.push_back({i, e.first, e.second});
        }
    }

    vector<int> dist(n+1, INF);
    vector<int> par(n+1, -1);
    dist[source] = 0;

    for(int i=1; i<n; i++){
        bool change = false;
        for(auto e : edges){
            int u = e.from;
            int v = e.to;
            int w = e.weight;
            if((dist[u] != INF) && dist[v] > dist[u]+w){
                dist[v] = dist[u]+w;
                par[v] = u;
                change = true;
            }
        }
        if(!change){
                break;
        }
    }

    for(auto e : edges){
        int u = e.from;
        int v = e.to;
        int w = e.weight;
        if((dist[u] != INF) && dist[v] > dist[u]+w){
            cout << "Negative cycle detacted in the graph!" << endl;
            return;
        }
    }

    for(int i=1; i<=n; i++){
        cout << source << " to " << i << " Distance : ";
        if(dist[i] == INF) {
            cout << "Unreachable" << endl;
            cout << "No path exists" << endl;
        }
        else {
            cout << dist[i] << endl;
            printPath(par, i);
        }
    }
}

int main(){
    int n, e;
    cin >> n >> e;
    
    vector<vector<pair<int, int>>> adj(n+1);

    for(int i=0; i<e; i++){
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v,w});
    }

    int source;
    cin >> source;

    bellmanFord(n, source,adj);

    return 0;
}