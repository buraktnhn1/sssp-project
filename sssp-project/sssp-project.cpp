#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <queue>
#include <chrono>
#include <iomanip>

using namespace std;

const long long INF = 1e18;

struct Edge {
    int to;
    int weight;
};

typedef vector<vector<Edge>> Graph;

// --- 1. DATA READING ---
void readDIMACS(string filename, Graph& adj, int& numNodes, long long& numEdges) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: File not found!" << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == 'c') continue;
        stringstream ss(line);
        char type;
        if (line[0] == 'p') {
            string format;
            ss >> type >> format >> numNodes >> numEdges;
            adj.assign(numNodes + 1, vector<Edge>());
        }
        else if (line[0] == 'a') {
            int u, v, w;
            ss >> type >> u >> v >> w;
            if (u <= numNodes) adj[u].push_back({ v, w });
        }
    }
    file.close();
}

// --- 2. DIJKSTRA ALGORITHM ---
void runDijkstra(int startNode, int numNodes, const Graph& adj) {
    vector<long long> dist(numNodes + 1, INF);
    dist[startNode] = 0;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.push({ 0, startNode });

    auto start = chrono::high_resolution_clock::now();
    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (const auto& edge : adj[u]) {
            if (dist[u] + edge.weight < dist[edge.to]) {
                dist[edge.to] = dist[u] + edge.weight;
                pq.push({ dist[edge.to], edge.to });
            }
        }
    }
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    cout << "[Dijkstra] Success. Time: " << fixed << setprecision(6) << duration.count() << " seconds" << endl;
}

// --- 3. BELLMAN-FORD ALGORITHM ---
void runBellmanFord(int startNode, int numNodes, const Graph& adj) {
    vector<long long> dist(numNodes + 1, INF);
    dist[startNode] = 0;

    cout << "[Bellman-Ford] Starting... (This may take several minutes)" << endl;
    auto start = chrono::high_resolution_clock::now();

    for (int i = 1; i <= numNodes - 1; ++i) {
        bool changed = false;
        for (int u = 1; u <= numNodes; ++u) {
            if (dist[u] == INF) continue;
            for (const auto& e : adj[u]) {
                if (dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight;
                    changed = true;
                }
            }
        }
        if (!changed) break; // Optimization: Early exit
        if (i % 100 == 0) cout << "Iteration " << i << " completed..." << endl;
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    cout << "[Bellman-Ford] Success. Time: " << duration.count() << " seconds" << endl;
}

int main() {
    Graph adj;
    int nodes = 0;
    long long edges = 0;
    string fileName = "C:\\Users\\hp\\Desktop\\sssp-project\\test3.gr";

    cout << "Reading File..." << endl;
    readDIMACS(fileName, adj, nodes, edges);

    if (nodes > 0) {
        cout << "Nodes: " << nodes << " | Edges: " << edges << endl;

        runDijkstra(1, nodes, adj);
        runBellmanFord(1, nodes, adj); 
    }

    cout << "\nPress Enter to exit..." << endl;
    cin.get();
    return 0;
}