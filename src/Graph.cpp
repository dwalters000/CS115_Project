#include "Graph.h"

//creates a graph with n vertices and no edges
Graph::Graph(int n) : numVertices(n), adjMatrix(new int*[n]) {
    for (int i = 0; i < n; i++) {
        adjMatrix[i] = new int[n];
        for (int j = 0; j < n; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}

//frees each row, then the array of row pointers
Graph::~Graph() {
    for (int i = 0; i < numVertices; i++) {
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
}

//returns the number of vertices
int Graph::getNumVertices() const {
    return numVertices;
}

//adds a one-way edge from one vertex to another with the given weight
void Graph::addDirectedEdge(int from, int to, int weight) {
    adjMatrix[from][to] = weight;
}

//returns the weight from v1 to v2, or 0 if there is no edge
int Graph::getEdge(int v1, int v2) const {
    return adjMatrix[v1][v2];
}

//fills adj with every vertex u that v has an edge to; returns how many were found
int Graph::getAdjacent(int v, int adj[]) const {
    int count = 0;
    for (int u = 0; u < numVertices; u++) {
        if (adjMatrix[v][u] != 0) {
            adj[count] = u;
            count++;
        }
    }
    return count;
}