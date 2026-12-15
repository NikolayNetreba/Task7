#pragma once
#include "diff.h"
#include "fold_constants.h"
#include "tex.h"
#include "tree.h"

Node* taylor(Node** diff_list, int diff_count, int diff_var_idx, VarTable* table, int point);
