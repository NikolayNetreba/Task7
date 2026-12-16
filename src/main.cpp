#include "diff.h"
#include "dump.h"
#include "fold_constants.h"
#include "parser.h"
#include "taylor.h"
#include "tex.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

const size_t BUFF_SIZE = 1024;

typedef struct {
    int diff_count;
    int diff_var_idx;
    int taylor_point;
} UserChoose;

UserChoose set_user_choose(VarTable* table);
void close_all(FILE* file, Node** diff_list, size_t list_size,
    VarTable* table);

int main(int argc, char* argv[]) {
    srand(time(NULL));
    FILE* file = fopen((argc == 2 ? argv[1] : "input.txt"), "r");
    if (file == NULL) {
        perror("failed opening");
        return EXIT_FAILURE;
    }

    char input_buff[BUFF_SIZE] = { };
    fgets(input_buff, BUFF_SIZE, file);

    VarTable* table = var_table_init(10);
    Node* root = get_g(input_buff, table);

    UserChoose choose = set_user_choose(table);
    const int diff_list_size = choose.diff_count + 1;
    Node** diff_list = (Node**)calloc(diff_list_size, sizeof(*diff_list));
    if (diff_list == NULL) {
        perror("failed allocation");
        return EXIT_FAILURE;
    }
    diff_list[0] = root;

    show_tree(root, table);
    tex_begin(table);
    TEX("1. Исходная функция:\n");
    TEX_TREE(root, table);

    TEX("2. Взятие производных:\n");
    for (int i = 1; i <= choose.diff_count; i++) {
        TEX("Взятие %d-ой производной:\n", i);

        Node* taken_diff = diff(root, choose.diff_var_idx);

        TEX("После дифференцирования получаем:\n");
        TEX_TREE(taken_diff, table);
        show_tree(taken_diff, table);
        while (fold_constants(&taken_diff)) { }

        TEX("После упрощения получаем:\n");
        TEX_TREE(taken_diff, table);
        show_tree(taken_diff, table);

        diff_list[i] = taken_diff;
        root = taken_diff;
    }

    TEX("3. Разложение по Тейлору\n");
    taylor(diff_list, choose.diff_count, choose.diff_var_idx, table, choose.taylor_point);

    close_all(file, diff_list, choose.diff_count, table);

    return 0;
}

void close_all(FILE* file, Node** diff_list, size_t list_size,
    VarTable* table) {
    tex_end();

    fclose(file);

    for (size_t i = 0; i <= list_size; i++)
        node_dtor(diff_list[i]);

    free(diff_list);

    var_table_dtor(table);
}

// Пользовательский ввод
static void clear_buffer() {
    int ch = 0;

    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

static int read_int(const char* message, int min, int max) {
    int value = 0;

    while (true) {
        printf("%s", message);

        int read_cnt = scanf("%d", &value);

        clear_buffer();

        if (read_cnt == 1 && value >= min && value <= max)
            return value;

        printf("Некорректный ввод. Попробуйте ещё раз.\n");
    }
}

UserChoose set_user_choose(VarTable* table) {
    assert(table);

    UserChoose res = { };

    if (table->size == 0) {
        printf("В выражении нет переменных.\n");
        return res;
    }

    if (table->size > 1) {
        printf("\nВыберите переменную по которой будете брать производную и раскладывать:\n");

        for (int i = 0; i < table->size; i++)
            printf("%d. %s\n", i + 1, table->names[i]);

        res.diff_var_idx = read_int("> ", 1, (int)table->size) - 1;
    } else {
        res.diff_var_idx = 0;
    }

    res.diff_count = read_int("\nВведите порядок разложения по Тейлору: ", 0, INT_MAX);

    res.taylor_point = read_int("Введите точку разложения: ", 0, 10);

    return res;
}
