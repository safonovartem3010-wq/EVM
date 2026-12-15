#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <limits>
#include <queue>
#include <functional>

const long long INF = std::numeric_limits<long long>::max();

void Dijkstra(const std::vector<std::vector<std::pair<int, int>>>& adj,
              int a, std::vector<long long>& d, std::vector<int>& parent) {
    int N = (int)adj.size();
    d.assign(N, INF);
    parent.assign(N, -1);
    std::vector<bool> used(N, false);
    std::priority_queue<std::pair<long long, int>,
                        std::vector<std::pair<long long, int>>,
                        std::greater<std::pair<long long, int>>> heap;
    d[a] = 0;
    heap.push({0, a});
    while (!heap.empty()) {
        long long dv = heap.top().first;
        int v = heap.top().second;
        heap.pop();
        if (used[v] || dv != d[v]) continue;
        used[v] = true;
        for (const auto& e : adj[v]) {
            int u = e.first, w = e.second;
            if (!used[u] && d[v] <= INF - w && d[v] + w < d[u]) {
                d[u] = d[v] + w;
                parent[u] = v;
                heap.push({d[u], u});
            }
        }
    }
}

int main() {
    int N, M;
    std::cout << "N M: ";
    if (!(std::cin >> N >> M) || N <= 0 || M < 0) return 1;
    std::vector<std::vector<std::pair<int, int>>> adj(N);
    std::cout << "Undirected edges u v w (0-based, w >= 0):\n";
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        if (!(std::cin >> u >> v >> w) || u < 0 || v < 0 || u >= N || v >= N || w < 0) return 1;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    int a, b;
    std::cout << "Start and finish: ";
    if (!(std::cin >> a >> b) || a < 0 || b < 0 || a >= N || b >= N) return 1;
    std::vector<long long> d;
    std::vector<int> parent;
    Dijkstra(adj, a, d, parent);
    if (d[b] == INF) { std::cout << "No path\n"; return 0; }
    std::cout << "Distance: " << d[b] << '\n';
    std::vector<int> path;
    for (int v = b; v != -1; v = parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    for (int v : path) std::cout << v << ' ';
    std::cout << '\n';
}
