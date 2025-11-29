#include <iostream>
#include <fstream>
#include <algorithm>
#include <limits>
#include <string>

using namespace std;

const long long INF = 1e18;

struct Edge {
    int from;
    int to;
    int weight;
};

Edge* loadGraph(const string& filename, int& n, int& m) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Error: file not found.\n";
        exit(1);
    }

    fin >> n >> m;
    Edge* edges = new Edge[m];

    for (int i = 0; i < m; i++) {
        fin >> edges[i].from >> edges[i].to >> edges[i].weight;
    }

    return edges;
}

bool checkNegativeWeights(Edge* edges, int m) {
    for (int i = 0; i < m; i++) {
        if (edges[i].weight < 0) return true;
    }
    return false;
}

void dijkstra(int n, int m, Edge* edges, int start, long long* dist) {
    bool* used = new bool[n + 1];

    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        used[i] = false;
    }

    dist[start] = 0;

    for (int i = 1; i <= n; i++) {
        int v = -1;

        for (int j = 1; j <= n; j++) {
            if (!used[j] && (v == -1 || dist[j] < dist[v])) {
                v = j;
            }
        }

        if (v == -1 || dist[v] == INF) break;

        used[v] = true;

        for (int j = 0; j < m; j++) {
            if (edges[j].from == v) {
                int u = edges[j].to;
                int w = edges[j].weight;

                if (dist[v] + w < dist[u]) {
                    dist[u] = dist[v] + w;
                }
            }
        }
    }

    delete[] used;
}

void printDistances(long long* dist, int n, int start) {
    cout << "\nShortest distances from vertex " << start << ":\n\n";
    cout << "Vertex   Distance\n";
    cout << "-----------------\n";

    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) {
            cout << i << "        INF\n";
        }
        else {
            cout << i << "        " << dist[i] << "\n";
        }
    }
}

int main() {
    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".txt") {
        filename += ".txt";
    }

    int n, m;
    Edge* edges = loadGraph(filename, n, m);

    if (checkNegativeWeights(edges, m)) {
        cout << "\nError: graph contains negative edge weights.\n";
        cout << "Dijkstra algorithm does not support negative weights.\n";
        cout << "Program terminated.\n";
        return 0;
    }

    int start;
    cout << "Enter start vertex: ";
    cin >> start;

    long long* dist = new long long[n + 1];

    dijkstra(n, m, edges, start, dist);

    printDistances(dist, n, start);

    delete[] edges;
    delete[] dist;

    return 0;
}
