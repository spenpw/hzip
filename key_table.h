#ifndef KEY_TABLE_H
#define KEY_TABLE_H

struct KeyTableEntry {
    unsigned int bit_length;
    unsigned int data;
};

struct KeyTable {
    struct KeyTableEntry* table;
};

struct KeyTable create_key_table();

void destroy_key_table(struct KeyTable table);

unsigned int lookup_bit_length(struct KeyTable table, unsigned char byte);

unsigned int lookup_table_value(struct KeyTable table, unsigned char byte);

void set_key_table_value(struct KeyTable table, unsigned char byte, unsigned int data, unsigned int bit_length);

#endif