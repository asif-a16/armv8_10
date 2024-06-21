#include "piece_t.h"

char getPieceChar(piece_t piece) {
    switch(piece){
        case P:  return 'P';
        case Q:  return 'Q';
        case N:  return 'N';
        case R:  return 'R';
        case B:  return 'B';
        case K:  return 'K';
        case p:  return 'p';
        case q:  return 'q';
        case n:  return 'n';
        case r:  return 'r';
        case b:  return 'b';
        case k:  return 'k';
        default: return '-';
    }
}