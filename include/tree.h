#pragma once

#include <stddef.h>

typedef enum {
    FUNC_SIN,
    FUNC_COS,
    FUNC_TAN,
    FUNC_COT,
    FUNC_ASIN,
    FUNC_ACOS,
    FUNC_ATAN,
    FUNC_ACOT,
    FUNC_SH,
    FUNC_CH,
    FUNC_TH,
    FUNC_CTH,
    FUNC_ASH,
    FUNC_ACH,
    FUNC_ATH,
    FUNC_ACTH,
    FUNC_LN,
    FUNC_LOG,
    FUNC_EXP,
    FUNC_SQRT
} FuncType;

typedef struct {
    FuncType type;
    const char* name;
} function_t;

static const function_t FUNCTIONS[] = {
    { FUNC_SIN, "sin" },
    { FUNC_COS, "cos" },
    { FUNC_TAN, "tan" },
    { FUNC_COT, "cot" },
    { FUNC_ASIN, "asin" },
    { FUNC_ACOS, "acos" },
    { FUNC_ATAN, "atan" },
    { FUNC_ACOT, "acot" },
    { FUNC_SH, "sh" },
    { FUNC_CH, "ch" },
    { FUNC_TH, "th" },
    { FUNC_CTH, "cth" },
    { FUNC_ASH, "ash" },
    { FUNC_ACH, "ach" },
    { FUNC_ATH, "ath" },
    { FUNC_ACTH, "acth" },
    { FUNC_LN, "ln" },
    { FUNC_LOG, "log" },
    { FUNC_EXP, "exp" },
    { FUNC_SQRT, "sqrt" }
};

typedef enum {
    OP_ADD,
    OP_MUL,
    OP_SUB,
    OP_DIV,
    OP_POW
} OpType;

typedef struct
{
    OpType type;
    const char* name;
} operation_t;

static const operation_t OPERATIONS[] = {
    { OP_ADD, "+" },
    { OP_MUL, "*" },
    { OP_SUB, "-" },
    { OP_DIV, "/" },
    { OP_POW, "^" }
};

typedef enum {
    NODE_NUM,
    NODE_VAR,
    NODE_OP,
    NODE_FUNC
} NodeType;

typedef struct Node {
    NodeType type;
    double val;
    int code;
    int var_idx;

    struct Node* left;
    struct Node* right;
} Node;

typedef struct {
    const char** names;
    size_t size;
    size_t capacity;
} VarTable;

Node* make_num(double val);
Node* make_var(size_t var_idx);
Node* make_op(int op, Node* left, Node* right);
Node* make_func(int func, Node* left, Node* right);

size_t vartable_get_or_add(VarTable* table, const char* name, size_t size);
VarTable* var_table_init(size_t size);
void var_table_dtor(VarTable* table);

Node* copy_node(Node* node);
#define node_dtor(node)                   \
    do {                                  \
        node_dtorDEF(node, __FUNCTION__); \
        (node) = NULL;                    \
    } while (0)

void node_dtorDEF(Node* node, const char* a);
