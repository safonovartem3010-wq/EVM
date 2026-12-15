#include "program.h"

int main(void)
{
    int s, t, n, m;

    cout << "Start vertex: ";
    cin >> s;

    cout << "End vertex: ";
    cin >> t;

    cout << "Number of vertices: ";
    cin >> n;

    cout << "Number of edges: ";
    cin >> m;

    if (!cin) return 1;
    if (n <= 0 || m < 0 || s < 0 || s >= n || t < 0 || t >= n) return 1;

    Graph g(n);
    vector<int> prev(n, -1);

    if (!read_graph(g, m)) return 1;

    double dist = dijkstra(g, s, t, prev);
    write_path(t, prev, dist);

    return 0;
}