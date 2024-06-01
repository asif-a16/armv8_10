#include "execute_pawn_move.h"

char* getPromotionPieceFromPlayer() {
    static char move[6];
    printf("1 = Queen || 2 = Knight || 3 = Rook || 4 = Bishop\n");
    printf("Enter an int for the piece you want to change to: ");
    scanf("%1s", move);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return move;
}

int getPawnPromotion(GameState *state) {
    if (state->isVirtual) { return 1; }

    while (true) {
        char *move = getPromotionPieceFromPlayer();
        int chosenPiece = *move - '0';
        if (chosenPiece >= 1 && chosenPiece <= 4) {
            return chosenPiece;
        }
        printf("Invalid input\n");
    }
}

void executePawnMove(GameState *state, Move *move) {
    bool isFileDifferent = (((move->strtPos) % 8) != ((move->endPos) % 8));
    if (state->currentPlayer == WHITE) {
        if ((move->strtPos) >= 8 && (move->strtPos) < 16 && (move->endPos) >= 24 && (move->endPos) < 32) {
            state->previousMove = move->endPos;
            return;
        }
        bool isEndPosEmpty = positionIsEmpty(state->board, move->endPos);

        if (isFileDifferent && isEndPosEmpty) {
            removePiece(state->board, move->endPos-8);
        }

    } else {
        if ((move->strtPos) >= 48 && (move->strtPos) < 56 && (move->endPos) >= 32 && (move->endPos) < 40) {
            state->previousMove = move->endPos;
            return;
        }
        bool isEndPosEmpty = positionIsEmpty(state->board, move->endPos);

        if (isFileDifferent && isEndPosEmpty) {
            removePiece(state->board, move->endPos + 8);
        }

    }

    if (((move->endPos) >= 0 && (move->endPos) < 8) || ((move->endPos) >= 56 && (move->endPos) < 64)) {
        int chosenPiece = getPawnPromotion(state);
        move->pieceToMove += chosenPiece;
        if (state->currentPlayer == BLACK) {
            move->pieceToMove += 8;
        }
    }
}