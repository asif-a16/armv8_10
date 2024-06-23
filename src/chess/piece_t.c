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

wchar_t getPieceCharL(piece_t piece) {
    switch(piece){
        case p:  return L'♙';
        case q:  return L'♕';
        case n:  return L'♘';
        case r:  return L'♖';
        case b:  return L'♗';
        case k:  return L'♔';
        case P:  return L'♟';
        case Q:  return L'♛';
        case N:  return L'♞';
        case R:  return L'♜';
        case B:  return L'♝';
        case K:  return L'♚';
        default: return L'·';
    }
}