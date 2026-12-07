#include "parser.h"

#include <assert.h>
#include <math.h>
#include <string.h>

const char* s = NULL; // обрабатываемая строка
int pos = 0; // текущая позиция

Node* get_n() {
    double val = 0;
    int old_p = pos;

    while ('0' <= s[pos] && s[pos] <= '9') {
        val = val * 10 + s[pos] - '0';
        pos++;
    }

    if (s[pos] == ',') {
        pos++;
        int ten_deg = 10;
        while ('0' <= s[pos] && s[pos] <= '9') {
            val = val + (double)(s[pos] - '0') / ten_deg;
            ten_deg *= 10;
            pos++;
        }
    }

    assert(old_p != pos);

    return make_num(val);
}

Node* get_trig() {
    int func = 0;
    Node* arg = NULL;
    int old_p = pos;

    if (strncmp(&s[pos], "sin", 3) == 0) {
        pos += 3;
        func = FUNC_SIN;
    } else if (strncmp(&s[pos], "cos", 3) == 0) {
        pos += 3;
        func = FUNC_COS;
    } else if (strncmp(&s[pos], "tan", 3) == 0) {
        pos += 3;
        func = FUNC_TAN;
    } else if (strncmp(&s[pos], "cot", 3) == 0) {
        pos += 3;
        func = FUNC_COT;
    } else if (strncmp(&s[pos], "asin", 4) == 0) {
        pos += 4;
        func = FUNC_ASIN;
    } else if (strncmp(&s[pos], "acos", 4) == 0) {
        pos += 4;
        func = FUNC_ACOS;
    } else if (strncmp(&s[pos], "atan", 4) == 0) {
        pos += 4;
        func = FUNC_ATAN;
    } else if (strncmp(&s[pos], "acot", 4) == 0) {
        pos += 4;
        func = FUNC_ACOT;
    } else if (strncmp(&s[pos], "sh", 2) == 0) {
        pos += 2;
        func = FUNC_SH;
    } else if (strncmp(&s[pos], "ch", 2) == 0) {
        pos += 2;
        func = FUNC_CH;
    } else if (strncmp(&s[pos], "th", 2) == 0) {
        pos += 2;
        func = FUNC_TH;
    } else if (strncmp(&s[pos], "cth", 3) == 0) {
        pos += 3;
        func = FUNC_CTH;
    } else if (strncmp(&s[pos], "ash", 3) == 0) {
        pos += 3;
        func = FUNC_ASH;
    } else if (strncmp(&s[pos], "ach", 3) == 0) {
        pos += 3;
        func = FUNC_ACH;
    } else if (strncmp(&s[pos], "ath", 3) == 0) {
        pos += 3;
        func = FUNC_ATH;
    } else if (strncmp(&s[pos], "acth", 4) == 0) {
        pos += 4;
        func = FUNC_ACTH;
    } else if (strncmp(&s[pos], "ln", 2) == 0) {
        pos += 2;
        func = FUNC_LN;
    } else if (strncmp(&s[pos], "log", 3) == 0) {
        pos += 3;
        Node* base = get_parens();
        Node* arg = get_p();
        func = FUNC_LOG;

        return make_func(func, base, arg);
    }

    if (old_p == pos) {
        return NULL;
    } else {
        arg = get_p();
        return make_func(func, arg, NULL);
    }
}

Node* get_parens() {
    assert(s[pos] == '(');
    pos++;
    Node* val = get_e();
    assert(s[pos] == ')');
    pos++;

    return val;
}

Node* get_var() {
}

Node* get_p() {
    Node* val = 0;

    bool neg_flag = false;
    if (s[pos] == '-') {
        neg_flag = true;
        pos++;
    }

    if (s[pos] == '(') {
        val = get_parens();
    } else if ('a' <= s[pos] && s[pos] <= 'z') {
        val = get_trig();

        if (val == NULL)
            val = get_var();
    } else {
        val = get_n();
    }

    if (neg_flag) {
        Node* neg = make_num(-1);
        val = make_op('*', neg, val);
    }

    return val;
}

Node* get_d() {
    Node* val = get_p();
    while (s[pos] == '^') {
        pos++;
        Node* val2 = get_p();
        val = make_op('^', val, val2);
    }
    return val;
}

Node* get_t() {
    Node* val = get_d();
    while (s[pos] == '*' || s[pos] == '/') {
        char op = s[pos];
        pos++;
        Node* val2 = get_d();
        if (op == '*')
            val = make_op('*', val, val2);
        else
            val = make_op('/', val, val2);
    }

    return val;
}

Node* get_e() {
    Node* val = get_t();
    while (s[pos] == '+' || s[pos] == '-') {
        char op = s[pos];
        pos++;
        Node* val2 = get_t();
        if (op == '+')
            make_op('+', val, val2);
        else
            make_op('-', val, val2);
    }

    return val;
}

Node* get_g(const char* str) {
    s = str;
    pos = 0;
    Node* val = get_e();
    assert(s[pos] == '$');

    return val;
}
