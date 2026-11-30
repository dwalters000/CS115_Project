#include "Dijkstra.h"

//runs Dijkstra from source; numTargets 0 means finish every vertex, otherwise stop once all targets are done
void dijkstra(Graph& graph, int source, int targets[], int numTargets, int distance[], int predecessor[]) {
    int n = graph.getNumVertices();
    PriorityQueue queue;

    for (int v = 0; v < n; v++) {
        distance[v] = INF;
        predecessor[v] = -1;
    }
    distance[source] = 0;
    for (int v = 0; v < n; v++) {
        queue.enqueue(v, distance[v]);
    }

    int targetsLeft = numTargets;
    bool done = false;

    while (!queue.isEmpty() && !done) {
        int u = queue.dequeue().vertex;

        for (int t = 0; t < numTargets; t++) {
            if (targets[t] == u) {
                targetsLeft--;
            }
        }

        if (distance[u] == INF) {
            done = true;
        } else if (numTargets > 0 && targetsLeft == 0) {
            done = true;
        } else {
            int adj[maxVertices];
            int numAdjacent = graph.getAdjacent(u, adj);
            for (int i = 0; i < numAdjacent; i++) {
                int v = adj[i];
                int newDistance = distance[u] + graph.getEdge(u, v);
                if (queue.contains(v) && newDistance < distance[v]) {
                    distance[v] = newDistance;
                    predecessor[v] = u;
                    queue.decreaseKey(v, newDistance);
                }
            }
        }
    }
}

//shortest path from source to one destination
void shortestPathOne(Graph& graph, int source, int destination, int distance[], int predecessor[]) {
    int targets[1] = {destination};
    dijkstra(graph, source, targets, 1, distance, predecessor);
}

//writes the path from source to destination into path[] in forward order and returns its length;
//returns 0 if the destination is unreachable
int buildPath(const int predecessor[], int source, int destination, int path[]) {
    int length = 0;
    int v = destination;
    bool reachedSource = false;

    while (v != -1 && !reachedSource) {
        path[length] = v;
        length++;
        if (v == source) {
            reachedSource = true;
        } else {
            v = predecessor[v];
        }
    }

    if (!reachedSource) {
        return 0;
    }

    for (int i = 0; i < length / 2; i++) {
        int temp = path[i];
        path[i] = path[length - 1 - i];
        path[length - 1 - i] = temp;
    }
    return length;
}