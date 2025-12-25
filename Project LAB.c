#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define MAX_USER 100
#define NAME_LEN 50
#define PASS_LEN 50
#define WIDTH 30
#define HEIGHT 20


struct User {
    char username[NAME_LEN];
    char password[PASS_LEN];
    int wins;
    int losses;
    int draws;
};

struct User users[MAX_USER];
int userCount = 0;
int currentUser = -1;


void loadUsers() {
    FILE *f = fopen("users.dat", "rb");
    if (f != NULL) {
        fread(&userCount, sizeof(int), 1, f);
        fread(users, sizeof(struct User), userCount, f);
        fclose(f);
    }
}

void saveUsers() {
    FILE *f = fopen("users.dat", "wb");
    fwrite(&userCount, sizeof(int), 1, f);
    fwrite(users, sizeof(struct User), userCount, f);
    fclose(f);
}


void registerUser() {
    char uname[NAME_LEN], pass[PASS_LEN];
    int i;

    printf("\n=== REGISTER ===\n");
    printf("Username: ");
    scanf("%s", uname);

   
    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, uname) == 0) {
            printf("Username sudah dipakai!\n");
            return;
        }
    }

    printf("Password: ");
    scanf("%s", pass);

    strcpy(users[userCount].username, uname);
    strcpy(users[userCount].password, pass);
    users[userCount].wins = 0;
    users[userCount].losses = 0;
    users[userCount].draws = 0;

    userCount++;
    saveUsers();
    printf("Register berhasil!\n");
}


void loginUser() {
    char uname[NAME_LEN], pass[PASS_LEN];
    int i;

    printf("\n=== LOGIN ===\n");
    printf("Username: ");
    scanf("%s", uname);
    printf("Password: ");
    scanf("%s", pass);

    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, uname) == 0 &&
            strcmp(users[i].password, pass) == 0) {
            currentUser = i;
            printf("Login sukses! Selamat datang, %s\n", uname);
            return;
        }
    }

    printf("Username atau password salah!\n");
}

void showLeaderboard() {
    int i;
    printf("\n===== LEADERBOARD =====\n");
    for (i = 0; i < userCount; i++) {
        printf("%d. %s | W:%d L:%d D:%d\n",
               i + 1,
               users[i].username,
               users[i].wins,
               users[i].losses,
               users[i].draws);
    }
}


void playRPS() {
    int player, ai;
    char *opt[3] = {"Batu", "Gunting", "Kertas"};

    printf("\n=== BATU GUNTING KERTAS ===\n");
    printf("0 = Batu\n1 = Gunting\n2 = Kertas\nPilih: ");
    scanf("%d", &player);

    ai = rand() % 3;

    printf("Kamu : %s\n", opt[player]);
    printf("AI   : %s\n", opt[ai]);

    if (player == ai) {
        printf("Hasil: Seri!\n");
        users[currentUser].draws++;
    } else if ((player == 0 && ai == 1) ||
               (player == 1 && ai == 2) ||
               (player == 2 && ai == 0)) {
        printf("Hasil: Kamu Menang!\n");
        users[currentUser].wins++;
    } else {
        printf("Hasil: Kamu Kalah!\n");
        users[currentUser].losses++;
    }

    saveUsers();
}


char board[9];

void resetBoard() {
    int i;
    for (i = 0; i < 9; i++)
        board[i] = ' ';
}

void printBoard() {
    printf("\n %c | %c | %c\n", board[0], board[1], board[2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", board[3], board[4], board[5]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", board[6], board[7], board[8]);
}

int checkWinner() {
    int L[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    int i, a, b, c;

    for (i = 0; i < 8; i++) {
        a = L[i][0]; b = L[i][1]; c = L[i][2];
        if (board[a] == board[b] && board[b] == board[c] && board[a] != ' ')
            return (board[a] == 'X') ? 1 : 2;
    }

    for (i = 0; i < 9; i++)
        if (board[i] == ' ')
            return 0;

    return 3; 
}

void playTTT() {
    int move, winner;

    resetBoard();
    printf("\n=== TIC TAC TOE ===\n");

    while (1) {
        printBoard();

        printf("Pilih posisi (1-9): ");
        scanf("%d", &move);

        move--;
        if (move < 0 || move > 8 || board[move] != ' ')
            continue;

        board[move] = 'X';

        if ((winner = checkWinner()))
            break;

        
        while (1) {
            int ai = rand() % 9;
            if (board[ai] == ' ') {
                board[ai] = 'O';
                break;
            }
        }

        if ((winner = checkWinner()))
            break;
    }

    printBoard();

    if (winner == 1) {
        printf("Kamu MENANG!\n");
        users[currentUser].wins++;
    } else if (winner == 2) {
        printf("Kamu KALAH!\n");
        users[currentUser].losses++;
    } else {
        printf("Seri!\n");
        users[currentUser].draws++;
    }

    saveUsers();
}


int fx, fy; 
int x, y;
int tailX[100], tailY[100];
int tailLen = 0;
int dir = 0;
int scoreSnake = 0;

void drawSnake() {
    int i, j, k;
    system("cls");

    for (i = 0; i < WIDTH+2; i++) printf("#");
    printf("\n");

    for (j = 0; j < HEIGHT; j++) {
        for (i = 0; i < WIDTH; i++) {

            if (i == 0) printf("#");

            if (i == x && j == y) printf("O");
            else if (i == fx && j == fy) printf("*");
            else {
                int printed = 0;
                for (k = 0; k < tailLen; k++) {
                    if (tailX[k] == i && tailY[k] == j) {
                        printf("o");
                        printed = 1;
                        break;
                    }
                }
                if (!printed) printf(" ");
            }

            if (i == WIDTH - 1) printf("#");
        }
        printf("\n");
    }

    for (i = 0; i < WIDTH+2; i++) printf("#");
    printf("\nScore: %d\n", scoreSnake);
}

void logicSnake() {
    int i;
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (i = 1; i < tailLen; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    if (dir == 1) x--;
    if (dir == 2) x++;
    if (dir == 3) y--;
    if (dir == 4) y++;

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) dir = 0;

    for (i = 0; i < tailLen; i++) {
        if (tailX[i] == x && tailY[i] == y)
            dir = 0;
    }

    if (x == fx && y == fy) {
        scoreSnake++;
        tailLen++;
        fx = rand() % WIDTH;
        fy = rand() % HEIGHT;
    }
}

void playSnake() {
    int running = 1;
    x = WIDTH/2;
    y = HEIGHT/2;
    fx = rand() % WIDTH;
    fy = rand() % HEIGHT;
    tailLen = 0;
    scoreSnake = 0;
    dir = 0;

    while (running) {
        drawSnake();

        if (kbhit()) {
            char c = getch();
            if (c == 'a') dir = 1;
            if (c == 'd') dir = 2;
            if (c == 'w') dir = 3;
            if (c == 's') dir = 4;
            if (c == 'x') running = 0;
        }

        logicSnake();
        Sleep(100);
    }

    printf("Game over! Score: %d\n", scoreSnake);

    users[currentUser].wins += scoreSnake;
    saveUsers();
}


int main() {
    int menu;
    srand(time(NULL));
    loadUsers();

  
    while (1) {
        printf("\n=== MENU UTAMA ===\n");
        printf("1. Login\n2. Register\n3. Keluar\nPilih: ");
        scanf("%d", &menu);

        if (menu == 1) {
            loginUser();
            if (currentUser != -1) break;
        }
        else if (menu == 2) {
            registerUser();
        }
        else return 0;
    }


    while (1) {
        printf("\n=== GAME MENU ===\n");
        printf("1. Tic Tac Toe\n");
        printf("2. Batu Gunting Kertas\n");
        printf("3. Snake Game\n");
        printf("4. Leaderboard\n");
        printf("5. Logout\n");
        printf("Pilih: ");
        scanf("%d", &menu);

        if (menu == 1) playTTT();
        else if (menu == 2) playRPS();
        else if (menu == 3) playSnake();
        else if (menu == 4) showLeaderboard();
        else if (menu == 5) break;
    }

    return 0;
}
