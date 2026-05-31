#include <assert.h>
#include <string.h>
#include "huffman_tree.h"
#include "pqueue.h"

static void build_and_check(unsigned int freqs[256]) {
    struct PQueue* queue = create_pqueue();
    for (int i = 0; i < 256; i++) {
        if (freqs[i] > 0) {
            pqueue_insert(queue, create_leaf_tree(freqs[i], (unsigned char)i), freqs[i]);
        }
    }

    if (queue->size == 0) {
        destroy_pqueue(queue);
        return;
    }

    while (queue->size > 1) {
        struct HTree* new_tree = combine_trees(pqueue_pop(queue), pqueue_pop(queue));
        pqueue_insert(queue, new_tree, new_tree->freq);
    }

    struct HTree* tree = pqueue_pop(queue);

    struct KeyTable kt = convert_tree_to_keys(tree);

    int non_zero = 0;
    for (int i = 0; i < 256; i++) {
        if (freqs[i] > 0) {
            non_zero++;
        }
    }

    if (non_zero > 1) {
        for (int i = 0; i < 256; i++) {
            if (freqs[i] > 0) {
                assert(lookup_bit_length(kt, (unsigned char)i) > 0);
            } else {
                assert(lookup_bit_length(kt, (unsigned char)i) == 0);
            }
        }
    }

    destroy_key_table(kt);
    destroy_tree(tree);
    destroy_pqueue(queue);
}

int main(void) {
    unsigned int freqs[256] = {0};

    freqs['a'] = 10; freqs['b'] = 9; freqs['c'] = 8;
    freqs['d'] = 7;  freqs['e'] = 6; freqs['f'] = 5;
    freqs['g'] = 4;  freqs['h'] = 3; freqs['i'] = 2;
    freqs['j'] = 1;

    struct PQueue* queue = create_pqueue();
    pqueue_insert(queue, create_leaf_tree(10, 'a'), 10);
    pqueue_insert(queue, create_leaf_tree(10, 'b'), 9);
    pqueue_insert(queue, create_leaf_tree(10, 'c'), 8);
    pqueue_insert(queue, create_leaf_tree(10, 'd'), 7);
    pqueue_insert(queue, create_leaf_tree(10, 'e'), 6);
    pqueue_insert(queue, create_leaf_tree(10, 'f'), 5);
    pqueue_insert(queue, create_leaf_tree(10, 'g'), 4);
    pqueue_insert(queue, create_leaf_tree(10, 'h'), 3);
    pqueue_insert(queue, create_leaf_tree(10, 'i'), 2);
    pqueue_insert(queue, create_leaf_tree(10, 'j'), 1);

    while (queue->size > 1) {
        struct HTree* new_tree = combine_trees(pqueue_pop(queue), pqueue_pop(queue));
        pqueue_insert(queue, new_tree, new_tree->freq);
    }

    struct HTree* tree = pqueue_pop(queue);

    assert(!tree->is_leaf);
    assert(!tree->left->is_leaf);
    assert(tree->left->left->left->leaf_data == 'c');

    destroy_tree(tree);
    destroy_pqueue(queue);

    build_and_check(freqs);

    unsigned int freqs2[256] = {0};
    freqs2['A'] = 1;
    build_and_check(freqs2);

    unsigned int freqs3[256] = {0};
    freqs3['X'] = 5;
    freqs3['Y'] = 3;
    build_and_check(freqs3);

    unsigned int freqs4[256] = {0};
    build_and_check(freqs4);

    unsigned int freqs5[256] = {0};
    freqs5[0] = 100;
    freqs5[255] = 1;
    build_and_check(freqs5);

    return 0;
}
