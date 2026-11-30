#include "PriorityQueue.h"

//swaps two entries and updates their positions
void PriorityQueue::swapNodes(int i, int j) {
    PQNode temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
    positionInHeap[heap[i].vertex] = i;
    positionInHeap[heap[j].vertex] = j;
}

//moves the entry at i up while it is smaller than its parent
void PriorityQueue::siftUp(int i) {
    while (i > 0 && heap[i].distance < heap[(i - 1) / 2].distance) {
        int parent = (i - 1) / 2;
        swapNodes(i, parent);
        i = parent;
    }
}

//moves the entry at i down while a child is smaller than it
void PriorityQueue::siftDown(int i) {
    bool done = false;
    while (2 * i + 1 < count && !done) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (heap[left].distance < heap[smallest].distance) {
            smallest = left;
        }
        if (right < count && heap[right].distance < heap[smallest].distance) {
            smallest = right;
        }
        if (smallest == i) {
            done = true;
        } else {
            swapNodes(i, smallest);
            i = smallest;
        }
    }
}

//creates an empty queue
PriorityQueue::PriorityQueue() : count(0) {
    for (int v = 0; v < maxVertices; v++) {
        positionInHeap[v] = -1;
    }
}

//returns true if the queue has no entries
bool PriorityQueue::isEmpty() const {
    return count == 0;
}

//returns true if the vertex is currently in the queue
bool PriorityQueue::contains(int vertex) const {
    return positionInHeap[vertex] != -1;
}

//adds a vertex with its distance
void PriorityQueue::enqueue(int vertex, int distance) {
    heap[count].vertex = vertex;
    heap[count].distance = distance;
    positionInHeap[vertex] = count;
    count++;
    siftUp(count - 1);
}

//removes and returns the entry with the smallest distance; the queue must not be empty
PQNode PriorityQueue::dequeue() {
    PQNode top = heap[0];
    count--;
    if (count > 0) {
        heap[0] = heap[count];
        positionInHeap[heap[0].vertex] = 0;
        siftDown(0);
    }
    positionInHeap[top.vertex] = -1;
    return top;
}

//lowers the distance of a vertex that is already in the queue
void PriorityQueue::decreaseKey(int vertex, int newDistance) {
    int i = positionInHeap[vertex];
    heap[i].distance = newDistance;
    siftUp(i);
}