#include "game_end.h"
#include "checkIfThreeFoldRepetition.h"

bool checkIfInsufficientMaterial(GameState *state);
bool checkIf50MovesRuleApplies(GameState *state);

bool hasGameEnded(GameState *state) {
    checkIfCheckmatedOrStalemateAndUpdateState(state);

    if (checkIfInsufficientMaterial(state)) { state->endReason = InsufficientMaterial; }
    if (checkIf50MovesRuleApplies(state)) { state->endReason = FiftyMoveRule; }
    if (checkIfThreeFoldRepetition(state)) { state->endReason = ThreeFoldRepetition; }

    return state->endReason != None;
}

bool checkIfInsufficientMaterial(GameState *state) {
    switch (state->pc_total) {
        case 2:
            return true;
        case 3:
            return (state->pc_bishops == 1 || state->pc_knights == 1);
        case 4:
            return ((state->wWBishopCaptured && state->bWBishopCaptured && state->pc_bishops == 2) ||
                    (state->wBBishopCaptured && state->bBBishopCaptured && state->pc_bishops == 2));
        default:
            return false;
    }
}

bool checkIf50MovesRuleApplies(GameState *state) {
    return state->counter == 100;
}