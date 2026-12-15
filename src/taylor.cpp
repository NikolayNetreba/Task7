#include "taylor.h"

Node* taylor(Node** diff_list, int diff_var_idx, VarTable* table) {
    TEX_MATH_BEGIN();
    TEX("f(%s) = ", table->names[diff_var_idx]);
}
