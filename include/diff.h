#pragma once

#include "tree.h"

#define L ((curr_node)->left)
#define R ((curr_node)->right)
#define COPY_L copy_node(L)
#define COPY_R copy_node(R)
#define COPY(node) copy_node((node))
#define DIFF(node) diff((node), diff_var_idx)

#define NUM(x) make_num(x)

#define ADD(a, b) make_op(OP_ADD, (a), (b))
#define SUB(a, b) make_op(OP_SUB, (a), (b))
#define MUL(a, b) make_op(OP_MUL, (a), (b))
#define DIV(a, b) make_op(OP_DIV, (a), (b))
#define POW(a, b) make_op(OP_POW, (a), (b))

#define FUNC(f, arg) make_func((f), (arg), NULL)

#define FUNC(fn, arg) make_func((fn), (arg), NULL)
#define SQRT_N(x) FUNC(FUNC_SQRT, (x))

// Экспонента, логарифм и корень
#define D_EXP(x) MUL(FUNC(FUNC_EXP, COPY(x)), DIFF(x))
#define D_LN(x) MUL(DIV(NUM(1), COPY(x)), DIFF(x))
#define D_SQRT(x) MUL(DIV(NUM(1), MUL(NUM(2), SQRT_N(COPY(x)))), DIFF(x))

// Тригонометрические
#define D_SIN(x) MUL(FUNC(FUNC_COS, COPY(x)), DIFF(x))
#define D_COS(x) MUL(MUL(NUM(-1), FUNC(FUNC_SIN, COPY(x))), DIFF(x))
#define D_TAN(x) MUL(DIV(NUM(1), POW(FUNC(FUNC_COS, COPY(x)), NUM(2))), DIFF(x))
#define D_COT(x) MUL(DIV(NUM(-1), POW(FUNC(FUNC_SIN, COPY(x)), NUM(2))), DIFF(x))

// Обратные тригонометрические
#define D_ASIN(x) MUL(DIV(NUM(1), SQRT_N(SUB(NUM(1), POW(COPY(x), NUM(2))))), DIFF(x))
#define D_ACOS(x) MUL(DIV(NUM(-1), SQRT_N(SUB(NUM(1), POW(COPY(x), NUM(2))))), DIFF(x))
#define D_ATAN(x) MUL(DIV(NUM(1), ADD(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))
#define D_ACOT(x) MUL(DIV(NUM(-1), ADD(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))

// Гиперболические
#define D_SH(x) MUL(FUNC(FUNC_CH, COPY(x)), DIFF(x))
#define D_CH(x) MUL(FUNC(FUNC_SH, COPY(x)), DIFF(x))
#define D_TH(x) MUL(DIV(NUM(1), POW(FUNC(FUNC_CH, COPY(x)), NUM(2))), DIFF(x))
#define D_CTH(x) MUL(DIV(NUM(-1), POW(FUNC(FUNC_SH, COPY(x)), NUM(2))), DIFF(x))

// Обратные гиперболические
#define D_ASH(x) MUL(DIV(NUM(1), SQRT_N(ADD(POW(COPY(x), NUM(2)), NUM(1)))), DIFF(x))
#define D_ACH(x) MUL(DIV(NUM(1), SQRT_N(SUB(POW(COPY(x), NUM(2)), NUM(1)))), DIFF(x))
#define D_ATH(x) MUL(DIV(NUM(1), SUB(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))
#define D_ACTH(x) MUL(DIV(NUM(1), SUB(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))

Node* diff(Node* curr_node, int diff_var_idx);

Node* diff_const(Node* curr_node);
Node* diff_var(Node* curr_node, int diff_var_idx);

Node* diff_op(Node* curr_node, int diff_var_idx);
Node* diff_sum(Node* curr_node, int diff_var_idx);
Node* diff_mul(Node* curr_node, int diff_var_idx);
Node* diff_sub(Node* curr_node, int diff_var_idx);
Node* diff_div(Node* curr_node, int diff_var_idx);
Node* diff_pow(Node* curr_node, int diff_var_idx);

Node* (*const diff_op_list[])(Node* current_node, int diff_var_idx) = {
    diff_sum,
    diff_mul,
    diff_sub,
    diff_div,
    diff_pow
};

Node* diff_func(Node* curr_node, int diff_var_idx);

Node* diff_sin(Node* curr_node, int diff_var_idx);
Node* diff_cos(Node* curr_node, int diff_var_idx);
Node* diff_tan(Node* curr_node, int diff_var_idx);
Node* diff_cot(Node* curr_node, int diff_var_idx);

Node* diff_asin(Node* curr_node, int diff_var_idx);
Node* diff_acos(Node* curr_node, int diff_var_idx);
Node* diff_atan(Node* curr_node, int diff_var_idx);
Node* diff_acot(Node* curr_node, int diff_var_idx);

Node* diff_sh(Node* curr_node, int diff_var_idx);
Node* diff_ch(Node* curr_node, int diff_var_idx);
Node* diff_th(Node* curr_node, int diff_var_idx);
Node* diff_cth(Node* curr_node, int diff_var_idx);

Node* diff_ash(Node* curr_node, int diff_var_idx);
Node* diff_ach(Node* curr_node, int diff_var_idx);
Node* diff_ath(Node* curr_node, int diff_var_idx);
Node* diff_acth(Node* curr_node, int diff_var_idx);

Node* diff_ln(Node* curr_node, int diff_var_idx);
Node* diff_exp(Node* curr_node, int diff_var_idx);
Node* diff_sqrt(Node* curr_node, int diff_var_idx);
Node* diff_log(Node* curr_node, int diff_var_idx);

Node* (*const diff_func_list[])(Node* curr_node, int diff_var_idx) = {
    diff_sin,
    diff_cos,
    diff_tan,
    diff_cot,
    diff_asin,
    diff_acos,
    diff_atan,
    diff_acot,
    diff_sh,
    diff_ch,
    diff_th,
    diff_cth,
    diff_ash,
    diff_ach,
    diff_ath,
    diff_acth,
    diff_ln,
    diff_log,
    diff_exp,
    diff_sqrt
};

bool fold_constants(Node** node_ptr);
