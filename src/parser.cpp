#include "parser.h"

#include <assert.h>
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    const char* s;
    int pos;
    VarTable* table;
} Parser;

static Node* parse_n(Parser* p);
static Node* parse_trig(Parser* p);
static Node* parse_parens(Parser* p);
static Node* parse_var(Parser* p);
static Node* parse_p(Parser* p);
static Node* parse_d(Parser* p);
static Node* parse_t(Parser* p);
static Node* parse_e(Parser* p);

static Node* parse_n(Parser* p) {
    double val = 0.0;
    int old_pos = p->pos;

    while (isdigit((unsigned char)p->s[p->pos])) {
        val = val * 10.0 + (double)(p->s[p->pos] - '0');
        p->pos++;
    }

    if (p->s[p->pos] == ',') {
        p->pos++;
        double ten_deg = 10.0;
        while (isdigit((unsigned char)p->s[p->pos])) {
            val += (double)(p->s[p->pos] - '0') / ten_deg;
            ten_deg *= 10.0;
            p->pos++;
        }
    }

    assert(old_pos != p->pos);
    return make_num(val);
}

static Node* parse_trig(Parser* p) {
    int func = 0;
    int old_pos = p->pos;

    if (strncmp(&p->s[p->pos], "sin", 3) == 0) {
        p->pos += 3;
        func = FUNC_SIN;
    } else if (strncmp(&p->s[p->pos], "cos", 3) == 0) {
        p->pos += 3;
        func = FUNC_COS;
    } else if (strncmp(&p->s[p->pos], "tan", 3) == 0) {
        p->pos += 3;
        func = FUNC_TAN;
    } else if (strncmp(&p->s[p->pos], "cot", 3) == 0) {
        p->pos += 3;
        func = FUNC_COT;
    } else if (strncmp(&p->s[p->pos], "asin", 4) == 0) {
        p->pos += 4;
        func = FUNC_ASIN;
    } else if (strncmp(&p->s[p->pos], "acos", 4) == 0) {
        p->pos += 4;
        func = FUNC_ACOS;
    } else if (strncmp(&p->s[p->pos], "atan", 4) == 0) {
        p->pos += 4;
        func = FUNC_ATAN;
    } else if (strncmp(&p->s[p->pos], "acot", 4) == 0) {
        p->pos += 4;
        func = FUNC_ACOT;
    } else if (strncmp(&p->s[p->pos], "sh", 2) == 0) {
        p->pos += 2;
        func = FUNC_SH;
    } else if (strncmp(&p->s[p->pos], "ch", 2) == 0) {
        p->pos += 2;
        func = FUNC_CH;
    } else if (strncmp(&p->s[p->pos], "th", 2) == 0) {
        p->pos += 2;
        func = FUNC_TH;
    } else if (strncmp(&p->s[p->pos], "cth", 3) == 0) {
        p->pos += 3;
        func = FUNC_CTH;
    } else if (strncmp(&p->s[p->pos], "ash", 3) == 0) {
        p->pos += 3;
        func = FUNC_ASH;
    } else if (strncmp(&p->s[p->pos], "ach", 3) == 0) {
        p->pos += 3;
        func = FUNC_ACH;
    } else if (strncmp(&p->s[p->pos], "ath", 3) == 0) {
        p->pos += 3;
        func = FUNC_ATH;
    } else if (strncmp(&p->s[p->pos], "acth", 4) == 0) {
        p->pos += 4;
        func = FUNC_ACTH;
    } else if (strncmp(&p->s[p->pos], "ln", 2) == 0) {
        p->pos += 2;
        func = FUNC_LN;
    } else if (strncmp(&p->s[p->pos], "log", 3) == 0) {
        p->pos += 3;
        Node* base = parse_parens(p);
        Node* arg = parse_p(p);
        return make_func(FUNC_LOG, base, arg);
    }

    if (old_pos == p->pos) {
        return NULL;
    }

    Node* arg = parse_p(p);
    return make_func(func, arg, NULL);
}

static Node* parse_parens(Parser* p) {
    assert(p->s[p->pos] == '(');
    p->pos++;
    Node* val = parse_e(p);
    assert(p->s[p->pos] == ')');
    p->pos++;
    return val;
}

static Node* parse_var(Parser* p) {
    char input_buff[128] = { 0 };
    size_t size = 0;

    while (isalpha((unsigned char)p->s[p->pos]) || isdigit((unsigned char)p->s[p->pos]) || p->s[p->pos] == '_') {
        if (size >= sizeof(input_buff) - 1) {
            assert(0 && "the input buffer was overflowed");
        }
        input_buff[size++] = p->s[p->pos++];
    }
    input_buff[size] = '\0';

    size_t var_idx = vartable_get_or_add(p->table, input_buff, size);
    return make_var(var_idx);
}

static Node* parse_p(Parser* p) {
    Node* val = NULL;

    bool neg_flag = false;
    if (p->s[p->pos] == '-') {
        neg_flag = true;
        p->pos++;
    }

    if (p->s[p->pos] == '(') {
        val = parse_parens(p);
    } else if (isalpha((unsigned char)p->s[p->pos])) {
        val = parse_trig(p);
        if (val == NULL) {
            val = parse_var(p);
        }
    } else {
        val = parse_n(p);
    }

    if (neg_flag) {
        Node* neg = make_num(-1.0);
        val = make_op('*', neg, val);
    }

    return val;
}

static Node* parse_d(Parser* p) {
    Node* val = parse_p(p);
    while (p->s[p->pos] == '^') {
        p->pos++;
        Node* val2 = parse_p(p);
        val = make_op('^', val, val2);
    }
    return val;
}

static Node* parse_t(Parser* p) {
    Node* val = parse_d(p);
    while (p->s[p->pos] == '*' || p->s[p->pos] == '/') {
        char op = p->s[p->pos++];
        Node* val2 = parse_d(p);
        if (op == '*') {
            val = make_op('*', val, val2);
        } else {
            val = make_op('/', val, val2);
        }
    }
    return val;
}

static Node* parse_e(Parser* p) {
    Node* val = parse_t(p);
    while (p->s[p->pos] == '+' || p->s[p->pos] == '-') {
        char op = p->s[p->pos++];
        Node* val2 = parse_t(p);
        if (op == '+') {
            val = make_op('+', val, val2);
        } else {
            val = make_op('-', val, val2);
        }
    }
    return val;
}

Node* get_g(const char* str, VarTable* var_table) {
    Parser ctx = {
        .s = str,
        .pos = 0,
        .table = var_table
    };

    Node* val = parse_e(&ctx);
    assert(ctx.s[ctx.pos] == '$');

    return val;
}
