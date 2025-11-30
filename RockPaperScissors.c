#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

char getRandomMove() {
    int r = rand() % 3;   // 0,1,2
    if (r == 0) return 'R';
    if (r == 1) return 'S';
    return 'P';           // r == 2
}

int main() {
    int winsNeeded;
    int playerWins = 0;
    int opponentWins = 0;
    char buffer[100];
    char playerMove, opponentMove;

    srand(time(NULL));    // seed random

    printf("Rock-scissor-paper! NOW!\n");
    printf("How many wins? ");
    scanf("%d", &winsNeeded);

    // kalau user masukin 0 atau negatif, anggap 1
    if (winsNeeded <= 0) {
        winsNeeded = 1;
    }

    while (playerWins < winsNeeded && opponentWins < winsNeeded) {
        printf("Your turn: ");
        scanf("%s", buffer);          // baca string (bisa R / S / P / kata aneh)
        playerMove = toupper(buffer[0]);  // ambil karakter pertama, jadikan huruf besar

        // cek input valid
        if (playerMove != 'R' && playerMove != 'S' && playerMove != 'P') {
            printf("Oops! Wrong input!\n");
            continue;   // ulangi ronde ini
        }

        opponentMove = getRandomMove();
        printf("Your opponent drew %c\n", opponentMove);

        // cek hasil ronde
        if (playerMove == opponentMove) {
            // draw, skor tidak berubah
        } else if ((playerMove == 'R' && opponentMove == 'S') ||
                   (playerMove == 'S' && opponentMove == 'P') ||
                   (playerMove == 'P' && opponentMove == 'R')) {
            playerWins++;
        } else {
            opponentWins++;
        }

        printf("You %d-%d Opponent\n", playerWins, opponentWins);
    }

    if (playerWins == winsNeeded) {
        printf("You win!\n");
    } else {
        printf("You lose!\n");
    }

    return 0;
}
