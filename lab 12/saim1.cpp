
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define V 5

// Find the vertex with minimum key value
int minKey(int key[], bool visited[]) {
    int min = INT_MAX;
    int minIndex = -1;

    for (int i = 0; i < V; i++) {
        if (!visited[i] && key[i] < min) {
            min = key[i];
            minIndex = i;
        }
    }

    return minIndex;
}

// Implement Prim's MST Algorithm
void primMST(int graph[V][V]) {

    int parent[V];
    int key[V];
    bool visited[V];

    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        visited[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < V - 1; count++) {

        int u = minKey(key, visited);
        visited[u] = true;

        for (int v = 0; v < V; v++) {

            if (graph[u][v] != 0 &&
                !visited[v] &&
                graph[u][v] < key[v]) {

                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int totalDistance = 0;

    cout << "\nMinimum Spanning Tree:\n";
    cout << "Location 1 - Location 2  Distance\n";

    for (int i = 1; i < V; i++) {

        cout << "Location " << parent[i] + 1
             << " - Location " << i + 1
             << "          " << graph[i][parent[i]]
             << " km" << endl;

        totalDistance += graph[i][parent[i]];
    }

    cout << "\nTotal Minimum Distance: "
         << totalDistance << " km" << endl;
}

int main() {

    // Distance between rental car locations
    int graph[V][V] = {
        {0, 10, 0, 30, 0},
        {10, 0, 20, 0, 50},
        {0, 20, 0, 40, 10},
        {30, 0, 40, 0, 60},
        {0, 50, 10, 60, 0}
    };

    cout << "RENTAL CAR MANAGEMENT SYSTEM\n";
    cout << "Minimum Spanning Tree\n";

    primMST(graph);

    return 0;
}

