#include <stdlib.h>
#include <stdio.h>
#include "frequency.h"

struct FreqTable create_frequency_table() {
    struct FreqTable table;
    table.table = calloc(0x100, sizeof(unsigned int));
    return table;
}

void destroy_frequency_table(struct FreqTable table) {
    free(table.table);
}

unsigned int get_frequency(const struct FreqTable table, const unsigned char byte) {
    return table.table[byte];
}

void increment_frequency(struct FreqTable table, const unsigned char byte) {
    table.table[byte] += 1;
}

struct FreqTable generate_frequencies(const unsigned char* buffer, long size) {
    struct FreqTable table = create_frequency_table();
    for (long position = 0; position < size; position++) {
        increment_frequency(table, buffer[position]);
    }
    return table;
}

void print_frequency_table(struct FreqTable table) {
    for (unsigned int character = 0; character < 0x100; character++) {
        printf("%u(%c): %u\n", character, character, get_frequency(table, character));
    }
}
