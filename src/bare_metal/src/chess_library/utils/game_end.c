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
    switch (state->pieces.total) {
        case 2:
            return true;
        case 3:
            return (state->pieces.bishops == 1 || state->pieces.knights == 1);
        case 4:
            return ((state->wWBishopCaptured && state->bWBishopCaptured && state->pieces.bishops == 2) ||
                    (state->wBBishopCaptured && state->bBBishopCaptured && state->pieces.bishops == 2));
        default:
            return false;
    }
}

bool checkIf50MovesRuleApplies(GameState *state) {
    return state->counter == 100;
}