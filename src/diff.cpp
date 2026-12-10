#include "diff.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

Node* diff(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    switch (curr_node->type) {
    case NODE_NUM:
        return diff_const(curr_node);
    case NODE_VAR:
        return diff_var(curr_node, diff_var_idx);
    case NODE_OP:
        return diff_op(curr_node, diff_var_idx);
    case NODE_FUNC:
        return diff_func(curr_node, diff_var_idx);
    default:
        return NULL;
    }
}

Node* diff_const(Node* curr_node) {
    assert(curr_node);

    return NUM(0);
}

Node* diff_var(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    if (curr_node->var_idx == diff_var_idx) {
        return NUM(1);
    } else {
        return NUM(0);
    }
}

//================== OPERATION =========================
Node* diff_op(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return diff_op_list[curr_node->code](curr_node, diff_var_idx);
}

Node* diff_sum(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return ADD(DIFF(L), DIFF(R));
}

Node* diff_mul(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return ADD(
        MUL(DIFF(L), COPY_R),
        MUL(COPY_L, DIFF(R)));
}

Node* diff_sub(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return SUB(DIFF(L), DIFF(R));
}

Node* diff_div(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return DIV(
        SUB(MUL(DIFF(L), COPY_R), MUL(COPY_L, DIFF(R))),
        POW(COPY_R, NUM(2)));
}

Node* diff_pow(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return MUL(
        MUL(
            COPY_R,
            POW(COPY_L, SUB(R, NUM(1)))),
        DIFF(L));
}

//================= FUNCTION ===================

Node* diff_func(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return diff_func_list[curr_node->type](curr_node, diff_var_idx); // подсмотренно у Степы
}

Node* diff_sin(Node* curr_node, int diff_var_idx) { return SIN(L); }
Node* diff_cos(Node* curr_node, int diff_var_idx) { return COS(L); }
Node* diff_tan(Node* curr_node, int diff_var_idx) { return TAN(L); }
Node* diff_cot(Node* curr_node, int diff_var_idx) { return COT(L); }

Node* diff_asin(Node* curr_node, int diff_var_idx) { return ASIN(L); }
Node* diff_acos(Node* curr_node, int diff_var_idx) { return ACOS(L); }
Node* diff_atan(Node* curr_node, int diff_var_idx) { return ATAN(L); }
Node* diff_acot(Node* curr_node, int diff_var_idx) { return ACOT(L); }

Node* diff_sh(Node* curr_node, int diff_var_idx) { return SH(L); }
Node* diff_ch(Node* curr_node, int diff_var_idx) { return CH(L); }
Node* diff_th(Node* curr_node, int diff_var_idx) { return TH(L); }
Node* diff_cth(Node* curr_node, int diff_var_idx) { return CTH(L); }

Node* diff_ash(Node* curr_node, int diff_var_idx) { return ASH(L); }
Node* diff_ach(Node* curr_node, int diff_var_idx) { return ACH(L); }
Node* diff_ath(Node* curr_node, int diff_var_idx) { return ATH(L); }
Node* diff_acth(Node* curr_node, int diff_var_idx) { return ACTH(L); }

Node* diff_ln(Node* curr_node, int diff_var_idx) { return LN(L); }
Node* diff_exp(Node* curr_node, int diff_var_idx) { return EXP(L); }
Node* diff_sqrt(Node* curr_node, int diff_var_idx) { return DIFF_SQRT(L); }
Node* diff_log(Node* curr_node, int diff_var_idx) {
    Node* ln_b = FUNC(FUNC_LN, COPY_R);
    Node* ln_a = FUNC(FUNC_LN, COPY_L);

    return DIFF(DIV(ln_b, ln_a));
}

//============= Свертка констант =============

bool is_num(const Node* node, double val) {
    return node != NULL && node->type == NODE_NUM && node->val == val;
}

bool is_any_num(const Node* node) {
    return node != NULL && node->type == NODE_NUM;
}

void replace_node(Node** node_ptr, Node* new_node) {
    assert(node_ptr);
    assert(new_node);

    node_dtor(*node_ptr);
    *node_ptr = new_node;
}

void keep_only_child(Node** node_ptr, Node* keep_child) {
    assert(node_ptr);
    assert(keep_child);

    Node* node = *node_ptr;
    if (node->left == keep_child) {
        node->left = NULL;
    } else if (node->right == keep_child) {
        node->right = NULL;
    }

    node_dtor(node);
    *node_ptr = keep_child;
}

bool eval_op(int op, double a, double b, double* out) {
    assert(out);

    switch (op) {
    case OP_ADD:
        *out = a + b;
        return true;
    case OP_SUB:
        *out = a - b;
        return true;
    case OP_MUL:
        *out = a * b;
        return true;
    case OP_DIV:
        if (b == 0.0) {
            return false;
        }
        *out = a / b;
        return true;
    case OP_POW:
        *out = pow(a, b);
        return true;
    default:
        return false;
    }
}

bool fold_constants(Node** node_ptr) {
    assert(node_ptr);

    Node* node = *node_ptr;
    if (node == NULL) {
        return false;
    }

    bool changed = false;

    if (node->type == NODE_OP || node->type == NODE_FUNC) {
        if (node->left != NULL) {
            changed |= fold_constants(&node->left);
        }
        if (node->right != NULL) {
            changed |= fold_constants(&node->right);
        }
    }

    if (node->type != NODE_OP) {
        return changed;
    }

    Node* l = node->left;
    Node* r = node->right;

    // const + const
    if (is_any_num(l) && is_any_num(r)) {
        double res = 0.0;
        if (eval_op(node->code, l->val, r->val, &res)) {
            replace_node(node_ptr, make_num(res));
            return true;
        }
    }

    // 0/1 */+
    switch (node->code) {
    case OP_ADD:
        if (is_num(l, 0.0) && r != NULL) {
            keep_only_child(node_ptr, r);
            return true;
        }
        if (is_num(r, 0.0) && l != NULL) {
            keep_only_child(node_ptr, l);
            return true;
        }
        break;

    case OP_MUL:
        if (is_num(l, 0.0) || is_num(r, 0.0)) {
            replace_node(node_ptr, make_num(0.0));
            return true;
        }
        if (is_num(l, 1.0) && r != NULL) {
            keep_only_child(node_ptr, r);
            return true;
        }
        if (is_num(r, 1.0) && l != NULL) {
            keep_only_child(node_ptr, l);
            return true;
        }
        break;

    default:
        break;
    }

    return changed;
}
