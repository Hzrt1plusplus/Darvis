#ifndef TYPES_H 
#define TYPES_H 

#include <stdint.h>

typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;


typedef struct {

    U32 king;
    U32 bishop;
    U32 knight;
    U32 rook;
    U32 p1, p2, p3, p4;

} Player32;

typedef enum {

    KING,
    BISHOP,
    KNIGHT,
    ROOK,
    PAWN

} Pieces;

#endif // TYPES_H