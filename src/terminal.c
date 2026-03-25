/*

    Copyright (C) 2026 
    Hazret Hasanov

*/
#include <stdio.h>
#include "include/types.h"
#include "include/bitboard.h"
#include "include/color.h"

#define  WHITEKING      ANSI_BOLD_BLUE"K"ANSI_BOLD_WHITE
#define  BLACKKING      ANSI_BOLD_RED"K"ANSI_BOLD_WHITE
#define  WHITEROOK      ANSI_BOLD_BLUE"R"ANSI_BOLD_WHITE
#define  BLACKROOK      ANSI_BOLD_RED"R"ANSI_BOLD_WHITE
#define  WHITEBISHOP    ANSI_BOLD_BLUE"B"ANSI_BOLD_WHITE
#define  BLACKBISHOP    ANSI_BOLD_RED"B"ANSI_BOLD_WHITE   
#define  WHITEKNIGHT    ANSI_BOLD_BLUE"A"ANSI_BOLD_WHITE
#define  BLACKKNIGHT    ANSI_BOLD_RED"A"ANSI_BOLD_WHITE
#define  WHITEPAWN      ANSI_BOLD_BLUE"P"ANSI_BOLD_WHITE
#define  BLACKPAWN      ANSI_BOLD_RED"P"ANSI_BOLD_WHITE

void printTable(Player32* white, Player32* black) {

    #define BSS BitScanSingle
    static char* arr[32];
    for (int i = 0; i < 32; i++) arr[i] = "0";   
    
    arr[BSS(white -> king)] = WHITEKING;
    arr[BSS(black -> king)] = BLACKKING;

    if (white -> rook) 
        arr[BSS(white -> rook)] = WHITEROOK;

    if (white -> knight)
        arr[BSS(white -> knight)] = WHITEKNIGHT;

    if (white -> bishop)
        arr[BSS(white -> bishop)] = WHITEBISHOP;

    if (white -> p1)
        arr[BSS(white -> p1)] = WHITEPAWN;
    if (white -> p2)
        arr[BSS(white -> p2)] = WHITEPAWN;
    if (white -> p3)
        arr[BSS(white -> p3)] = WHITEPAWN;
    if (white -> p4)
        arr[BSS(white -> p4)] = WHITEPAWN;

    if (black -> rook)
        arr[BSS(black -> rook)] = BLACKROOK;
    
    if (black -> bishop)
        arr[BSS(black -> bishop)] = BLACKBISHOP;
    
    if (black -> knight)
        arr[BSS(black -> knight)] = BLACKKNIGHT;

    if (black -> p1)
        arr[BSS(black -> p1)] = BLACKPAWN;
    if (black -> p2)
        arr[BSS(black -> p2)] = BLACKPAWN;
    if (black -> p3)
        arr[BSS(black -> p3)] = BLACKPAWN;
    if (black -> p4)
        arr[BSS(black -> p4)] = BLACKPAWN;

    #undef BSS  // love undef

    for (int i = 31; i >= 0; i--) {
        printf("%s ",arr[i]);
        if (i % 4 == 0)
            printf("\n");
    }

}


int main() 
{
    Player32 whites;
    whites.king   = 0x00000002;
    whites.bishop = 0x00000001;
    whites.rook   = 0x00000008;
    whites.knight = 0x00000004;
    whites.p1     = 0x00000010;
    whites.p2     = 0x00000020;
    whites.p3     = 0x00000040;
    whites.p4     = 0x00000080;

    Player32 blacks;
    blacks.king   = 0x20000000;
    blacks.bishop = 0x10000000;
    blacks.rook   = 0x80000000;
    blacks.knight = 0x40000000;
    blacks.p1     = 0x01000000;
    blacks.p2     = 0x02000000;
    blacks.p3     = 0x04000000;
    blacks.p4     = 0x08000000;

    printTable(&whites, &blacks);

}

