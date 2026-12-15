#include "tex.h"
#include <assert.h>
#include <stdlib.h>

bool need_brackets(const Node* node, const Node* parent);
void tex_func(Node* node, VarTable* table);
void tex_op(Node* node, Node* parent, VarTable* table);
void tex_var(Node* node, VarTable* table);
void tex_num(Node* node);

void tex_add_sub_mul(Node* node, VarTable* table);
void tex_div(Node* node, VarTable* table);
void tex_pow(Node* node, VarTable* table);

void (*const tex_op_list[])(Node* node, VarTable* table) = {
    tex_add_sub_mul, // OP_ADD
    tex_add_sub_mul, // OP_MUL
    tex_add_sub_mul, // OP_SUB
    tex_div, // OP_DIV
    tex_pow // OP_POW
};

FILE* tex_file = nullptr;

void tex_begin() {
    tex_file = fopen("diff.tex", "w");
    if (tex_file == NULL) {
        perror("ERROR OPENING TEX FILE");
        return;
    }

    TEX(
        "\\documentclass[a4paper, 12pt]{article}\n"
        "\\usepackage[utf8]{inputenc}\n"
        "\\usepackage[T2A]{fontenc}\n"
        "\\usepackage[russian]{babel}\n"
        "\\usepackage{amsmath, amssymb}\n"
        "\\usepackage[left=2cm, right=2cm, top=2cm, bottom=2cm]{geometry}\n"
        "\\usepackage{breqn}\n"
        "\\usepackage{graphicx}\n"
        "\\usepackage{float}\n"
        "\\begin{document}\n");
}

void tex_end() {
    assert(tex_file);

    TEX("\\end{document}\n");

    fclose(tex_file);
    tex_file = nullptr;

    system("pdflatex -interaction=nonstopmode -halt-on-error diff.tex");
    system("xdg-open diff.pdf");
}

void tex_num(Node* node) {
    if (node->val < 0)
        TEX("\\left(%lg\\right)", node->val);
    else
        TEX("%lg", node->val);
}

void tex_var(Node* node, VarTable* table) {
    TEX("%s", table->names[node->var_idx]);
}

void tex_op(Node* node, Node* parent, VarTable* table) {
    bool need_br = need_brackets(node, parent);
    if (need_br)
        TEX("\\left(");
    tex_op_list[node->code](node, table);
    if (need_br)
        TEX("\\right)");
}

void tex_func(Node* node, VarTable* table) {
    TEX("%s", FUNCTIONS[node->code].tex_name);

    if (node->code == FUNC_SQRT) {
        TEX("{");
        tex_print_node(node->left, node, table);
        TEX("}");
        return;
    }

    if (node->code == FUNC_LOG) {
        TEX("_{");
        tex_print_node(node->left, node, table);
        TEX("}");
    }

    TEX("\\left(");
    tex_print_node(node->code == FUNC_LOG ? node->right : node->left, node, table);
    TEX("\\right)");
}

void tex_print_node(Node* node, Node* parent, VarTable* table) {
    if (node == nullptr)
        return;

    TEX_MATH_BEGIN();
    switch (node->type) {
    case NODE_NUM:
        tex_num(node);
        break;
    case NODE_VAR:
        tex_var(node, table);
        break;
        ;
    case NODE_OP: {
        tex_op(node, parent, table);
        break;
        ;
    }
    case NODE_FUNC: {
        tex_func(node, table);
        break;
        ;
    }
    default:
        break;
        ;
    }
    TEX_MATH_END();

    return;
}

bool need_brackets(const Node* node, const Node* parent) {
    if (node == nullptr || parent == nullptr)
        return false;

    if (node->type != NODE_OP || parent->type != NODE_OP)
        return false;

    if (parent->code == OP_DIV)
        return false;

    if (parent->code == OP_POW)
        return parent->left == node;

    const int node_priority = OPERATIONS[node->code].priority;
    const int parent_priority = OPERATIONS[parent->code].priority;

    if (node_priority != parent_priority)
        return node_priority < parent_priority;

    return parent->code == OP_SUB && parent->right == node;
}

void tex_div(Node* node, VarTable* table) {
    TEX("\\frac{");
    tex_print_node(node->left, node, table);
    TEX("}{");
    tex_print_node(node->right, node, table);
    TEX("}");
}

void tex_pow(Node* node, VarTable* table) {
    TEX("{");
    tex_print_node(node->left, node, table);
    TEX("}^{");
    tex_print_node(node->right, node, table);
    TEX("}");
}

void tex_add_sub_mul(Node* node, VarTable* table) {
    tex_print_node(node->left, node, table);
    if (OPERATIONS[node->code].type == OP_MUL)
        TEX(" \\cdot ");
    else
        TEX("%s", OPERATIONS[node->code].name);
    tex_print_node(node->right, node, table);
}
