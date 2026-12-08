#include "dump.h"

void dump_node_num(FILE* file, Node* node, int idx) {
    fprintf(file, "    node_%d [label=\"%g\", shape=ellipse, style=filled, fillcolor=\"#ccf6cf\"]\n", idx, node->val);
}

void dump_node_var(FILE* file, Node* node, int idx, VarTable* table) {
    fprintf(file, "    node_%d [label=\"%s\", shape=box, style=filled, fillcolor=\"#fff8e1\"]\n", idx, table->names[node->var_idx]);
}

void dump_node_op(FILE* file, Node* node, int idx) {
    fprintf(file, "    node_%d [label=\"%c\", shape=circle, style=filled, fillcolor=\"#e3f2fd\"]\n", idx, (char)node->code);
}

void dump_node_func(FILE* file, Node* node, int idx) {
    fprintf(file, "    node_%d [label=\"%s\", shape=invhouse, style=filled, fillcolor=\"#f3e5f5\"]\n", idx, FUNCTIONS[node->code].name);
}

void dump_node_dot(FILE* file, Node* node, int idx, VarTable* table) {
    assert(file);
    assert(node);
    assert(table);

    if (node == NULL)
        return;

    switch (node->type) {
    case NODE_NUM:
        dump_node_num(file, node, idx);
        break;
    case NODE_VAR:
        dump_node_var(file, node, idx, table);
        break;
    case NODE_OP:
        dump_node_op(file, node, idx);
        break;
    case NODE_FUNC:
        dump_node_func(file, node, idx);
        break;
    default:
        perror("unknown NODE_TYPE");
        return;
    }

    if (node->left != NULL) {
        fprintf(file, "    node_%d -> node_%d\n", idx, idx * 2 + 1);
        dump_node_dot(file, node->left, idx * 2 + 1, table);
    }

    if (node->right != NULL) {
        fprintf(file, "    node_%d -> node_%d\n", idx, idx * 2);
        dump_node_dot(file, node->right, idx * 2, table);
    }
}

void show_tree(Node* root, VarTable* table) {
    assert(root);
    assert(table);

    FILE* file = fopen("graph.dot", "w");
    if (file == NULL) {
        // DUMP_ERR
        return;
    }

    fprintf(file, "digraph Tree {\n");
    fprintf(file, "    rankdir=TB;\n");
    fprintf(file, "    splines=line;\n");
    fprintf(file, "    node [shape=record, style=filled, fillcolor=\"#E6F3FF\", color=\"#4A90E2\", fontcolor=\"#000000\", penwidth=1.5];\n");
    fprintf(file, "    edge [penwidth=1.2];\n\n");

    dump_node_dot(file, root, 1, table);

    fprintf(file, "}\n");
    fclose(file);

    system("dot -Tsvg graph.dot -o graph.svg");
    system("xdg-open graph.svg &");
}

void print_tree_stdout(Node* node, int idx) {
    if (node == NULL)
        return;

    printf("\n=============\nidx = %d, nodeType = %d\n", idx, node->type);
    printf("val=%g, code=%d, var_idx=%d\n", node->val, node->code, node->var_idx);

    printf("left = %d, right = %d\n", (node->left == NULL ? 0 : idx * 2 + 1), (node->left == NULL ? 0 : idx * 2));

    print_tree_stdout(node->left, idx * 2 + 1);
    print_tree_stdout(node->right, idx * 2);
}
