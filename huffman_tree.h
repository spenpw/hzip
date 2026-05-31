#include <stdbool.h>
#include "key_table.h"

struct HTree {
    struct HTree* left;
    struct HTree* right;
    unsigned int freq;
    bool is_leaf;
    unsigned char leaf_data;
};

struct HTree* combine_trees(struct HTree* tree_1, struct HTree* tree_2);
struct HTree* create_leaf_tree(unsigned int freq, unsigned char data);
void destroy_tree(struct HTree* tree);
struct KeyTable convert_tree_to_keys(struct HTree* tree);