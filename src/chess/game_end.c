#include "game_end.h"

bool hasGameEnded(GameState *state) {
    return state->endReason != None;
}