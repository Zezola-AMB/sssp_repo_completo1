#include "graph.h"
#include <queue>
#include <limits>
#include <chrono>
#include <iostream>

using namespace std;
using Clock = chrono::high_resolution_clock;

int main(int argc, char** argv) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <arquivo> [source]\n";
        return 1;
    }

    string filename = argv[1];
    int source = (argc >= 3 ? atoi(argv[2]) : 0);

    Graph G = Graph::from_edgelist_file(filename, true);

    const int64_t INF = numeric_limits<int64_t>::max() / 4;
    vector<int64_t> dist(G.n, INF);

    dist[source] = 0;

    typedef pair<int64_t,int> P;
    priority_queue<P, vector<P>, greater<P> > pq;
    pq.push(P(0, source));

    auto t0 = Clock::now();

    while (!pq.empty()) {
        P top = pq.top();
        pq.pop();

        int64_t d = top.first;
        int u = top.second;

        if (d != dist[u]) continue;

        for (size_t i = 0; i < G.adj[u].size(); i++) {
            const Edge &e = G.adj[u][i];
            int v = e.to;
            int64_t nd = d + e.w;

            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(P(nd, v));
            }
        }
    }

    auto t1 = Clock::now();
    cout << "Tempo: " << chrono::duration<double>(t1 - t0).count() << "s\n";

    for (int i = 0; i < G.n; i++)
        cout << i << " " << dist[i] << "\n";

    return 0;
}
