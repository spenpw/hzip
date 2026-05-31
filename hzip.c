#include <string.h>
#include <assert.h>
#include "frequency.h"
#include "pqueue.h"
#include "huffman_tree.h"
#include "io.h"

#define HEADER_SIZE (sizeof(long))

int huffman_compress(unsigned char* in_buffer, unsigned char* out_buffer, long size) {

    struct FreqTable table = generate_frequencies(in_buffer, size);
    struct PQueue* queue = create_pqueue();
    for (unsigned int character = 0; character < 0x100; character++) {
        unsigned int frequency = get_frequency(table, character);
        if (frequency) {
            struct HTree* tree = create_leaf_tree(frequency, character);
            pqueue_insert(queue, tree, frequency);
        }
    }

    if (queue->size == 0) {
        destroy_pqueue(queue);
        destroy_frequency_table(table);
        return 0;
    }

    while (queue->size > 1) {
        struct HTree* new_tree = combine_trees(pqueue_pop(queue), pqueue_pop(queue));
        assert(new_tree);
        assert(new_tree->freq);
        pqueue_insert(queue, new_tree, new_tree->freq);
    }

    struct HTree* tree = pqueue_pop(queue);
    assert(queue->size == 0);

    memcpy(out_buffer, &size, HEADER_SIZE);

    struct KeyTable key_table = convert_tree_to_keys(tree);
    int bits_written = write_key_table(out_buffer + HEADER_SIZE, key_table);
    bits_written += write_compressed_buffer(out_buffer + HEADER_SIZE + bits_written / 8, key_table, in_buffer, size);

    destroy_tree(tree);
    destroy_key_table(key_table);
    destroy_pqueue(queue);
    destroy_frequency_table(table);
    return HEADER_SIZE + (bits_written + 7) / 8;
}

int huffman_decompress(unsigned char* in_buffer, unsigned char* out_buffer) {
    long original_size;
    memcpy(&original_size, in_buffer, HEADER_SIZE);

    if (original_size <= 0) {
        return 0;
    }

    struct KeyTable table = create_key_table();
    int bits_read = read_key_table(in_buffer + HEADER_SIZE, &table);

    int bytes_written = read_compressed_buffer(
        in_buffer + HEADER_SIZE + bits_read / 8, table, out_buffer, original_size);

    destroy_key_table(table);
    return bytes_written;
}