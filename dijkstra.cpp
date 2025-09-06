#include<bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef priority_queue<ii, vector<ii>, greater<ii>> pq;
int inf = 2e9;

vector<ii> g;

vector<int> dist;
vector<int> parent;

vector<int> print_path(int v, int s) {
    vector<int> path;
    while (parent[v] != -1) {
        path.push_back(v);
        v = parent[v];
    }
    path.push_back(s);
    reverse(path.begin(), path.end());
    return path;
}
void dijkstra(int s) {
    dist[s] = 0;
    parent[s] = -1;
    pq q;
    q.push({0, s});
    while (!q.empty()) {
        int cd = q.top().first, v = q.top().second;
        q.pop();
        if (cd > dist[v]) {
            continue;
        }
        for (auto [n, w]:g[v]) {
            int d = cd + w;
            if (d < dist[n]) {
                dist[n] = d;
                parent[n] = v;
                q.push({d, n});
            }
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    g.resize(n);
    parent.resize(n);
    dist.assign(n, inf);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u] = {v, w};
        g[v] = {u, w};
    }
    int s, t;
    cin >> s >> t;
    dijkstra(s);
    cout << dist[t] << endl;
    vector<int> path = print_path(t, s);
    for (auto i : path) {
        cout << i << " ";
    }

}
