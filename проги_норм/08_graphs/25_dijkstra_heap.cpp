#include <iostream>
#include <algorithm>
#include <climits>
#include <queue>
#include <vector>
#include <utility>
#include <functional>

struct Edge {
    int to, w;
};

const long long INF = LLONG_MAX;

void Dijkstra(Edge** adj, int deg[], int N, int a, long long d[], int parent[]) {
    bool used[N];
    for (int v = 0; v < N; v++) {
        used[v] = false;
        d[v] = INF;
        parent[v] = -1;
    }
    d[a] = 0;
    std::priority_queue<std::pair<long long, int>,
                        std::vector<std::pair<long long, int>>,
                        std::greater<std::pair<long long, int>>> q;
    q.push({0, a});
    while (!q.empty()) {
        int v = q.top().second;
        long long dv = q.top().first;
        q.pop();
        if (used[v] || dv != d[v]) continue;
        used[v] = true;
        for (int i = 0; i < deg[v]; i++) {
            int u = adj[v][i].to;
            int w = adj[v][i].w;
            if (!used[u] && d[v] <= INF - w && d[v] + w < d[u]) {
                d[u] = d[v] + w;
                parent[u] = v;
                q.push({d[u], u});
            }
        }
    }
}

int main() {
    int N, M;
    std::cin >> N >> M;
    if (!std::cin || N <= 0 || M < 0) return 0;
    int* U = new int[M];
    int* V = new int[M];
    int* W = new int[M];
    int deg[N];
    for (int v = 0; v < N; v++) deg[v] = 0;
    // Ввод рёбер неориентированного графа; вершины от 0 до N-1.
    for (int i = 0; i < M; i++) {
        std::cin >> U[i] >> V[i] >> W[i];
        if (!std::cin || U[i] < 0 || U[i] >= N || V[i] < 0 || V[i] >= N || W[i] < 0) {
            delete[] U;
            delete[] V;
            delete[] W;
            return 0;
        }
        deg[U[i]]++;
        deg[V[i]]++;
    }
    int a, b;
    std::cin >> a >> b;
    if (!std::cin || a < 0 || a >= N || b < 0 || b >= N) {
        delete[] U;
        delete[] V;
        delete[] W;
        return 0;
    }
    Edge* adj[N];
    for (int v = 0; v < N; v++) {
        adj[v] = new Edge[deg[v]];
        deg[v] = 0;
    }
    for (int i = 0; i < M; i++) {
        int u = U[i], v = V[i];
        adj[u][deg[u]++] = {v, W[i]};
        adj[v][deg[v]++] = {u, W[i]};
    }
    delete[] U;
    delete[] V;
    delete[] W;
    long long dist[N];
    int parent[N];
    Dijkstra(adj, deg, N, a, dist, parent);
    if (dist[b] == INF) std::cout << "Пути нет\n";
    else {
        std::cout << "Расстояние: " << dist[b] << '\n';
        int path[N], k = 0;
        for (int v = b; v != -1; v = parent[v]) path[k++] = v;
        for (int i = k - 1; i >= 0; i--) std::cout << path[i] << ' ';
        std::cout << '\n';
    }
    for (int v = 0; v < N; v++) delete[] adj[v];
}
