#include "board.h"

/*void printBoard(piece_t *board) {
    printf("  |");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n  ⊥");
    for (int i = 0; i < 8; i++) {
        printf("_⊥");
    }
    printf("\n");

    for (int i = 0; i < 8*2; i++) {
        if (i%2 == 0 && i != 0) {
            printf("--+");
            for (int j = 0; j < 8; j++) {
                printf("-+");
            }
            printf("--");
            printf("\n");
        } else if (i == 0) {
            continue;
        } else {
            int reverseRow = 7 - i/2;
            printf("%d |", 7-i/2+1);
            for (int j = 0; j < 8; j++) {
                int index = reverseRow * 8 + j;
                printf("%c", getPieceChar(board[index]));
                printf("|");
            }
            printf(" %d", 7-i/2+1);
            printf("\n");
        }
    }
    printf("  T");
    for (int i = 0; i < 8; i++) {
        printf("‾T");
    }
    printf("\n  |");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n");
}*/

void printBoardL(piece_t *board) {
    wprintf(L"   a b c d e f g h  \n");
    wprintf(L"  +----------------+\n");
    for (int row = 7; row >= 0; row--) {
        wprintf(L"%d |", row + 1);
        for (int col = 0; col < 8; col++) {
            int index = row * 8 + col;
            wchar_t pieceChar = getPieceCharL(board[index]);
            wprintf(L"%lc ", pieceChar);
        }
        wprintf(L"| %d\n", row + 1);
    }
    wprintf(L"  +----------------+\n");
    wprintf(L"   a b c d e f g h  \n\n");
}

void print_piece_chosen_BoardL(piece_t *board, FixedArray possible_moves) {
    wprintf(L"   a b c d e f g h  \n");
    wprintf(L"  +----------------+\n");
    for (int row = 7; row >= 0; row--) {
        wprintf(L"%d |", row + 1);
        for (int col = 0; col < 8; col++) {
            int index = row * 8 + col;
            wchar_t pieceChar = getPieceCharL(board[index]);
            if (pieceChar == L'·' && isInArray(&possible_moves, index)) {
                wprintf(L"■ ");
            } else {
                wprintf(L"%lc ", pieceChar);
            }
        }
        wprintf(L"| %d\n", row + 1);
    }
    wprintf(L"  +----------------+\n");
    wprintf(L"   a b c d e f g h  \n\n");
}

/*void print_piece_chosen_Board(piece_t *board, FixedArray possible_moves) {
    printf("  |");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n  ⊥");
    for (int i = 0; i < 8; i++) {
        printf("_⊥");
    }
    printf("\n");

    for (int i = 0; i < 8*2; i++) {
        if (i%2 == 0 && i != 0) {
            printf("--+");
            for (int j = 0; j < 8; j++) {
                printf("-+");
            }
            printf("--");
            printf("\n");
        } else if (i == 0) {
            continue;
        } else {
            int reverseRow = 7 - i/2;
            printf("%d |", 7-i/2+1);
            for (int j = 0; j < 8; j++) {
                int index = reverseRow * 8 + j;
                char letter = getPieceChar(board[index]);
                if (letter == '-' && isInArray(&possible_moves, index)) {
                    printf("0");
                } else {
                    printf("%c", letter);
                }
                printf("|");
            }
            printf(" %d", 7-i/2+1);
            printf("\n");
        }
    }
    printf("  T");
    for (int i = 0; i < 8; i++) {
        printf("‾T");
    }
    printf("\n  |");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n\n");
}*/

piece_t *initializeBoard() {
    static piece_t board[64] = {
        3,  2,  4,  1,   5,  4,  2,  3,
        0,  0,  0,  0,   0,  0,  0,  0,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
         8,  8,  8,  8,  8,  8,  8,  8,
        11, 10, 12,  9, 13, 12, 10, 11
    };
    return board;
}

piece_t *init_castling_into_check_board() {
    static piece_t board[64] = {
        3,  16, 16, 16,  5,  4,  2,  3,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16,  9, 9, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
         8,  8,  8,  8,  8,  8,  8,  8,
        11, 10, 12,  9, 13, 12, 10, 11
    };
    return board;
}
piece_t *init_pinned_Board_black() {
    static piece_t board[64] = {
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16,  3, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 10, 16, 16, 16,
        16, 16, 16, 16, 13, 16, 16, 16
    };
    return board;
}
piece_t *init_pinned_Board() {
    static piece_t board[64] = {
        16, 16, 16, 16,  5, 16, 16, 16,
        16, 16, 16, 16,  2, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 11, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16
    };
    return board;
}
piece_t *about_to_be_mated_board() {
    static piece_t board[64] = {
        16, 16, 16, 16,  5, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 11,
        16, 16, 16, 16, 16, 16, 11, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16
    };
    return board;
}

piece_t *init_whiteCanCheckmateH5xF7_Board() {
    static piece_t board[64] = {
            3,  2,  4,  16,   5,  4,  2,  3,
            0,  0,  0,  0,   16,  0,  0,  0,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 4, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 8, 16, 16, 1,
            16, 16, 16, 8, 16, 16, 16, 16,
            8,  8,  8,  16,  16,  8,  8,  8,
            11, 10, 12,  9, 13, 12, 10, 11
    };
    return board;
}

piece_t *init_empty_board() { // this is to be used by us to make custom boards
    static piece_t board[64] = {
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16
    };
    return board;
}



void printGameState(GameState *state) {
    printBoardL(state->board);
}