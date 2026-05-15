#include "MaxFlow.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

int main() {

    string filename;

    cout << "Enter input file name: ";
    cin >> filename;

    ifstream inputFile(filename);

    if (!inputFile) {
        cout << "Error opening file.\n";
        return 1;
    }

    string line;

    getline(inputFile, line);

    stringstream ss(line);

    int V, E, S, T;
    char comma;

    ss >> V >> comma >> E >> comma >> S >> comma >> T;

    vector<vector<int>> graph(V, vector<int>(V, 0));

    int maxInput = 0;
    int maxOutput = 0;

    while (getline(inputFile, line)) {

        stringstream edgeStream(line);

        int u, v, capacity;

        edgeStream >> u >> comma >> v >> comma >> capacity;

        graph[u][v] = capacity;

        if (u == S) {
            maxOutput += capacity;
        }

        if (v == T) {
            maxInput += capacity;
        }
    }

    inputFile.close();

    MaxFlow mf(V);

    int maximumFlow = mf.fordFulkerson(graph, S, T);

    cout << "\nMaximum Flow = " << maximumFlow << endl;
    cout << "Maximum Input = " << maxInput << endl;
    cout << "Maximum Output = " << maxOutput << endl;

    return 0;
}