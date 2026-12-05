#include <bits/stdc++.h>
using namespace std;

// --------------------> ALGORITHM <--------------------------------
// 1) Sort all the nodes according to the finishing time (Topo sort)
// 2) Transpose the graph
// 3) DFS according to the finishing  


void dfs(int node , stack<int> &st , vector<int> &vis , vector<int> adj[]) {
    vis[node] = 1;
    for(auto it : adj[node]) {
        if(!vis[it]) {
            dfs(it , st , vis , adj);
        }
    }

    st.push(node);
}

void revDfs(int node  ,  vector<int> adj[] , vector<int> &vis) {
    cout << node << " ";
    vis[node] = 1;
    for(auto it : adj[node]) {
        if(!vis[it]) {
            revDfs(it , adj , vis);
        }
    }
}

int main() {
    int n , m;
    cin >> n >> m;

    vector<int> adj[n];
    for(int i=0 ; i<m ; i++) {
        int u , v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    stack<int> st;
    vector<int> vis(n , 0);
    for(int i=0 ; i<n ; i++) {
        if(!vis[i]) {
            dfs(i , st , vis , adj);
        }
    }

    vector<int> transpose[n];
    for(int i=0 ; i<n ; i++) {
        vis[i] = 0;
        for(auto it : adj[i]) {
            transpose[it].push_back(i);
        }
    }

    while(!st.empty()) {
        int node = st.top();
        st.pop();
        if(!vis[node]) {
            cout << "SCC : ";
            revDfs(node , transpose , vis);
            cout << endl;
        }
    }

    return 0;
}