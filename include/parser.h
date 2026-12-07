#include "tree.h"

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
    FUNC_LOG
} FuncType;

Node* get_g(const char* str);
Node* get_e();
Node* get_t();
Node* get_d();
Node* get_p();
Node* get_parens();
Node* get_trig(bool* is_read);
Node* get_n();
