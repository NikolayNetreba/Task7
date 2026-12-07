#include "tree.h"
#include <assert.h>
#include <stdlib.h>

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
