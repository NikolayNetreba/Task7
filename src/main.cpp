#include "parser.h"
#include <stdio.h>
#include <string.h>

const size_t BUFF_SIZE = 1024;

int main() {
    char input_buff[BUFF_SIZE] = { };

    if (fgets(input_buff, BUFF_SIZE, stdin) != NULL) {
        input_buff[strcspn(input_buff, "\n")] = '\0';
    }

    VarTable table = { .size = 0, .capacity = 10 };
    Node* root = get_g(input_buff, &table);
}
