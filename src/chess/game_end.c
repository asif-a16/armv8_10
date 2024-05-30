#include "game_end.h"

bool hasGameEnded(GameState *state) {
    checkIfCheckmated(state);

    return state->endReason != None;
}

void evaluateGameTermination(GameState *state) {
    switch (state->endReason) {
        case Checkmate:
            printf("Game ended by checkmate\n");
            break;
        case Stalemate:
            printf("Game ended by stalemate\n");
            break;
        default:
            break;
    }
}