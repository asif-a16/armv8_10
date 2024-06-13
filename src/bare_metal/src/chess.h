#ifndef CHESS_H
#define CHESS_H

#include <stdbool.h>

typedef struct GameState;
typedef struct FixedArray;
typedef struct Move;

GameState initializeGameState();
FixedArray getMovesForPiece(GameState *state, int pieceIndex);
void executeMove(GameState *state, Move move);
bool hasGameEnded(GameState *state);
void resign(GameState *state);

#endif