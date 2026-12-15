#ifndef PROGRAM_H
#define PROGRAM_H

#include <iostream>
#include <vector>
#include <utility>
using namespace std;

typedef pair<int, double> Edge;
typedef vector<vector<Edge>> Graph;
typedef pair<double, int> Item;

class Heap
{
    vector<Item> a;
public:
    Heap();
    bool empty() const;
    void push(Item x);
    Item pop();
};

bool read_graph(Graph &g, int m);
double dijkstra(const Graph &g, int s, int t, vector<int> &prev);
void write_path(int t, const vector<int> &prev, double dist);

#endif