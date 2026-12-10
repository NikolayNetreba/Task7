#include "tree.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

Node* node_ctor(NodeType type, double val, int code, int var_idx, Node* left, Node* right) {
    Node* node = (Node*)calloc(1, sizeof(*node));
    assert(node);

    node->type = type;
    node->val = val;
    node->code = code;
    node->var_idx = var_idx;
    node->left = left;
    node->right = right;

    return node;
}

Node* copy_node(Node* node) {
    return node_ctor(node->type, node->val, node->code, node->var_idx, node->left, node->right);
}

VarTable* var_table_init(size_t size) {
    VarTable* table = (VarTable*)calloc(1, sizeof(*table));
    if (!table) {
        return NULL;
    }
    table->names = (const char**)calloc(size, sizeof(*table->names));
    table->size = 0;
    table->capacity = size;

    return table;
}

void node_dtor(Node* node) {
    if (node == NULL)
        return;

    node_dtor(node->left);
    node_dtor(node->right);
    free(node);
}

Node* make_num(double val) {
    return node_ctor(NODE_NUM, val, 0, 0, NULL, NULL);
}

Node* make_var(size_t var_idx) {
    return node_ctor(NODE_VAR, 0.0, 0, var_idx, NULL, NULL);
}

Node* make_op(int op, Node* left, Node* right) {
    return node_ctor(NODE_OP, 0.0, op, 0, left, right);
}

Node* make_func(int func, Node* left, Node* right) {
    return node_ctor(NODE_FUNC, 0.0, func, 0, left, right);
}

void table_expand(VarTable* table) {
    assert(table);

    size_t new_cap = table->capacity * 2 + 1;
    const char** new_names = (const char**)realloc(table->names, new_cap * size_t(*new_names));
    assert(new_names != NULL);
    table->capacity = new_cap;
    table->names = new_names;
}

size_t vartable_get_or_add(VarTable* table, const char* name, size_t size) {
    assert(table);
    assert(name);

    for (int i = 0; i < table->size; i++) {
        if (strcmp(table->names[i], name) == 0)
            return i;
    }

    if (table->size >= table->capacity) {
        table_expand(table);
    }

    char* copy = (char*)calloc(size, sizeof(char));
    assert(copy);
    memcpy(copy, name, size);

    table->names[table->size] = copy;

    return table->size++;
}
