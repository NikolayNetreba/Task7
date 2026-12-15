#pragma once

#include "tree.h"
#include <stdio.h>

extern FILE* tex_file;
extern VarTable* tex_table;

void tex_print_node(Node* node, Node* parent, VarTable* table);
void tex_print_tree(Node* node, VarTable* table);

#define TEX(...) fprintf(tex_file, __VA_ARGS__)
#define TEX_TREE(node, table) tex_print_tree((node), table)

#define TEX_MATH_BEGIN() TEX("\\begin{dmath*}\n")
#define TEX_MATH_END() TEX("\n\\end{dmath*}\n")

void tex_begin(VarTable* table);
void tex_end();
void tex_diff_step(Node* node, Node* result, int diff_var_idx);

bool need_brackets(const Node* node, const Node* parent);
void tex_func(Node* node, VarTable* table);
void tex_op(Node* node, Node* parent, VarTable* table);
void tex_var(Node* node, VarTable* table);
void tex_num(Node* node);

void tex_add_sub_mul(Node* node, VarTable* table);
void tex_div(Node* node, VarTable* table);
void tex_pow(Node* node, VarTable* table);
