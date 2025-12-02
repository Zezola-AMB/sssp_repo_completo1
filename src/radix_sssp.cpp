#include "graph.h"
#include <vector>
#include <cstdint>
#include <limits>
#include <chrono>
#include <iostream>

using namespace std;
using Clock = chrono::high_resolution_clock;

static inline int highest_bit(uint64_t x) {
    if (x == 0) return -1;
    return 63 - __builtin_clzll(x);
}

template<typename T>
struct RadixHeap {
    static const int B = 64;
    vector<vector<pair<uint64_t,T> > > buckets;
    uint64_t last;
    size_t sz;

    RadixHeap() {
        buckets.assign(B + 1, vector<pair<uint64_t,T> >());
        last = 0;
        sz = 0;
    }

    bool empty() const { return sz == 0; }

    int index_of(uint64_t k, uint64_t ref) const {
        uint64_t diff = k ^ ref;
        if (diff == 0) return 0;
        return highest_bit(diff) + 1;
    }

    void push(uint64_t k, const T &v) {
        int i = index_of(k, last);
        buckets[i].push_back(make_pair(k, v));
        sz++;
    }

    pair<uint64_t,T> pop() {
        if (buckets[0].empty()) {
            int i = 1;
            while (i <= B && buckets[i].empty()) i++;

            uint64_t new_last = numeric_limits<uint64_t>::max();
            for (size_t j = 0; j < buckets[i].size(); j++) {
                if (buckets[i][j].first < new_last)
                    new_last = buckets[i][j].first;
            }

            for (size_t j = 0; j < buckets[i].size(); j++) {
                pair<uint64_t,T> p = buckets[i][j];
                int bi = index_of(p.first, new_last);
                buckets[bi].push_back(p);
            }

            buckets[i].clear();
            last = new_last;
        }

        pair<uint64_t,T> res = buckets[0].back();
        buckets[0].pop_back();
        sz--;
        return res;
    }
};

int main(int argc, char** argv) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " arquivo [source]\n";
        return 1;
    }

    string filename = argv[1];
    int source = (argc >= 3 ? atoi(argv[2]) : 0);

    Graph G = Graph::from_edgelist_file(filename, true);

    const uint64_t INF = numeric_limits<uint64_t>::max() / 8;
    vector<uint64_t> dist(G.n, INF);
    dist[source] = 0;

    RadixHeap<int> pq;
    pq.push(0ULL, source);

    auto t0 = Clock::now();

    while (!pq.empty()) {
        pair<uint64_t,int> item = pq.pop();
        uint64_t d = item.first;
        int u = item.second;

        if (d != dist[u]) continue;

        for (size_t i = 0; i < G.adj[u].size(); i++) {
            const Edge &e = G.adj[u][i];
            uint64_t nd = d + (uint64_t)e.w;
            int v = e.to;

            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(nd, v);
            }
        }
    }

    auto t1 = Clock::now();
    cout << "Tempo: " << chrono::duration<double>(t1 - t0).count() << "s\n";

    for (int i = 0; i < G.n; i++)
        cout << i << " " << dist[i] << "\n";

    return 0;
}
