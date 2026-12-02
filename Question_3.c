#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

static char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + ('a' - 'A'));
    return c;
}

static int equalsIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toLowerChar(a[i]) != toLowerChar(b[i])) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void printRoster(Character *arr, int n) {
    printf("\n%-20s | %-5s | %-4s | %-3s | %-3s | %-3s | %-11s\n",
           "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-20s | %-5c | %-4d | %-3d | %-3d | %-3d | %-11.2f\n",
               arr[i].name, arr[i].classType, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    printf("\n+----------------------------------+\n");
    printf("| CHARACTER STAT CARD              |\n");
    printf("+----------------------------------+\n");
    printf("| Name       : %-19s |\n", c->name);
    printf("| Class      : %-19c |\n", c->classType);
    printf("| Health     : %-19d |\n", c->health);
    printf("| Attack     : %-19d |\n", c->attack);
    printf("| Defense    : %-19d |\n", c->defense);
    printf("| Speed      : %-19d |\n", c->speed);
    printf("| Power Score: %-19.2f |\n", c->powerScore);
    printf("+----------------------------------+\n");
}

int main(void) {
    int n;
    printf("Enter number of characters: ");
    scanf("%d", &n);
    if (n <= 0) return 0;

    Character *roster = (Character *)malloc((size_t)n * sizeof(Character));
    if (!roster) return 1;

    for (int i = 0; i < n; i++) {
        int duplicate;
        do {
            duplicate = 0;
            printf("\nEnter character %d name: ", i + 1);
            scanf(" %29[^\n]", roster[i].name);
            for (int j = 0; j < i; j++) {
                if (equalsIgnoreCase(roster[i].name, roster[j].name)) {
                    printf("Duplicate name! Enter a unique name.\n");
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate);

        printf("Enter class (W/M/A): ");
        scanf(" %c", &roster[i].classType);
    }

    for (int i = 0; i < n; i++) {
        printf("\nValidating stats for %s:\n", roster[i].name);
        while (1) {
            printf("Health (100-1000): ");
            scanf("%d", &roster[i].health);
            if (roster[i].health >= 100 && roster[i].health <= 1000) break;
        }
        while (1) {
            printf("Attack (10-100): ");
            scanf("%d", &roster[i].attack);
            if (roster[i].attack >= 10 && roster[i].attack <= 100) break;
        }
        while (1) {
            printf("Defense (10-100): ");
            scanf("%d", &roster[i].defense);
            if (roster[i].defense >= 10 && roster[i].defense <= 100) break;
        }
        while (1) {
            printf("Speed (10-100): ");
            scanf("%d", &roster[i].speed);
            if (roster[i].speed >= 10 && roster[i].speed <= 100) break;
        }
    }

    for (int i = 0; i < n; i++) {
        roster[i].powerScore = (roster[i].health * 0.3f) +
                               (roster[i].attack * 0.3f) +
                               (roster[i].defense * 0.2f) +
                               (roster[i].speed * 0.2f);
    }

    int idx = 0, bestIdx = 0;
    while (idx < n) {
        if (roster[idx].powerScore > roster[bestIdx].powerScore) {
            bestIdx = idx;
        }
        idx++;
    }
    printf("\nHighest Power Score: %s (%.2f)\n", roster[bestIdx].name, roster[bestIdx].powerScore);

    int warriors = 0, mages = 0, archers = 0;
    for (int i = 0; i < n; i++) {
        if (roster[i].classType == 'W' || roster[i].classType == 'w') warriors++;
        else if (roster[i].classType == 'M' || roster[i].classType == 'm') mages++;
        else if (roster[i].classType == 'A' || roster[i].classType == 'a') archers++;
    }
    printf("Class Counts -> Warriors: %d, Mages: %d, Archers: %d\n", warriors, mages, archers);

    for (int i = 0; i < n; i++) {
        if (roster[i].powerScore > 700.0f && roster[i].attack > 80) {
            printf("WARNING: %s is overpowered (Score: %.2f, ATK: %d)!\n",
                   roster[i].name, roster[i].powerScore, roster[i].attack);
        }
    }

    printRoster(roster, n);
    printCharacterCard(&roster[bestIdx]);

    free(roster);
    return 0;
}