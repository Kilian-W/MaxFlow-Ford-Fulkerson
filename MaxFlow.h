#pragma once
#include <vector>
#include <queue>

using namespace std;

class MaxFlow {
private:
	int V;

    bool bfs(vector<vector<int>>& residualGraph, int source, int sink, vector<int>& parent) {

        vector<bool> visited(V, false);
        queue<int> q;

        q.push(source);
        visited[source] = true;
        parent[source] = -1;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v = 0; v < V; v++) {

                if (!visited[v] && residualGraph[u][v] > 0) {
                    q.push(v);
                    parent[v] = u;
                    visited[v] = true;
                }
            }
        }
        return visited[sink];
    }

public:
    MaxFlow(int vertices) {
        V = vertices;
    }

    int fordFulkerson(vector<vector<int>>& graph, int source, int sink) {

        vector<vector<int>> residualGraph = graph;

        vector<int> parent(V);

        int maxFlow = 0;

        while (bfs(residualGraph, source, sink, parent)) {

            int pathFlow = INT_MAX;

            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                pathFlow = min(pathFlow, residualGraph[u][v]);
            }

            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];

                residualGraph[u][v] -= pathFlow;
                residualGraph[v][u] += pathFlow;
            }

            maxFlow += pathFlow;
        }

        return maxFlow;
    }
};

