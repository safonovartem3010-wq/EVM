#include <iostream>
#include <algorithm>

void Wave(int** adj, int deg[], int N, int a, int dist[], int parent[]) {
    int A[N], B[N];
    int* V0 = A;
    int* V1 = B;
    int n0 = 1, n1 = 0;
    for (int v = 0; v < N; v++) {
        dist[v] = -1;
        parent[v] = -1;
    }
    dist[a] = 0;
    V0[0] = a;
    while (n0 > 0) {
        for (int i = 0; i < n0; i++) {
            int v = V0[i];
            for (int j = 0; j < deg[v]; j++) {
                int u = adj[v][j];
                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    parent[u] = v;
                    V1[n1++] = u;
                }
            }
        }
        std::swap(V0, V1);
        n0 = n1;
        n1 = 0;
    }
}

int main() {
    int N, M;
    std::cin >> N >> M;
    if (!std::cin || N <= 0 || M < 0) return 0;
    int* U = new int[M];
    int* V = new int[M];
    int deg[N];
    for (int v = 0; v < N; v++) deg[v] = 0;
    // Ввод рёбер неориентированного графа; вершины от 0 до N-1.
    for (int i = 0; i < M; i++) {
        std::cin >> U[i] >> V[i];
        if (!std::cin || U[i] < 0 || U[i] >= N || V[i] < 0 || V[i] >= N) {
            delete[] U;
            delete[] V;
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
        return 0;
    }
    int* adj[N];
    for (int v = 0; v < N; v++) {
        adj[v] = new int[deg[v]];
        deg[v] = 0;
    }
    for (int i = 0; i < M; i++) {
        int u = U[i], v = V[i];
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
    }
    delete[] U;
    delete[] V;
    int dist[N];
    int parent[N];
    Wave(adj, deg, N, a, dist, parent);
    if (dist[b] == -1) std::cout << "Пути нет\n";
    else {
        std::cout << "Расстояние: " << dist[b] << '\n';
        int path[N], k = 0;
        for (int v = b; v != -1; v = parent[v]) path[k++] = v;
        for (int i = k - 1; i >= 0; i--) std::cout << path[i] << ' ';
        std::cout << '\n';
    }
    for (int v = 0; v < N; v++) delete[] adj[v];
}
