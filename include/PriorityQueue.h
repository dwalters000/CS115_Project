#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

//largest number of vertices the queue can hold
const int maxVertices = 5000;

//one queue entry: a vertex and its current distance from the source
struct PQNode {
    int vertex;
    int distance;
};

//min-heap of vertices keyed by distance
class PriorityQueue {
private:
    PQNode heap[maxVertices];
    int positionInHeap[maxVertices]; //where each vertex is in heap (-1 = not in queue)
    int count;

    //swaps two entries and updates their positions
    void swapNodes(int i, int j);
    //moves the entry at i up while it is smaller than its parent
    void siftUp(int i);
    //moves the entry at i down while a child is smaller than it
    void siftDown(int i);

public:
    //creates an empty queue
    PriorityQueue();
    //returns true if the queue has no entries
    bool isEmpty() const;
    //returns true if the vertex is currently in the queue
    bool contains(int vertex) const;
    //adds a vertex with its distance
    void enqueue(int vertex, int distance);
    //removes and returns the entry with the smallest distance; the queue must not be empty
    PQNode dequeue();
    //lowers the distance of a vertex that is already in the queue
    void decreaseKey(int vertex, int newDistance);
};

#endif