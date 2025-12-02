#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <cstdint>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <limits>

struct Edge {
    int to;
    int64_t w;
    Edge(int _to = 0, int64_t _w = 0) : to(_to), w(_w) {}
};

struct Graph {
    int n;
    int64_t m;
    bool directed;
    std::vector<std::vector<Edge>> adj;

    Graph(int _n = 0, bool _directed = true) {
        n = _n;
        m = 0;
        directed = _directed;
        adj.assign(n, std::vector<Edge>());
    }

    void add_edge(int u, int v, int64_t w) {
        if (u < 0 || u >= n || v < 0 || v >= n) return;
        adj[u].push_back(Edge(v, w));
        m++;
        if (!directed) {
            adj[v].push_back(Edge(u, w));
            m++;
        }
    }

    static Graph from_edgelist_file(const std::string &filename, bool directed = true) {
        std::ifstream in(filename);
        if (!in) {
            std::cerr << "Erro ao abrir arquivo: " << filename << "\n";
            return Graph();
        }

        int n;
        int64_t m;
        in >> n >> m;
        Graph G(n, directed);

        for (int64_t i = 0; i < m; i++) {
            int u, v;
            int64_t w;
            in >> u >> v >> w;
            G.add_edge(u, v, w);
        }
        return G;
    }

    int64_t edge_count() const {
        int64_t total = 0;
        for (int u = 0; u < n; u++)
            total += adj[u].size();
        return total;
    }
};

#endif
