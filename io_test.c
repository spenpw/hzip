#include <assert.h>
#include <string.h>
#include "io.h"
#include "key_table.h"

int main(void) {
    struct KeyTable table = create_key_table();
    unsigned char buffer[2048];

    int bits = write_key_table(buffer, table);
    assert(bits == 2048 * 8);

    struct KeyTable rt = create_key_table();
    int read_bits = read_key_table(buffer, &rt);
    assert(read_bits == 2048 * 8);

    for (unsigned int i = 0; i < 0x100; i++) {
        assert(lookup_bit_length(rt, i) == 0);
        assert(lookup_table_value(rt, i) == 0);
    }
    destroy_key_table(rt);

    set_key_table_value(table, 0x41, 7, 3);
    set_key_table_value(table, 0x42, 2, 3);
    bits = write_key_table(buffer, table);
    assert(bits == 2048 * 8);

    struct KeyTable rt2 = create_key_table();
    read_bits = read_key_table(buffer, &rt2);
    assert(lookup_bit_length(rt2, 0x41) == 3);
    assert(lookup_table_value(rt2, 0x41) == 7);
    assert(lookup_bit_length(rt2, 0x42) == 3);
    assert(lookup_table_value(rt2, 0x42) == 2);
    assert(lookup_bit_length(rt2, 0x00) == 0);
    destroy_key_table(rt2);

    struct KeyTable small;
    small.table = (void*)buffer;
    unsigned char comp_buf[16];
    memset(comp_buf, 0xAA, sizeof(comp_buf));
    int total = write_compressed_buffer(comp_buf, small, (unsigned char*)"", 0);
    assert(total == 0);
    assert(comp_buf[0] == 0xAA);

    memset(comp_buf, 0, sizeof(comp_buf));
    set_key_table_value(small, 'A', 0x41, 7);
    set_key_table_value(small, 'B', 0x42, 7);
    total = write_compressed_buffer(comp_buf, small, (unsigned char*)"AB", 2);
    assert(total == 14);
    assert(comp_buf[0] == 0x83);
    assert(comp_buf[1] == 0x08);

    set_key_table_value(small, 0, 0, 0);
    set_key_table_value(small, 0x41, 0, 0);
    set_key_table_value(small, 0x42, 0, 0);

    set_key_table_value(small, 'A', 1, 1);
    set_key_table_value(small, 'B', 0, 1);
    memset(comp_buf, 0, sizeof(comp_buf));
    total = write_compressed_buffer(comp_buf, small, (unsigned char*)"AB", 2);
    assert(total == 2);
    assert(comp_buf[0] == 0x80);

    memset(comp_buf, 0, sizeof(comp_buf));
    set_key_table_value(small, 'A', 0xAA, 8);
    set_key_table_value(small, 'B', 0x55, 8);
    total = write_compressed_buffer(comp_buf, small, (unsigned char*)"AB", 2);
    assert(total == 16);
    assert(comp_buf[0] == 0xAA);
    assert(comp_buf[1] == 0x55);

    destroy_key_table(table);

    return 0;
}
