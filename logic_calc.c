/*
 * Logic Gate Calculator (text only)
 *
 * Gates : and, or, not, nor, nand
 * Inputs: 0, 1, or variables A-Z
 *
 * Commands:
 *   set A 1            -> give variable A the value 1
 *   set C and A B      -> compute A AND B and store it in C
 *   and A B            -> print A AND B
 *   nor A B C          -> and/or/nor/nand accept 2 or more inputs
 *   not A              -> not takes exactly 1 input
 *   vars               -> show all variables
 *   help, quit
 *
 * Build: gcc logic_calc.c -o logic_calc
 * Run  : ./logic_calc
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 16

int values[26];   /* value of A..Z */
int is_set[26];   /* 1 if the variable has been given a value */

/* Turn "A", "b", "0" or "1" into 0/1. Returns 1 on success, 0 on error. */
int get_value(const char *text, int *out)
{
    if (strlen(text) != 1) {
        printf("Error: '%s' is not 0, 1 or a variable (A-Z)\n", text);
        return 0;
    }

    if (text[0] == '0' || text[0] == '1') {
        *out = text[0] - '0';
        return 1;
    }

    if (isalpha((unsigned char)text[0])) {
        int index = toupper((unsigned char)text[0]) - 'A';
        if (!is_set[index]) {
            printf("Error: %c has no value yet. Try: set %c 1\n",
                   text[0], text[0]);
            return 0;
        }
        *out = values[index];
        return 1;
    }

    printf("Error: '%s' is not 0, 1 or a variable (A-Z)\n", text);
    return 0;
}

/*
 * Run a gate on inputs[0..count-1].
 * Returns: 1 = ok (answer in *result)
 *          0 = error (message already printed)
 *         -1 = 'name' is not a gate
 */
int run_gate(const char *name, char *inputs[], int count, int *result)
{
    int is_not = (strcmp(name, "not") == 0);
    int is_and = (strcmp(name, "and") == 0);
    int is_or  = (strcmp(name, "or")  == 0);
    int is_nor = (strcmp(name, "nor") == 0);
    int is_nand = (strcmp(name, "nand") == 0);

    if (!(is_not || is_and || is_or || is_nor || is_nand))
        return -1;

    if (is_not && count != 1) {
        printf("Error: not needs exactly 1 input\n");
        return 0;
    }
    if (!is_not && count < 2) {
        printf("Error: %s needs at least 2 inputs\n", name);
        return 0;
    }

    int bits[MAX_TOKENS];
    for (int i = 0; i < count; i++) {
        if (!get_value(inputs[i], &bits[i]))
            return 0;
    }

    /* AND = all inputs are 1, OR = at least one input is 1 */
    int all_ones = 1;
    int any_one = 0;
    for (int i = 0; i < count; i++) {
        if (bits[i] == 0) all_ones = 0;
        if (bits[i] == 1) any_one = 1;
    }

    if (is_not)  *result = !bits[0];
    if (is_and)  *result = all_ones;
    if (is_or)   *result = any_one;
    if (is_nand) *result = !all_ones;
    if (is_nor)  *result = !any_one;

    return 1;
}

void show_vars(void)
{
    int found = 0;
    for (int i = 0; i < 26; i++) {
        if (is_set[i]) {
            printf("%c = %d\n", 'A' + i, values[i]);
            found = 1;
        }
    }
    if (!found)
        printf("No variables set yet.\n");
}

void show_help(void)
{
    printf("Commands:\n");
    printf("  set A 1          set variable A to 1\n");
    printf("  set C and A B    store (A and B) in C\n");
    printf("  and A B          also: or, nor, nand (2 or more inputs)\n");
    printf("  not A            1 input only\n");
    printf("  vars             show all variables\n");
    printf("  help             show this help\n");
    printf("  quit             exit\n");
    printf("Inputs can be 0, 1, or variables A-Z.\n");
}

void handle_set(char *tokens[], int count)
{
    int result;

    if (count < 3 || strlen(tokens[1]) != 1 || !isalpha((unsigned char)tokens[1][0])) {
        printf("Usage: set <A-Z> <0|1|variable>   or   set <A-Z> <gate> <inputs...>\n");
        return;
    }

    int index = toupper((unsigned char)tokens[1][0]) - 'A';

    /* Is the third word a gate name? e.g. "set C and A B" */
    int status = run_gate(tokens[2], &tokens[3], count - 3, &result);

    if (status == -1) {
        /* Not a gate, so it must be a plain value: "set A 1" */
        if (count != 3) {
            printf("Usage: set <A-Z> <0|1|variable>\n");
            return;
        }
        if (!get_value(tokens[2], &result))
            return;
    } else if (status == 0) {
        return;
    }

    values[index] = result;
    is_set[index] = 1;
    printf("%c = %d\n", 'A' + index, result);
}

int main(void)
{
    char line[256];

    printf("Logic Gate Calculator - type 'help' for commands\n");

    while (1) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        /* Split the line into words */
        char *tokens[MAX_TOKENS];
        int count = 0;
        char *word = strtok(line, " \t\n");
        while (word != NULL && count < MAX_TOKENS) {
            tokens[count++] = word;
            word = strtok(NULL, " \t\n");
        }

        if (count == 0)
            continue;

        /* Make the command lowercase so "AND" and "and" both work */
        for (char *p = tokens[0]; *p; p++)
            *p = tolower((unsigned char)*p);
        if (strcmp(tokens[0], "set") == 0 && count > 2) {
            for (char *p = tokens[2]; *p; p++)
                *p = tolower((unsigned char)*p);
        }

        if (strcmp(tokens[0], "quit") == 0 || strcmp(tokens[0], "exit") == 0) {
            break;
        } else if (strcmp(tokens[0], "help") == 0) {
            show_help();
        } else if (strcmp(tokens[0], "vars") == 0) {
            show_vars();
        } else if (strcmp(tokens[0], "set") == 0) {
            handle_set(tokens, count);
        } else {
            int result;
            int status = run_gate(tokens[0], &tokens[1], count - 1, &result);
            if (status == 1)
                printf("%d\n", result);
            else if (status == -1)
                printf("Unknown command '%s'. Type 'help'.\n", tokens[0]);
        }
    }

    printf("Bye!\n");
    return 0;
}
