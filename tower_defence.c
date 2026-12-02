#include <stdio.h>
#include <stdlib.h>

#define PATH_LEN 10
#define MAX_ENEMIES 5

int main()
{
    int choice, pos, wave = 1;             // Declares variables, game stats,
    int gold = 150, lives = 10, score = 0; // and arrays for towers and
    int towerType[PATH_LEN] = {0};         // advancing enemies.
    int enemyHP[MAX_ENEMIES], enemyPos[MAX_ENEMIES];
    int i, alive;

    do
    {
        printf("\n===== TOWER DEFENSE GAME =====\n");
        printf("Wave: %d | Gold: %d | Base Lives: %d | Score: %d\n",
               wave, gold, lives, score);
        printf("Map: ");
        for (i = 0; i < PATH_LEN; i++) // Renders the 10-tile defensive
        {                              // lane and placed towers.
            if (towerType[i] == 1)
                printf("[A] ");
            else if (towerType[i] == 2)
                printf("[C] ");
            else if (towerType[i] == 3)
                printf("[I] ");
            else
                printf("[.] ");
        }
        printf("-> [BASE]\n");
        printf("1. Build Archer Tower (Cost: 50, Dmg: 20)\n");
        printf("2. Build Cannon Tower (Cost: 80, Dmg: 35)\n"); // Displays the menu and
        printf("3. Build Ice Tower    (Cost: 60, Dmg: 15)\n"); // reads the user's choice.
        printf("4. Start Enemy Wave\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 3)     // Validates tile selection,
        {                                   // checks gold balance, and
            int cost = (choice == 1) ? 50 : // places the chosen tower.
                           (choice == 2) ? 80
                                         : 60;
            printf("Enter tile position (1 to %d): ", PATH_LEN);
            scanf("%d", &pos);

            if (pos < 1 || pos > PATH_LEN)
                printf("Invalid tile position!\n");
            else if (towerType[pos - 1] != 0)
                printf("Tile %d already has a tower!\n", pos);
            else if (gold < cost)
                printf("Insufficient gold! Need %d gold.\n", cost);
            else
            {
                towerType[pos - 1] = choice;
                gold -= cost;
                printf("Tower built at tile %d! Remaining Gold: %d\n", pos, gold);
            }
        }
        else if (choice == 4) // Simulates the enemy wave
        {                     // movement, tower attacks,
            printf("\n--- Starting Wave %d ---\n", wave);
            for (i = 0; i < MAX_ENEMIES; i++) // rewards, and base breaches.
            {
                enemyHP[i] = 40 + (wave * 15);
                enemyPos[i] = -i;
            }
            alive = MAX_ENEMIES;

            while (alive > 0 && lives > 0)
            {
                for (i = 0; i < MAX_ENEMIES; i++)
                {
                    if (enemyHP[i] > 0)
                    {
                        enemyPos[i]++;
                        int p = enemyPos[i];
                        if (p >= 0 && p < PATH_LEN && towerType[p] > 0)
                        {
                            int dmg = (towerType[p] == 1) ? 20 : (towerType[p] == 2) ? 35
                                                                                     : 15;
                            enemyHP[i] -= dmg;
                            if (enemyHP[i] <= 0)
                            {
                                gold += 25;
                                score += 100;
                                alive--;
                            }
                        }
                        else if (p >= PATH_LEN)
                        {
                            lives--;
                            enemyHP[i] = 0;
                            alive--;
                            printf("Alert! Enemy %d breached the base! Lives left: %d\n",
                                   i + 1, lives);
                        }
                    }
                }
            }

            if (lives <= 0)
            {
                printf("\nGAME OVER! Base destroyed on Wave %d. Final Score: %d\n",
                       wave, score);
                break;
            }
            else
            {
                printf("Wave %d Cleared! Bonus Gold: +40 | Score: %d\n", wave, score);
                gold += 40;
                wave++;
            }
        }
        else if (choice == 5)                                   // Displays thank you message
            printf("\nThank you for playing Tower Defense!\n"); // when exiting.
        else                                                    // Shows error message for
            printf("\nInvalid choice! Please try again.\n");    // invalid menu input.

    } while (choice != 5); // Repeats loop until Exit.

    return 0; // Ends the program.
}