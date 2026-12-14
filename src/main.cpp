#include "diff.h"
#include "dump.h"
#include "fold_constants.h"
#include "parser.h"
#include <stdio.h>
#include <string.h>

const size_t BUFF_SIZE = 1024;

typedef enum {
    USER_TERMINAL,
    USER_FILE,

} UserOp;

int main(int argc, char* argv[]) {
    FILE* file = fopen((argc == 2 ? argv[1] : "input.txt"), "r");
    if (file == NULL) {
        // обработка ошибки
        perror("failed opening");
        return EXIT_FAILURE;
    }

    char input_buff[BUFF_SIZE] = { };
    if (fgets(input_buff, BUFF_SIZE, file) != NULL) {
        input_buff[strcspn(input_buff, "\n")] = '\0';
    }

    // fprintf(stderr, "%s", input_buff);

    VarTable* table = var_table_init(10);
    Node* root = get_g(input_buff, table);

    // print_tree_stdout(root, 1);
    show_tree(root, table);
    Node* first_diff = diff(root, 0);
    show_tree(first_diff, table);
    while (fold_constants(&first_diff))
        ;
    show_tree(first_diff, table);

    fclose(file);
    node_dtor(root);
    node_dtor(first_diff);
    var_table_dtor(table);
}
