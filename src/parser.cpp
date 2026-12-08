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

static Node* parse_n(Parser* ctx);
static Node* parse_trig(Parser* ctx);
static Node* parse_parens(Parser* ctx);
static Node* parse_var(Parser* ctx);
static Node* parse_p(Parser* ctx);
static Node* parse_d(Parser* ctx);
static Node* parse_t(Parser* ctx);
static Node* parse_e(Parser* ctx);

static Node* parse_n(Parser* ctx) {
    double val = 0.0;
    int old_pos = ctx->pos;

    while (isdigit((unsigned char)ctx->s[ctx->pos])) {
        val = val * 10.0 + (double)(ctx->s[ctx->pos] - '0');
        ctx->pos++;
    }

    if (ctx->s[ctx->pos] == ',') {
        ctx->pos++;
        double ten_deg = 10.0;
        while (isdigit((unsigned char)ctx->s[ctx->pos])) {
            val += (double)(ctx->s[ctx->pos] - '0') / ten_deg;
            ten_deg *= 10.0;
            ctx->pos++;
        }
    }

    assert(old_pos != ctx->pos);
    return make_num(val);
}

static Node* parse_trig(Parser* ctx) {
    int func = 0;
    int old_pos = ctx->pos;

    if (strncmp(&ctx->s[ctx->pos], "sin", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_SIN;
    } else if (strncmp(&ctx->s[ctx->pos], "cos", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_COS;
    } else if (strncmp(&ctx->s[ctx->pos], "tan", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_TAN;
    } else if (strncmp(&ctx->s[ctx->pos], "cot", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_COT;
    } else if (strncmp(&ctx->s[ctx->pos], "asin", 4) == 0) {
        ctx->pos += 4;
        func = FUNC_ASIN;
    } else if (strncmp(&ctx->s[ctx->pos], "acos", 4) == 0) {
        ctx->pos += 4;
        func = FUNC_ACOS;
    } else if (strncmp(&ctx->s[ctx->pos], "atan", 4) == 0) {
        ctx->pos += 4;
        func = FUNC_ATAN;
    } else if (strncmp(&ctx->s[ctx->pos], "acot", 4) == 0) {
        ctx->pos += 4;
        func = FUNC_ACOT;
    } else if (strncmp(&ctx->s[ctx->pos], "sh", 2) == 0) {
        ctx->pos += 2;
        func = FUNC_SH;
    } else if (strncmp(&ctx->s[ctx->pos], "ch", 2) == 0) {
        ctx->pos += 2;
        func = FUNC_CH;
    } else if (strncmp(&ctx->s[ctx->pos], "th", 2) == 0) {
        ctx->pos += 2;
        func = FUNC_TH;
    } else if (strncmp(&ctx->s[ctx->pos], "cth", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_CTH;
    } else if (strncmp(&ctx->s[ctx->pos], "ash", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_ASH;
    } else if (strncmp(&ctx->s[ctx->pos], "ach", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_ACH;
    } else if (strncmp(&ctx->s[ctx->pos], "ath", 3) == 0) {
        ctx->pos += 3;
        func = FUNC_ATH;
    } else if (strncmp(&ctx->s[ctx->pos], "acth", 4) == 0) {
        ctx->pos += 4;
        func = FUNC_ACTH;
    } else if (strncmp(&ctx->s[ctx->pos], "ln", 2) == 0) {
        ctx->pos += 2;
        func = FUNC_LN;
    } else if (strncmp(&ctx->s[ctx->pos], "log", 3) == 0) {
        ctx->pos += 3;
        Node* base = parse_parens(ctx);
        Node* arg = parse_p(ctx);
        return make_func(FUNC_LOG, base, arg);
    }

    if (old_pos == ctx->pos) {
        return NULL;
    }

    Node* arg = parse_p(ctx);
    return make_func(func, arg, NULL);
}

static Node* parse_parens(Parser* ctx) {
    assert(ctx->s[ctx->pos++] == '(');
    Node* val = parse_e(ctx);
    assert(ctx->s[ctx->pos++] == ')');
    return val;
}

static Node* parse_var(Parser* ctx) {
    char input_buff[128] = { 0 };
    size_t size = 0;

    while (isalpha((unsigned char)ctx->s[ctx->pos]) || isdigit((unsigned char)ctx->s[ctx->pos]) || ctx->s[ctx->pos] == '_') {
        if (size >= sizeof(input_buff) - 1) {
            assert(0 && "the input buffer was overflowed");
        }
        input_buff[size++] = ctx->s[ctx->pos++];
    }
    input_buff[size] = '\0';

    size_t var_idx = vartable_get_or_add(ctx->table, input_buff, size);
    fprintf(stderr, "\n%s, %d\n", input_buff, var_idx);
    return make_var(var_idx);
}

static Node* parse_p(Parser* ctx) {
    Node* val = NULL;

    bool neg_flag = false;
    if (ctx->s[ctx->pos] == '-') {
        neg_flag = true;
        ctx->pos++;
    }

    if (ctx->s[ctx->pos] == '(') {
        val = parse_parens(ctx);
    } else if (isalpha((unsigned char)ctx->s[ctx->pos])) {
        val = parse_trig(ctx);
        if (val == NULL) {
            fprintf(stderr, "start parse var\n");
            val = parse_var(ctx);
        }
    } else {
        val = parse_n(ctx);
    }

    if (neg_flag) {
        Node* neg = make_num(-1.0);
        val = make_op('*', neg, val);
    }

    return val;
}

static Node* parse_d(Parser* ctx) {
    Node* val = parse_p(ctx);
    while (ctx->s[ctx->pos] == '^') {
        ctx->pos++;
        Node* val2 = parse_p(ctx);
        val = make_op('^', val, val2);
    }
    return val;
}

static Node* parse_t(Parser* ctx) {
    Node* val = parse_d(ctx);
    while (ctx->s[ctx->pos] == '*' || ctx->s[ctx->pos] == '/') {
        char op = ctx->s[ctx->pos++];
        Node* val2 = parse_d(ctx);
        if (op == '*') {
            val = make_op('*', val, val2);
        } else {
            val = make_op('/', val, val2);
        }
    }
    return val;
}

static Node* parse_e(Parser* ctx) {
    Node* val = parse_t(ctx);
    while (ctx->s[ctx->pos] == '+' || ctx->s[ctx->pos] == '-') {
        char op = ctx->s[ctx->pos++];
        Node* val2 = parse_t(ctx);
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
