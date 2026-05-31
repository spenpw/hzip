#include "io.h"
#include "key_table.h"
#include "huffman_tree.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int write_key_table(unsigned char* buffer, struct KeyTable table) {
    // TODO optimize this
    memcpy(buffer, table.table, 0x100 * sizeof(struct KeyTableEntry));
    return (0x100 * sizeof(struct KeyTableEntry)) * 8;
}

int read_key_table(unsigned char* buffer, struct KeyTable* table) {
    // TODO optimize this
    memcpy(table->table, buffer, 0x100 * sizeof(struct KeyTableEntry));
    return (0x100 * sizeof(struct KeyTableEntry)) * 8;
}

int write_compressed_buffer(unsigned char* buffer, struct KeyTable table, unsigned char* input, long size) {
    unsigned int buffer_pos = 0;
    long input_pos = 0;
    unsigned char current_chunk = 0;
    unsigned int current_chunk_filled = 0;
    unsigned int total_bits_written = 0;
    while (input_pos < size) {
        unsigned int encoded_length = lookup_bit_length(table, input[input_pos]);
        unsigned int encoded_value = lookup_table_value(table, input[input_pos]);
        for (unsigned int current_value_pos = 0; current_value_pos < encoded_length; current_value_pos++) {
            current_chunk<<=1;
            current_chunk |= (encoded_value >> (encoded_length - current_value_pos - 1)) & 1;
            current_chunk_filled++;
            total_bits_written++;
            if (current_chunk_filled == 8) {
                buffer[buffer_pos] = current_chunk;
                current_chunk = 0;
                current_chunk_filled = 0;
                buffer_pos++;
            }
        }
        input_pos++;
    }
    if (current_chunk_filled > 0) {
        buffer[buffer_pos] = current_chunk << (8 - current_chunk_filled);
        buffer_pos++;
    }
    return total_bits_written;
}

static void insert_code(struct HTree* root, unsigned char byte, unsigned int code, unsigned int length) {
    struct HTree* current = root;
    for (unsigned int i = 0; i < length; i++) {
        int bit = (code >> (length - i - 1)) & 1;
        if (bit == 0) {
            if (!current->left) {
                current->left = calloc(1, sizeof(struct HTree));
                current->left->is_leaf = false;
            }
            current = current->left;
        } else {
            if (!current->right) {
                current->right = calloc(1, sizeof(struct HTree));
                current->right->is_leaf = false;
            }
            current = current->right;
        }
    }
    current->is_leaf = true;
    current->leaf_data = byte;
}

static struct HTree* rebuild_decode_tree(struct KeyTable table, int* symbol_count, unsigned char* single_byte) {
    *symbol_count = 0;
    struct HTree* root = NULL;

    for (unsigned int i = 0; i < 0x100; i++) {
        unsigned int length = lookup_bit_length(table, i);
        if (length > 0) {
            (*symbol_count)++;
            *single_byte = (unsigned char)i;
        }
    }

    if (*symbol_count <= 1) {
        return NULL;
    }

    root = calloc(1, sizeof(struct HTree));
    root->is_leaf = false;

    for (unsigned int i = 0; i < 0x100; i++) {
        unsigned int length = lookup_bit_length(table, i);
        if (length > 0) {
            unsigned int code = lookup_table_value(table, i);
            insert_code(root, (unsigned char)i, code, length);
        }
    }

    return root;
}

int read_compressed_buffer(unsigned char* buffer, struct KeyTable table, unsigned char* output, long size) {
    int symbol_count;
    unsigned char single_byte = 0;
    struct HTree* root = rebuild_decode_tree(table, &symbol_count, &single_byte);

    if (symbol_count == 0) {
        return 0;
    }

    if (symbol_count == 1) {
        memset(output, single_byte, size);
        return (int)size;
    }

    struct HTree* current = root;
    long output_pos = 0;
    unsigned int buffer_pos = 0;
    unsigned int bit_pos = 0;

    while (output_pos < size) {
        int bit = (buffer[buffer_pos] >> (7 - bit_pos)) & 1;
        bit_pos++;
        if (bit_pos == 8) {
            bit_pos = 0;
            buffer_pos++;
        }

        if (bit == 0) {
            current = current->left;
        } else {
            current = current->right;
        }

        if (current->is_leaf) {
            output[output_pos] = current->leaf_data;
            output_pos++;
            current = root;
        }
    }

    destroy_tree(root);
    return (int)output_pos;
}