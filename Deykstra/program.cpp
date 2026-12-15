#include "program.h"

Heap::Heap() : a(1) {}

bool Heap::empty() const
{
    return a.size() == 1;
}

bool read_graph(Graph &g, int m)
{
    int u, v;
    int n = g.size();
    double w;

    for (int i = 0; i < m; i++)
    {
        cout << "First vertex: ";
        cin >> u;

        cout << "Second vertex: ";
        cin >> v;

        cout << "Edge weight: ";
        cin >> w;

        cout << '\n';

        if (!cin) return false;

        if (u < 0 || u >= n || v < 0 || v >= n || w < 0)
            return false;

        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    return true;
}

void Heap::push(Item x)
{
    a.push_back(x);
    int i = a.size() - 1; //индекс этой пары

    while (i > 1 && a[i] < a[i / 2])
    {
        swap(a[i], a[i / 2]);
        i /= 2;
    }
}

Item Heap::pop()
{
    Item res = a[1];
    a[1] = a.back();
    a.pop_back();

    int i = 1, n = a.size() - 1;

    while (i <= n / 2)
    {
        int j = 2 * i;
        if (j < n && a[j + 1] < a[j]) j++;
        if (a[i] <= a[j]) break;

        swap(a[i], a[j]);
        i = j;
    }

    return res;
}

double dijkstra(const Graph &g, int s, int t, vector<int> &prev)
{
    vector<double> d(g.size(), -1);
    vector<bool> used(g.size(), false);
    Heap q;

    d[s] = 0;
    q.push({0, s});

    while (!q.empty())
    {
        Item a = q.pop();
        int u = a.second;

        if (used[u] || a.first > d[u]) continue;

        used[u] = true;
        if (u == t) break;

        for (Edge e : g[u])
        {
            int v = e.first;
            if (used[v]) continue;

            double w = d[u] + e.second;

            if (d[v] < 0 || w < d[v])
            {
                d[v] = w;
                prev[v] = u;
                q.push({w, v});
            }
        }
    }

    return d[t];
}

void write_path(int t, const vector<int> &prev, double dist)
{
    if (dist < 0)
    {
        cout << "Путь не найден\n";
        return;
    }

    vector<int> path;

    for (int i = t; i != -1; i = prev[i])
        path.push_back(i);

    cout << "Путь: ";
    for (int i = (int)path.size() - 1; i >= 0; i--)
    {
        cout << path[i];
        if (i > 0) cout << " -> ";
    }

    cout << "\nДлина: " << dist << '\n';
}