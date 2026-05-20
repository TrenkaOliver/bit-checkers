#include "./include/header.h"

#define MAX_LEN 10

void print_board(void);

int main() {
    char input[MAX_LEN];
    int len, result, from_idx, to_idx;

    while (1) {
        print_board();
        printf("\n%s moves\n", is_white ? "white" : "black");

        len = read_line(input, MAX_LEN);

        result = process_input(input, &from_idx, &to_idx);
        switch (result) {
        case 0:
            break;
        case 1:
            printf("use format: {from file}{from rank} {to file}{to rank}\n");
            break;
        case 2:
            printf("ranks must be between 1 and 8\n");
            break;
        case 3:
            printf("files must be between a and h\n");
            break;
        default:
            printf("unknown problem\n");
            break;
        }

        result = process_move(from_idx, to_idx);
        switch (result) {
        case 0:
            break;
        case 1:
            printf("you cannot move there, there's another piece\n");
            break;
        case 2:
            printf("you must take\n");
            break;
        case 3:
            printf("you cannot take like that\n");
            break;
        case 4:
            printf("invalid move\n");
            break;
        case 5:
            printf("invalid starting position\n");
            break;
        case 6:
            printf("cannot move with that piece\n");
            break;
        case 7:
            printf("black won\n");
            return 0;
        case 8:
            printf("white won\n");
            return 0;
        default:
            printf("unknown problem\n");
            break;
        }
    }
}