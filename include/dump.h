#pragma once

#include "tree.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define TEX()

void show_tree(Node* root, VarTable* table);
void print_tree_stdout(Node* node, int idx);
