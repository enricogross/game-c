#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include<locale.h>


#define SIZE 8

char board[SIZE][SIZE];

void initBoard() {
     setlocale(LC_ALL, "Portuguese");
   int i;
    for ( i = 0; i < SIZE; i++) {
        int j;
		for ( j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3)
                    board[i][j] = 'b'; // pretas
                else if (i > 4)
                    board[i][j] = 'r'; // vermelhas
                else
                    board[i][j] = '.';
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void printBoard() {
    printf("\n    0 1 2 3 4 5 6 7\n");
    printf("   -----------------\n");

   int i;
    for (i = 0; i < SIZE; i++) {
        printf("%d | ", i);

       int j;
	    for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }

        printf("|\n");
    }

    printf("   -----------------\n");
    printf("r = Vermelho | b = Preto\n");
    printf("R = Dama Vermelha | B = Dama Preta\n");
}

int isInside(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

int validMove(int sr, int sc, int dr, int dc, char player) {
    if (!isInside(sr, sc) || !isInside(dr, dc))
        return 0;

    char piece = board[sr][sc];

    if (piece == '.' || piece == ' ')
        return 0;

    if (player == 'r' && piece != 'r' && piece != 'R')
        return 0;

    if (player == 'b' && piece != 'b' && piece != 'B')
        return 0;

    if (board[dr][dc] != '.')
        return 0;

    int rowDiff = dr - sr;
    int colDiff = dc - sc;

    // Movimento simples
    if (piece == 'r') {
        if (rowDiff == -1 && abs(colDiff) == 1)
            return 1;

        if (rowDiff == -2 && abs(colDiff) == 2) {
            int mr = (sr + dr) / 2;
            int mc = (sc + dc) / 2;

            if (tolower(board[mr][mc]) == 'b')
                return 2;
        }
    }

    if (piece == 'b') {
        if (rowDiff == 1 && abs(colDiff) == 1)
            return 1;

        if (rowDiff == 2 && abs(colDiff) == 2) {
            int mr = (sr + dr) / 2;
            int mc = (sc + dc) / 2;

            if (tolower(board[mr][mc]) == 'r')
                return 2;
        }
    }

    // Damas
    if (piece == 'R' || piece == 'B') {
        if (abs(rowDiff) == 1 && abs(colDiff) == 1)
            return 1;

        if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
            int mr = (sr + dr) / 2;
            int mc = (sc + dc) / 2;

            if (piece == 'R' && tolower(board[mr][mc]) == 'b')
                return 2;

            if (piece == 'B' && tolower(board[mr][mc]) == 'r')
                return 2;
        }
    }

    return 0;
}

void makeMove(int sr, int sc, int dr, int dc, int moveType) {
    char piece = board[sr][sc];

    board[dr][dc] = piece;
    board[sr][sc] = '.';

    if (moveType == 2) {
        int mr = (sr + dr) / 2;
        int mc = (sc + dc) / 2;
        board[mr][mc] = '.';
    }

    // Promoção para dama
    if (piece == 'r' && dr == 0)
        board[dr][dc] = 'R';

    if (piece == 'b' && dr == SIZE - 1)
        board[dr][dc] = 'B';
}

int countPieces(char player) {
    int count = 0;
   int i;
    for (i = 0; i < SIZE; i++) {
         int j;
		for ( j = 0; j < SIZE; j++) {
            if (tolower(board[i][j]) == player)
                count++;
        }
    }

    return count;
}

int main() {
    int sr, sc, dr, dc;
    char currentPlayer = 'r';

    initBoard();

    while (1) {
        printBoard();

        if (countPieces('r') == 0) {
            printf("\nPretas venceram!\n");
            break;
        }

        if (countPieces('b') == 0) {
            printf("\nVermelhas venceram!\n");
            break;
        }

        printf("\nJogador %s\n",
            currentPlayer == 'r' ? "Vermelho" : "Preto");

        printf("Digite linha e coluna da peça: ");
        scanf("%d %d", &sr, &sc);

        printf("Digite linha e coluna do destino: ");
        scanf("%d %d", &dr, &dc);

        int moveType = validMove(sr, sc, dr, dc, currentPlayer);

        if (moveType) {
            makeMove(sr, sc, dr, dc, moveType);

            currentPlayer = (currentPlayer == 'r') ? 'b' : 'r';
        } else {
            printf("\nMovimento inválido!\n");
        }
    }

    return 0;
}
