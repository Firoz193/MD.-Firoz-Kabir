
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

class Edge{
public:
    int from, to, weight;

    bool operator<(const Edge& other)const{
        return weight > other.weight;
    }
};

void printPath(vector<int> par, int i){
    stack<int> stk;
    stk.push(i);

    while(par[i] != -1){
        i = par[i];
        stk.push(i);
    }

    while(!stk.empty()){
        cout << stk.top() << " -> ";
        stk.pop();
    }
    cout << "END" << endl;
}

void dijkstra(int n, int source, vector<vector<pair<int, int>>>& adj){

    vector<int> par(n+1, -1);
    vector<int> dist(n+1, INF);
    priority_queue<Edge> pq;

    dist[source] = 0;

    pq.push({-1, source, 0});

    while(!pq.empty()){
        Edge current = pq.top();
        pq.pop();

        int u = current.to;
        int wt = current.weight;

        if(wt > dist[u])
            continue;
        
        for(auto e : adj[u]){
            int v = e.first;
            int wt = e.second;

            if(dist[v] > dist[u]+wt){
                dist[v] = dist[u]+wt;
                par[v] = u;
                pq.push({u,v,dist[v]};)
            }
        }
    }



    // Print Distance and Path
    for(int i=1; i<=n; i++){

        cout << source << " to " << i << " distance : ";

        if(dist[i] != INF){

            cout << dist[i] << endl;
            printPath(par, i);

        }
        else{
            cout << "Unreachable!" << endl;
        }
    }
}

int main(){

    int v, e;
    cin >> v >> e;

    vector<vector<pair<int, int>>> adj(v+1);

    for(int i=0; i<e; i++){

        int u,v,wt;
        cin >> u >> v >> wt;

        // Undirected Graph
        adj[u].push_back({v,wt});
        adj[v].push_back({u,wt});
    }

    int source;
    cin >> source;

    dijkstra(v, source, adj);

    return 0;
}
