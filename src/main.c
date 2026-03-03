#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <string.h>
static char buffer[2048];

char* readline(char* prompt) {
    fputs(prompt, stdout);
    fgets(buffer, 2048, stdin);
    char* cpy = malloc(strlen(buffer)+1);
    strcpy(cpy, buffer);
    cpy[strlen(cpy)-1] = '\0';
    return cpy;
}

void add_history(char* unused) {}

#else
#include <editline/readline.h>
#endif

#define PROJECT_NAME "wisp"

int main(int argc, char **argv) {
    if (argc != 1) {
        printf("%s takes no arguments.\n", argv[0]);
        return 1;
    }
    printf("This is project %s.\n", PROJECT_NAME);

    puts("Press Ctrl+c to Exit\n");

    while (1) {
        char* input = readline("lispy> ");
        /* Add input to history */
        add_history(input);
        /* Echo input back to user */
        printf("No you're a %s\n", input);
        /* Free retrieved input */
        free(input);
    }

    return 0;
}
