#include<bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main(){
    int n, e;
    cin >> n >> e;
    vector<vector<pair<int, int>>> adj(n);

    for(int i=0; i<e; i++){
        int u,v,w;
        cin >> u >> v >> w;
        adj[u].push_back({v,w});
    }

    vector<vector<int>> dist(n, vector<int>(n, INF));

    for(int i=0; i<n; i++){
        dist[i][i] = 0;
    }

    for(int i=0; i<n; i++){
        for(auto edges : adj[i]){
            dist[i][edges.first] = min(dist[i][edges.first] , edges.second);
        }
    }

    for(int k=0; k<n; k++){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(dist[i][j] == INF)
                cout << "INF ";
            else
                cout << dist[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}