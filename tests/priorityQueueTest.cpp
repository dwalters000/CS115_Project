#include <iostream>
#include "PriorityQueue.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const char* label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//checks smallest-first order, membership, and decreaseKey on the queue
//returns 0 if all checks pass, 1 otherwise
int main() {
    int failures = 0;
    PriorityQueue q;
    failures += report("new queue is empty", q.isEmpty());

    q.enqueue(0, 7);
    q.enqueue(1, 3);
    q.enqueue(2, 9);
    q.enqueue(3, 1);
    q.enqueue(4, 5);
    failures += report("not empty after enqueue", !q.isEmpty());
    failures += report("contains vertex 2", q.contains(2));

    int expectedVertex[5] = {3, 1, 4, 0, 2};
    int expectedDistance[5] = {1, 3, 5, 7, 9};
    bool orderOk = true;
    for (int i = 0; i < 5; i++) {
        PQNode n = q.dequeue();
        if (n.vertex != expectedVertex[i] || n.distance != expectedDistance[i]) {
            orderOk = false;
        }
    }
    failures += report("dequeues smallest distance first", orderOk);
    failures += report("empty after draining", q.isEmpty());
    failures += report("vertex 3 no longer contained", !q.contains(3));

    PriorityQueue r;
    r.enqueue(0, 10);
    r.enqueue(1, 20);
    r.decreaseKey(1, 2);
    PQNode first = r.dequeue();
    failures += report("decreaseKey moves vertex to front", first.vertex == 1 && first.distance == 2);

    return failures == 0 ? 0 : 1;
}