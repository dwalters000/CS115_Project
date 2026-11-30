#ifndef GRAPH_H
#define GRAPH_H

//weighted directed graph stored as an adjacency matrix; a weight of 0 means no edge
class Graph {
private:
    int numVertices;
    int** adjMatrix; //array of row pointers, each row is an array of n ints

public:
    //creates a graph with n vertices and no edges
    Graph(int n);
    //frees the adjacency matrix
    ~Graph();
    //copying is not allowed: two copies would free the same rows
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
    //returns the number of vertices
    int getNumVertices() const;
    //adds a one-way edge from one vertex to another with the given weight
    void addDirectedEdge(int from, int to, int weight);
    //returns the weight from v1 to v2, or 0 if there is no edge
    int getEdge(int v1, int v2) const;
    //fills adj with every vertex u that v has an edge to; returns how many were found
    int getAdjacent(int v, int adj[]) const;
};

#endif