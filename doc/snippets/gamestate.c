typedef struct {
    piece_t *board;
    int currentPlayer;
    int previousMove;
    bool wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved;
    bool wWBishopCaptured, wBBishopCaptured, bWBishopCaptured, bBBishopCaptured;
    PieceCounts pieces;
    int counter;
    FenHistory history;
    GameEnd endReason;
} GameState;