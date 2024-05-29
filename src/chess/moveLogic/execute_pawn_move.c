#include "execute_pawn_move.h"
#include "get_moves.h"

char* getPromotionPieceFromPlayer() {
    static char move[6];
    printf("1 = Queen || 2 = Rook || 3 = Bishop || 4 = Knight\n");
    printf("Enter an int for the piece you want to change to: ");
    scanf("%1s", move);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return move;
}

int getPawnPromotion() {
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
    if (state->currentPlayer == WHITE) {
        if (whitePawnIsOnOriginalRank(move->strtPos)) {
            state->previousMove = move->endPos;
            return;
        }
        state->previousMove = -1;
        bool isFileDifferent = move->startFile != move->endFile;
        bool isEndPosEmpty = positionIsEmpty(state->board, move->endPos);

        if (isFileDifferent && isEndPosEmpty) {
            removePiece(state->board, move->endPos-8);
        }

    } else {
        if (blackPawnIsOnOriginalRank(move->strtPos)) {
            state->previousMove = move->endPos;
            return;
        }
        state->previousMove = -1;
        bool isFileDifferent = move->startFile != move->endFile;
        bool isEndPosEmpty = positionIsEmpty(state->board, move->endPos);

        if (isFileDifferent && isEndPosEmpty) {
            removePiece(state->board, move->endPos + 8);
        }

    }

    if (pawnIsOnFinalRank(move->endPos)) {
        int chosenPiece = getPawnPromotion();
        switch (chosenPiece) {
            case 1:
                move->pieceToMove = Q;
                break;
            case 2:
                move->pieceToMove = R;
                break;
            case 3:
                move->pieceToMove = B;
                break;
            case 4:
                move->pieceToMove = K;
                break;
        }
        if (state->currentPlayer == BLACK) {
            move->pieceToMove += 8;
        }
    }
}