#include <iostream>
#include <vector>
#include <algorithm>

// Two waves V0 and V1, as in ticket 23.
void Wave(const std::vector<std::vector<int>>& adj, int a,
          std::vector<int>& dist, std::vector<int>& parent) {
    int N = (int)adj.size();
    dist.assign(N, -1);
    parent.assign(N, -1);
    std::vector<int> V0(N), V1(N);
    int n0 = 1, n1 = 0;
    V0[0] = a;
    dist[a] = 0;
    while (n0 != 0) {
        for (int i = 0; i < n0; ++i) {
            int v = V0[i];
            for (int u : adj[v]) {
                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    parent[u] = v;
                    V1[n1++] = u;
                }
            }
        }
        V0.swap(V1);
        n0 = n1;
        n1 = 0;
    }
}

int main() {
    int N, M;
    std::cout << "N M: ";
    if (!(std::cin >> N >> M) || N <= 0 || M < 0) return 1;
    std::vector<std::vector<int>> adj(N);
    std::cout << "Undirected edges (0-based):\n";
    for (int i = 0; i < M; ++i) {
        int u, v;
        if (!(std::cin >> u >> v) || u < 0 || v < 0 || u >= N || v >= N) return 1;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int a, b;
    std::cout << "Start and finish: ";
    if (!(std::cin >> a >> b) || a < 0 || b < 0 || a >= N || b >= N) return 1;
    std::vector<int> dist, parent;
    Wave(adj, a, dist, parent);
    if (dist[b] == -1) { std::cout << "No path\n"; return 0; }
    std::cout << "Distance: " << dist[b] << '\n';
    std::vector<int> path;
    for (int v = b; v != -1; v = parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    for (int v : path) std::cout << v << ' ';
    std::cout << '\n';
}
