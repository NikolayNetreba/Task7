#include "diff.h"
#include "tex.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

Node* diff(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    Node* res = nullptr;
    switch (curr_node->type) {
    case NODE_NUM:
        return diff_const(curr_node);
        break;
    case NODE_VAR:
        res = diff_var(curr_node, diff_var_idx);
        break;
    case NODE_OP:
        res = diff_op(curr_node, diff_var_idx);
        break;
    case NODE_FUNC:
        res = diff_func(curr_node, diff_var_idx);
        break;
    default:
        return NULL;
    }

    // tex_diff_step(curr_node, res, diff_var_idx);
    return res;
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

// Node* diff_pow(Node* curr_node, int diff_var_idx) {
//     assert(curr_node);

//     return MUL(
//         POW(COPY_L, COPY_R),
//         ADD(
//             MUL(DIFF(R), FUNC(FUNC_LN, COPY_L)),
//             MUL(COPY_R, D_LN(L))));
// }

bool depends_on(const Node* node, int var_idx) {
    if (node == nullptr)
        return false;

    if (node->type == NODE_VAR)
        return node->var_idx == var_idx;

    return depends_on(node->left, var_idx) || depends_on(node->right, var_idx);
}

Node* diff_pow(Node* curr_node, int diff_var_idx) {
    assert(curr_node && L && R);

    const bool base_dep = depends_on(L, diff_var_idx);
    const bool exp_dep = depends_on(R, diff_var_idx);

    // (a^b)' = 0
    if (!base_dep && !exp_dep)
        return NUM(0);

    // (u^n)' = n * u^(n-1) * u'
    if (!exp_dep) {
        if (R->type == NODE_NUM && R->val == 0)
            return NUM(0);

        if (R->type == NODE_NUM && R->val == 1)
            return DIFF(L);

        Node* reduced = R->type == NODE_NUM
            ? NUM(R->val - 1)
            : SUB(COPY_R, NUM(1));

        return MUL(MUL(COPY_R, POW(COPY_L, reduced)), DIFF(L));
    }

    // (a^v)' = a^v * ln(a) * v'
    if (!base_dep)
        return MUL(
            MUL(COPY(curr_node), FUNC(FUNC_LN, COPY_L)),
            DIFF(R));

    // (u^v)' = u^v * (v' * ln(u) + v * u'/u)
    return MUL(
        COPY(curr_node),
        ADD(
            MUL(DIFF(R), FUNC(FUNC_LN, COPY_L)),
            MUL(COPY_R, D_LN(L))));
}

//================= FUNCTION ===================

Node* diff_func(Node* curr_node, int diff_var_idx) {
    assert(curr_node);

    return diff_func_list[curr_node->code](curr_node, diff_var_idx);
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
