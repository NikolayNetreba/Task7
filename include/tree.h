#pragma once

#include <stddef.h>

typedef enum {
    NODE_NUM,
    NODE_VAR,
    NODE_OP,
    NODE_FUNC
} NodeType;

typedef struct {
    NodeType type;
    double val;
    int code;
    int var_idx;

    Node* left;
    Node* right;
} Node;

typedef struct {
    const char** names;
    size_t size;
    size_t capacity;
} VarTable;

Node* make_num(double val);
Node* make_var(size_t var_idx);
Node* make_op(int op, Node* left, Node* right);
Node* make_func(int func, Node* left, Node* right);

size_t vartable_get_or_add(VarTable* table, const char* name, size_t size);
