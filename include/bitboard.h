#ifndef BITBOARD_H 
#define BITBOARD_H 

#include "include/types.h"
#include <assert.h>

#define STARTPOS_WHITEKING   0x00000002
#define STARTPOS_WHITEBISHOP 0x00000001
#define STARTPOS_WHITEROOK   0x00000008
#define STARTPOS_WHITEKNIGHT 0x00000004
#define STARTPOS_WHITEPAWN1  0x00000010
#define STARTPOS_WHITEPAWN2  0x00000020
#define STARTPOS_WHITEPAWN3  0x00000040
#define STARTPOS_WHITEPAWN4  0x00000080

#define STARTPOS_BLACKKING       0x20000000
#define STARTPOS_BLACKBISHOP     0x10000000
#define STARTPOS_BLACKROOK       0x80000000
#define STARTPOS_BLACKKNIGHT     0x40000000
#define STARTPOS_BLACKPAWN1      0x01000000
#define STARTPOS_BLACKPAWN2      0x02000000
#define STARTPOS_BLACKPAWN2      0x04000000
#define STARTPOS_BLACKPAWN4      0x08000000

const static U32 index32[32] = {
    0, 1, 2, 6, 3, 11, 7, 16, 4, 14, 12, 21, 8, 23, 17,
    26, 31, 5, 10, 15, 13, 20, 22, 25, 30, 9, 19, 24, 29,
    18, 28, 27
};

const static U32 bishopRange32[32] = {
    0x00008420,
    0x00000850,
    0x000001A0,
    0x00001240,
    0x00084202,
    0x00008505,
    0x00001A0A,
    0x00012404,
    0x00842024,
    0x00085058,
    0x0001A0A1,
    0x00124042,
    0x08420248,
    0x00850580,
    0x001A0A10,
    0x01240421,
    0x84202480,
    0x08505800,
    0x01A0A100,
    0x12404210,
    0x42024800,
    0x85058000,
    0x1A0A1000,
    0x24042100,
    0x20248000,
    0x50580000,
    0xA0A10000,
    0x40421000,
    0x02480000,
    0x05800000,
    0x0A100000,
    0x04210000
};

const static U32 knightRange32[32] = {

    0x00000240,
    0x00000580,
    0x00000A10,
    0x00000420,
    0x00002404,
    0x00005808,
    0x0000A10A,
    0x00004202,
    0x00024042,
    0x00058085,
    0x000A101A,
    0x00042024,
    0x00240420,
    0x00580850,
    0x00A101A0,
    0x00420240,
    0x02404200,
    0x05808500,
    0x0A101A00,
    0x04202400,
    0x24042000,
    0x58085000,
    0xA101A000,
    0x42024000,
    0x40420000,
    0x80850000,
    0x101A0000,
    0x20240000,
    0x04200000,
    0x08500000,
    0x01A00000,
    0x02400000

};

const static U32 rookRange32[32] = {

    0x1111111E,
    0x2222222D,
    0x4444444B,
    0x88888887,

    0x111111E1,
    0x222222D2,
    0x444444B4,
    0x88888878,

    0x11111E11,
    0x22222D22,
    0x44444B44,
    0x88888788,

    0x1111E111,
    0x2222D222,
    0x4444B444,
    0x88887888,

    0x111E1111,
    0x222D2222,
    0x444B4444,
    0x88878888,

    0x11E11111,
    0x22D22222,
    0x44B44444,
    0x88788888,

    0x1E111111,
    0x2D222222,
    0x4B444444,
    0x87888888,

    0xE1111111,
    0xD2222222,
    0xB4444444,
    0x78888888
};

const static U32 kingRange32[32] = {

    0x00000032,
    0x00000075, 
    0x000000EA,
    0x000000C4,
    0x00000323,
    0x00000757,
    0x00000EAE,
    0x00000C4C,
    0x00003230,
    0x00007570,
    0x0000EAE0,
    0x0000C4C0,
    0x00032300,
    0x00075700,
    0x000EAE00,
    0x000C4C00,
    0x00323000,
    0x00757000,
    0x00EAE000,
    0x00C4C000,
    0x03230000,
    0x07570000,
    0x0EAE0000,
    0x0C4C0000,
    0x32300000,
    0x75700000,
    0xEAE00000,
    0xC4C00000,
    0x23000000,
    0x57000000,
    0xAE000000,
    0x4C000000

};

/**
 * @author HZRT
 * @param bb Bitboard to scan 
 * @pre bb != 0
 * @returns index of lsb 
 */
static inline U32 BitScan(U32 bb) {
    static const U32 __deBruijn32 = 0x04653ADF;
    assert(bb != 0);
    return index32[(U32)((bb & -bb)*__deBruijn32) >> 27]; 
}

/**
 * @author HZRT
 * @param piece position of piece on the board
 * @pre piece != 0 and piece must be 2^n where 0 <= n <= 31
 * @returns index of lsb  
 */
static inline U32 BitScanSingle(U32 piece) {
    static const U32 __deBruijn32 = 0x04653ADF;
    assert(piece != 0);
    return index32[(piece * __deBruijn32) >> 27];
}

/**
 * @author HZRT
 * @param bb bitboard 
 * @pre bb != 0
 * @returns population count(Hamming weight)
 */
U32 PopCnt(U32 bb)
{
    U32 count = 0;
    while (bb) {
        count++;
        bb &= bb - 1;
    }
    return count;
}

U32 getBoardState(Player32* whites, Player32* blacks) {
    
    U32 bb = 0;
    bb |= (whites -> king | whites -> bishop | whites -> knight | whites -> rook);
    bb |= (whites -> p1 | whites -> p2 | whites -> p3 | whites -> p4);

    bb |= (blacks -> king | blacks -> bishop | blacks -> knight | blacks -> rook);
    bb |= (blacks -> p1 | blacks -> p2 | blacks -> p3 | blacks -> p4);

    return bb;
}

#endif 