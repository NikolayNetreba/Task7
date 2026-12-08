#include <stdio.h>

int main() {
    char* buf = NULL;
    int len = 0;
    scanf("%m[a-zA-Z_][a-zA-Z0-9_]*%n", &buf, &len);
    printf("%s, %d", buf, len);
}
