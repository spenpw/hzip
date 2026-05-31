#include <assert.h>
#include "pqueue.h"

int main(void) {
    struct PQueue* queue = create_pqueue();
    pqueue_insert(queue, (void*)'a', 0);
    pqueue_insert(queue, (void*)'b', 10);
    pqueue_insert(queue, (void*)'c', 20);
    pqueue_insert(queue, (void*)'d', 5);
    pqueue_insert(queue, (void*)'e', 6);
    pqueue_insert(queue, (void*)'f', 4);
    pqueue_insert(queue, (void*)'g', 8);
    pqueue_insert(queue, (void*)'h', 30);
    assert(pqueue_pop(queue) == (void*)'a');
    assert(pqueue_pop(queue) == (void*)'f');
    assert(pqueue_pop(queue) == (void*)'d');
    assert(pqueue_pop(queue) == (void*)'e');
    assert(pqueue_pop(queue) == (void*)'g');
    assert(pqueue_pop(queue) == (void*)'b');
    assert(pqueue_pop(queue) == (void*)'c');
    assert(pqueue_pop(queue) == (void*)'h');
    destroy_pqueue(queue);

    queue = create_pqueue();
    pqueue_insert(queue, (void*)'x', 42);
    assert(pqueue_pop(queue) == (void*)'x');
    assert(queue->size == 0);
    destroy_pqueue(queue);

    queue = create_pqueue();
    pqueue_insert(queue, (void*)'p', 5);
    pqueue_insert(queue, (void*)'q', 5);
    pqueue_insert(queue, (void*)'r', 5);
    void* a = pqueue_pop(queue);
    void* b = pqueue_pop(queue);
    void* c = pqueue_pop(queue);
    assert((a == (void*)'p' && b == (void*)'q' && c == (void*)'r') ||
           (a == (void*)'p' && b == (void*)'r' && c == (void*)'q') ||
           (a == (void*)'q' && b == (void*)'p' && c == (void*)'r') ||
           (a == (void*)'q' && b == (void*)'r' && c == (void*)'p') ||
           (a == (void*)'r' && b == (void*)'p' && c == (void*)'q') ||
           (a == (void*)'r' && b == (void*)'q' && c == (void*)'p'));
    assert(queue->size == 0);
    destroy_pqueue(queue);

    queue = create_pqueue();
    pqueue_insert(queue, (void*)'y', 100);
    pqueue_insert(queue, (void*)'z', 10);
    assert(pqueue_pop(queue) == (void*)'z');
    assert(pqueue_pop(queue) == (void*)'y');
    assert(queue->size == 0);
    destroy_pqueue(queue);

    return 0;
}
