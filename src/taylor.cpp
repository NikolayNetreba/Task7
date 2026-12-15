#include "taylor.h"

Node* eval_factorial(int n) {
    double result = 1;
    for (unsigned int i = 2; i <= n; ++i) {
        result *= i;
    }

    return make_num(result);
}

Node* make_taylor_factor(VarTable* table, int point, int deg, int diff_var_idx) {
    Node* factor = make_op(OP_SUB,
        make_var(diff_var_idx),
        make_num(point));
    factor = make_op(OP_POW, factor, make_num(deg));

    return make_op(OP_DIV, factor, eval_factorial(deg));
}

double
eval_tree(Node* node, int point) {
    if (node == nullptr)
        return 0;

    switch (node->type) {
    case NODE_NUM:
        return node->val;
    case NODE_VAR:
        return point;
    case NODE_OP: {
        double arg1 = eval_tree(node->left, point);
        double arg2 = eval_tree(node->right, point);
        double res = 0;
        if (eval_op(node->code, arg1, arg2, &res)) {
            return res;
        } else {
            perror("in eval_op something went wrong");
            return 0;
        }
    }
    case NODE_FUNC: {
        double arg1 = eval_tree(node->left, point);
        double arg2 = 0;
        double res = 0;
        bool is_valid = false;
        if (node->code == FUNC_LOG) {
            arg2 = eval_tree(node->right, point);
            is_valid = eval_func_const(node->code, arg1, true, arg2, &res);
        } else {
            is_valid = eval_func_const(node->code, arg1, false, arg2, &res);
        }

        if (!is_valid) {
            perror("in eval_func_const something went wrong");
        }

        return res;
    }
    }
}

void taylor(Node** diff_list, int diff_count, int diff_var_idx, VarTable* table, int point) {
    TEX_MATH_BEGIN();
    TEX("f(%s) = ", table->names[diff_var_idx]);

    Node* equation = nullptr;
    Node* new_addend;
    for (int i = 0; i <= diff_count; i++) {
        new_addend = MUL(NUM(eval_tree(diff_list[i], point)), make_taylor_factor(table, point, i, diff_var_idx));
        if (i == 0)
            equation = new_addend;
        else
            equation = make_op(OP_ADD, equation, new_addend);
    }

    tex_print_node(equation, nullptr, table);
    TEX_MATH_END();

    TEX("После упрощения получаем:\n");
    while (fold_constants(&equation)) { }
    TEX_MATH_BEGIN();
    TEX("f(%s) = ", table->names[diff_var_idx]);
    tex_print_node(equation, nullptr, table);

    TEX_MATH_END();

    node_dtor(equation);
}
