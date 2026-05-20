#include <stdio.h>
#include <stdint.h>

extern uint64_t white_men;
extern uint64_t black_men;
extern uint64_t white_king;
extern uint64_t black_king;

int is_white;

int read_line(char *s, int max_len);
int process_input(char *input, int *from_idx, int *to_idx);
void print_board();
void print_mask(uint64_t num);

int process_move(int from_idx, int to_idx);