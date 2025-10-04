#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10
#define PLAYERS 3

void setupBoard(char board[MAX][MAX], int n);
void showBoard(char board[MAX][MAX], int n);
int isValid(char board[MAX][MAX], int n, int r, int c);
int hasWinner(char board[MAX][MAX], int n, char sym);
int isFull(char board[MAX][MAX], int n);
void playerMove(char board[MAX][MAX], int n, char sym);
void computerMove(char board[MAX][MAX], int n, char sym, char enemy);


int main() {
    srand(time(NULL));
    int n, mode, totalPlayers;

    printf("Enter board size (3–10): ");
    scanf("%d", &n);

    if (n < 3 || n > 10) {
        printf("❌ Invalid size!\n");
        return 1;
    }

    printf("\nGame Modes:\n");
    printf("1. Player vs Player\n");
    printf("2. Player vs Computer\n");
    printf("3. 3-Player Match\n");
    printf("Choose: ");
    scanf("%d", &mode);

    switch(mode) {
        case 1: totalPlayers = 2; break;
        case 2: totalPlayers = 2; break;
        case 3: totalPlayers = 3; break;
        default: printf("❌ Wrong option!\n"); return 1;
    }

    char board[MAX][MAX];
    setupBoard(board, n);

    char symbols[PLAYERS] = {'X','O','Z'};
    int type[PLAYERS]; 

    if (mode == 1) { type[0] = type[1] = 0; }
    else if (mode == 2) { type[0] = 0; type[1] = 1; }
    else {
        printf("\nSet each player type (0=Human, 1=Computer):\n");
        for (int i = 0; i < totalPlayers; i++) {
            printf("Player %d (%c): ", i+1, symbols[i]);
            scanf("%d", &type[i]);
        }
    }

    int turn = 0;
    while (1) {
        showBoard(board, n);
        printf("👉 Turn: Player %d (%c)\n", turn+1, symbols[turn]);

        if (type[turn] == 0)
            playerMove(board, n, symbols[turn]);
        else
            computerMove(board, n, symbols[turn], symbols[(turn+1) % totalPlayers]);

        if (hasWinner(board, n, symbols[turn])) {
            showBoard(board, n);
            printf("🎉 Player %d (%c) WINS!\n", turn+1, symbols[turn]);
            break;
        }
        if (isFull(board, n)) {
            showBoard(board, n);
            printf("🤝 Draw! No moves left.\n");
            break;
        }
        turn = (turn+1) % totalPlayers;
    }

    return 0;
}


void setupBoard(char board[MAX][MAX], int n) {
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            board[r][c] = '-';
}

void showBoard(char board[MAX][MAX], int n) {
    printf("\n   ");
    for (int c = 0; c < n; c++) printf("%2d ", c+1);
    printf("\n");
    for (int r = 0; r < n; r++) {
        printf("%2d ", r+1);
        for (int c = 0; c < n; c++) {
            printf(" %c ", board[r][c]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValid(char board[MAX][MAX], int n, int r, int c) {
    return (r>=0 && r<n && c>=0 && c<n && board[r][c]=='-');
}

int hasWinner(char board[MAX][MAX], int n, char sym) {

    for (int r = 0; r < n; r++) {
        int ok = 1;
        for (int c = 0; c < n; c++) if (board[r][c] != sym) { ok=0; break; }
        if (ok) return 1;
    }

    for (int c = 0; c < n; c++) {
        int ok = 1;
        for (int r = 0; r < n; r++) if (board[r][c] != sym) { ok=0; break; }
        if (ok) return 1;
    }

    int ok = 1;
    for (int i=0; i<n; i++) if (board[i][i]!=sym) { ok=0; break; }
    if (ok) return 1;

    ok=1;
    for (int i=0; i<n; i++) if (board[i][n-1-i]!=sym) { ok=0; break; }
    if (ok) return 1;

    return 0;
}

int isFull(char board[MAX][MAX], int n) {
    for (int r=0; r<n; r++)
        for (int c=0; c<n; c++)
            if (board[r][c]=='-') return 0;
    return 1;
}

void playerMove(char board[MAX][MAX], int n, char sym) {
    int r,c;
    while (1) {
        printf("Enter row & col: ");
        scanf("%d%d",&r,&c);
        r--; c--;
        if (isValid(board,n,r,c)) {
            board[r][c]=sym; break;
        } else printf("⚠ Invalid! Try again.\n");
    }
}

void computerMove(char board[MAX][MAX], int n, char sym, char enemy) {
    int r,c;

    for (int i=0;i<n;i++) for (int j=0;j<n;j++) {
        if (isValid(board,n,i,j)) {
            board[i][j]=sym;
            if (hasWinner(board,n,sym)) {
                printf("🤖 AI plays (%d,%d) to win\n",i+1,j+1);
                return;
            }
            board[i][j]='-';
        }
    }

    for (int i=0;i<n;i++) for (int j=0;j<n;j++) {
        if (isValid(board,n,i,j)) {
            board[i][j]=enemy;
            if (hasWinner(board,n,enemy)) {
                board[i][j]=sym;
                printf("🤖 AI blocks at (%d,%d)\n",i+1,j+1);
                return;
            }
            board[i][j]='-';
        }
    }

    do { r=rand()%n; c=rand()%n; } while(!isValid(board,n,r,c));
    board[r][c]=sym;
    printf("🤖 AI random move (%d,%d)\n",r+1,c+1);
}
