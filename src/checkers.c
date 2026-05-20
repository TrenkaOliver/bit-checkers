#include "../include/header.h"

const uint64_t A  = 0x0101010101010101;
const uint64_t H  = 0x8080808080808080;
const uint64_t AB = 0x0303030303030303;
const uint64_t GH = 0xC0C0C0C0C0C0C0C0;

const uint64_t LAST_RANK  = (uint64_t)0xFF << 56;
const uint64_t FIRST_RANK = 0xFF; 

uint64_t white_men = (uint64_t)0x55AA55;
uint64_t black_men = (uint64_t)0xAA55AA << 40;
uint64_t white_king = 0;
uint64_t black_king = 0;

uint64_t must_move = ~0;

int is_white = 1;

void init(uint64_t *opponent, uint64_t *team, uint64_t *unified);
void move(uint64_t from, uint64_t to, int is_king);
int take(uint64_t from, uint64_t to, uint64_t opponent, int is_king);
int try_promote(uint64_t piece);
int can_take_up(uint64_t unified, uint64_t opponent, uint64_t piece);
int can_take_down(uint64_t unified, uint64_t opponent, uint64_t piece);
int can_move_up(uint64_t unified, uint64_t piece);
int can_move_down(uint64_t unified, uint64_t piece);
int is_game_over(uint64_t opponent, uint64_t team);

int process_move(int from_idx, int to_idx) {
    int has_takes, has_moves;
    uint64_t opponent, team, unified;

    uint64_t from = (uint64_t)1 << from_idx;
    uint64_t to = (uint64_t)1 << to_idx;

    init(&opponent, &team, &unified);
        
    has_takes = can_take_up(unified, opponent, is_white ? team : black_king) ||
                can_take_down(unified, opponent, is_white ? white_king : team);

    if (to & unified) return 1; //check if user wants to move to another piece's location

    if (!(from & must_move)) return 6; //check if user moves with the designated piece (if any)

    if (from & (is_white ? white_men : black_men)) { //men
        if (is_white ? ((from & ~A) << 7 | (from & ~H) << 9 ) & to //check for valid move
                    : ((from & ~H) >> 7 | (from & ~A) >> 9 ) & to) {
            if (has_takes) return 2; //return error if could take
            move(from, to, 0); //move piece
            try_promote(to); //try to promote it if on last/first rank
        } else if (is_white ? ((from & ~AB) << 14 | (from & ~GH) << 18) & to //check for valid taking move
                            : ((from & ~GH) >> 14 | (from & ~AB) >> 18) & to) {
            if (take(from, to, opponent, 0)) return 3; //if take is invalid return error
            init(&opponent, &team, &unified); //recalculate modified masks
            //check if can take again, direction depends on color and whether promotion has happend
            if (try_promote(to) ^ is_white ? can_take_up(unified, opponent, to) : can_take_down(unified, opponent, to)) {
                must_move = to; //if happend mark this piece, so next time <color> has to move this
                return 0; //return early so must move doesn't reset and is_white isn't toggled
            }
            if (is_game_over(opponent, team)) return 7 + is_white; //check if there are any remaining opponent
        } else {
            return 4;
        }
    } else if (from & (is_white ? white_king : black_king)) { //kings, structure basically same, checks goes both up and down
        if (((from & ~H) >> 7 | (from & ~A) >> 9  | (from & ~A) << 7 | (from & ~H) << 9 ) & to) {
            if (has_takes) return 2;
            move(from, to, 1);
        } else if (((from & ~GH) >> 14 | (from & ~AB) >> 18 | (from & ~AB) << 14 | (from & ~GH) << 18) & to) {
            if (take(from, to, opponent, 1)) return 3;
            init(&opponent, &team, &unified);
            if (can_take_up(unified, opponent, to) || can_take_down(unified, opponent, to)) {
                must_move = to;
                return 0;
            }
            if (is_game_over(opponent, team)) return 7 + is_white;
        } else {
            return 4;
        }
    } else { //nothing found
        return 5;
    }
    
    is_white = !is_white; //other color is next
    must_move = ~0; //can move with all the pieces

    team = is_white ? white_men | white_king : black_men | black_king; //recalculate team
    has_moves = can_move_up(unified, is_white ? team : black_king) ||
                can_move_down(unified, is_white ? white_king : team);
    has_takes = can_take_up(unified, opponent, is_white ? team : black_king) ||
                can_take_down(unified, opponent, is_white ? white_king : team);
    
    if(!has_takes && !has_moves) return 7 + !is_white; //if player doesn't have moves nor takes other player wins
    

    return 0;
}

void init(uint64_t *opponent, uint64_t *team, uint64_t *unified) {
    *opponent = is_white ? black_men | black_king : white_men | white_king;
    *team = is_white ? white_men | white_king : black_men | black_king;
    *unified = *team | *opponent;
}

void move(uint64_t from, uint64_t to, int is_king) {
    uint64_t *piece = is_white ? (is_king ? &white_king : &white_men) : (is_king ? &black_king : &black_men);
    *piece &= ~from;
    *piece |= to;
}

int take(uint64_t from, uint64_t to, uint64_t opponent, int is_king) {
    uint64_t unified = from | to;
    uint64_t middle = (unified & ~A) << 7 & (unified & ~H) >> 7 |
    (unified & ~H) << 9 & (unified & ~A) >> 9;
    
    if (!(middle & opponent)) return 1;
    
    if (is_white) {
        black_men &= ~middle;
        black_king &= ~middle;
    } else {
        white_men &= ~middle;
        white_king &= ~middle;
    }
    
    move(from, to, is_king);
    return 0;
}

int try_promote(uint64_t piece) {
    if (is_white && piece & LAST_RANK) {
        white_men &= ~piece;
        white_king |= piece;
        return 1;
    } else if (piece & FIRST_RANK) {
        black_men &= ~piece;
        black_king |= piece;
        return 1;
    }
    return 0;
}

//free squares in a direcetion + mask for safe shifting -> opponent -> given piece/piece set, first left, than right
int can_take_up(uint64_t unified, uint64_t opponent, uint64_t piece) {
    return (~(unified | GH) >> 7 & opponent) >> 7 & piece ||
           (~(unified | AB) >> 9 & opponent) >> 9 & piece;
}

int can_take_down(uint64_t unified, uint64_t opponent, uint64_t piece) {
    return (~(unified | GH) << 9 & opponent) << 9 & piece ||
           (~(unified | AB) << 7 & opponent) << 7 & piece;
}

//free squares + mask -> piece/piece set, first left than right
int can_move_up(uint64_t unified, uint64_t piece) {
    return ~(unified | H) >> 7 & piece ||
           ~(unified | A) >> 9 & piece;
}

int can_move_down(uint64_t unified, uint64_t piece) {
    return ~(unified | H) << 9 & piece ||
           ~(unified | A) << 7 & piece;
}

//checks whether both teams have remaining pieces
int is_game_over(uint64_t opponent, uint64_t team) {
    return !(opponent && team);
}
