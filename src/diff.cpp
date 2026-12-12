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
        POW(COPY_L, COPY_R),
        ADD(
            MUL(DIFF(R), FUNC(FUNC_LN, COPY_L)),
            MUL(COPY_R, D_LN(L))));
}

//================= FUNCTION ===================

Node* diff_func(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return diff_func_list[curr_node->code](curr_node, diff_var_idx); // подсмотренно у Степы
}

Node* diff_sin(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_SIN(L);
}
Node* diff_cos(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_COS(L);
}
Node* diff_tan(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_TAN(L);
}
Node* diff_cot(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_COT(L);
}

Node* diff_asin(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ASIN(L);
}
Node* diff_acos(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ACOS(L);
}
Node* diff_atan(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ATAN(L);
}
Node* diff_acot(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ACOT(L);
}

Node* diff_sh(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_SH(L);
}
Node* diff_ch(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_CH(L);
}
Node* diff_th(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_TH(L);
}
Node* diff_cth(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_CTH(L);
}

Node* diff_ash(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ASH(L);
}
Node* diff_ach(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ACH(L);
}
Node* diff_ath(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ATH(L);
}
Node* diff_acth(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_ACTH(L);
}

Node* diff_ln(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_LN(L);
}
Node* diff_exp(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_EXP(L);
}
Node* diff_sqrt(Node* curr_node, int diff_var_idx) {
    assert(curr_node);
    return D_SQRT(L);
}
Node* diff_log(Node* curr_node, int diff_var_idx) {
    Node* tmp = DIV(FUNC(FUNC_LN, COPY_R), FUNC(FUNC_LN, COPY_L));
    Node* res = DIFF(tmp);
    node_dtor(tmp);

    return res;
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

#include <stdio.h>

bool fold_constants(Node** node_ptr) {
    assert(node_ptr);

    Node* node = *node_ptr;
    if (node == NULL) {
        return false;
    }

    // printf("\n=============\n nodeType = %d\n", node->type);
    // if (node->type == NODE_OP)
    //     printf("val = %s\n", OPERATIONS[node->code].name);
    // printf("val=%g, code=%d, var_idx=%d\n", node->val, node->code, node->var_idx);

    bool changed = false;

    if (node->type == NODE_OP || node->type == NODE_FUNC) {
        if (node->left != NULL) {
            changed |= fold_constants(&node->left);
        }
        if (node->right != NULL) {
            changed |= fold_constants(&node->right);
        }
    }

    if (node->type == NODE_FUNC) { }

    if (node->type != NODE_OP) {
        return changed;
    }

    Node* l = node->left;
    Node* r = node->right;
    if (l == NULL || r == NULL)
        return changed;

    // const + const
    if (is_any_num(l) && is_any_num(r)) {
        double res = 0.0;
        if (eval_op(node->code, l->val, r->val, &res)) {
            replace_node(node_ptr, make_num(res));
            return true;
        }
    }

    switch (node->code) {
    case OP_DIV:
        if (is_num(l, 0) && !is_num(r, 0)) {
            replace_node(node_ptr, make_num(0));
            return true;
        }
        if (is_num(r, 1)) {
            keep_only_child(node_ptr, l);
            return true;
        }
        break;

    case OP_ADD:
        if (is_num(l, 0)) {
            keep_only_child(node_ptr, r);
            return true;
        }
        if (is_num(r, 0)) {
            keep_only_child(node_ptr, l);
            return true;
        }
        break;

    case OP_SUB:
        if (is_num(r, 0)) {
            keep_only_child(node_ptr, l);
            return true;
        }
        if (is_num(l, 0)) {
            node_dtor(l);
            node->code = OP_MUL;
            node->left = make_num(-1);
            return true;
        }
        break;

    case OP_MUL: {
        if (is_num(l, 0) || is_num(r, 0)) {
            replace_node(node_ptr, make_num(0));
            return true;
        }
        if (is_num(l, 1) && r != NULL) {
            keep_only_child(node_ptr, r);
            return true;
        }
        if (is_num(r, 1) && l != NULL) {
            keep_only_child(node_ptr, l);
            return true;
        }

        Node* num_child = NULL;
        Node* val_child = NULL;

        if (is_any_num(r) && l->type == NODE_OP && l->code == OP_MUL) {
            num_child = r;
            val_child = l;
        } else if (is_any_num(l) && r->type == NODE_OP && r->code == OP_MUL) {
            num_child = l;
            val_child = r;
        }

        if (num_child != NULL && (is_any_num(val_child->left) || is_any_num(val_child->right))) {
            Node** inner_num = is_any_num(val_child->right) ? &val_child->right : &val_child->left;
            Node** inner_var = is_any_num(val_child->right) ? &val_child->left : &val_child->right;

            double res = 0.0;
            if (eval_op(node->code, num_child->val, (*inner_num)->val, &res)) {
                Node* u = *inner_var;
                *inner_var = NULL;

                node_dtor(val_child);
                node_dtor(num_child);

                node->left = u;
                node->right = make_num(res);
                return true;
            }
            break;
        }
    }
    default:
        break;
    }

    return changed;
}
