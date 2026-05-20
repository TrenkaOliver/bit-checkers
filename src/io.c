#include <ctype.h>
#include "../include/header.h"

int read_line(char *s, int max_len) {
    int i;
    for (i = 0; i < max_len && (*s = getchar()) != EOF && *s != '\n'; i++, s++);
    *s = '\0';
    return i;
}

void lower_trim(char *s) {
    char *i = s;
    while (*i != '\0') {
        if (isspace(*i))
            i++;
        else
            *s++ = tolower(*i++);
    }
    *s = '\0';
}

int process_input(char *input, int *from_idx, int *to_idx) {
    char from_file, to_file;
    int from_rank, to_rank;

    lower_trim(input);

    if (sscanf(input, "%c%d%c%d", &from_file, &from_rank, &to_file, &to_rank) != 4) return 1;
    if (from_rank > 8 || from_rank < 1 || to_rank > 8 || to_rank < 1) return 2;
    if (from_file > 'h' || from_file < 'a' || to_file > 'h' || to_file < 'a') return 3;

    *from_idx = --from_rank * 8 + from_file - 'a';
    *to_idx = --to_rank * 8 + to_file - 'a';

    return 0;
}

void print_board() {
    uint64_t mask;
    for (int i = 7; i >= 0; i--) {
        printf("%d   ", i + 1);
        for (int j = 0; j < 8; j++) {
            mask = (uint64_t)1 << i * 8 + j;
            if (mask & white_men) 
                printf("w ");
            else if (mask & black_men)
                printf("b ");
            else if (mask & white_king)
                printf("W ");
            else if (mask & black_king)
                printf("B ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n    A B C D E F G H \n");
}

void print_mask(uint64_t num) {
    uint64_t mask;
    for (int i = 7; i >= 0; i--) {
        printf("%d   ", i + 1);
        for (int j = 0; j < 8; j++) {
            mask = (uint64_t)1 << i * 8 + j;
            if (mask & num) 
                printf("w ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n    A B C D E F G H \n");
}