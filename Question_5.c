#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

static char toLowerCh(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + ('a' - 'A'));
    return c;
}

static int strEqIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toLowerCh(a[i]) != toLowerCh(b[i])) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

static int strCmpIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        char ca = toLowerCh(a[i]), cb = toLowerCh(b[i]);
        if (ca != cb) return (ca < cb) ? -1 : 1;
        i++;
    }
    if (a[i] == '\0' && b[i] == '\0') return 0;
    return (a[i] == '\0') ? -1 : 1;
}

int isValidRoll(const char *roll) {
    int len = 0;
    while (roll[len] != '\0') {
        char ch = roll[len];
        int isAlpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int isDigit = (ch >= '0' && ch <= '9');
        if (!isAlpha && !isDigit) return 0;
        len++;
    }
    return (len >= 6 && len <= 12);
}

void assignSeats(Seat *seats, int count, int hallCap) {
    if (hallCap <= 0) return;
    for (int i = 0; i < count; i++) {
        seats[i].hallNumber = (i / hallCap) + 1;
        int seatInHall = (i % hallCap) + 1;
        snprintf(seats[i].seatNumber, sizeof(seats[i].seatNumber),
                 "H%d-S%02d", seats[i].hallNumber, seatInHall);
    }
}

void sortByRoll(Seat *seats, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strCmpIgnoreCase(seats[j].rollNumber, seats[j + 1].rollNumber) > 0) {
                Seat tmp = seats[j];
                seats[j] = seats[j + 1];
                seats[j + 1] = tmp;
            }
        }
    }
}

int main(void) {
    int hallCap, count = 0;
    printf("Enter hall capacity: ");
    scanf("%d", &hallCap);

    Seat *seats = (Seat *)malloc(sizeof(Seat));
    if (!seats) return 1;

    int choice;
    do {
        printf("\n1. Add Student  2. Remove Student  3. Search Roll  4. Display By Hall  5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char nameBuf[100], rollBuf[20];
            printf("Student Name: ");
            scanf(" %99[^\n]", nameBuf);
            printf("Roll Number (6-12 alphanumeric): ");
            scanf(" %19s", rollBuf);

            if (!isValidRoll(rollBuf)) {
                printf("Invalid roll number!\n");
                continue;
            }
            int dup = 0;
            for (int i = 0; i < count; i++) {
                if (strEqIgnoreCase(seats[i].rollNumber, rollBuf)) {
                    dup = 1;
                    break;
                }
            }
            if (dup) {
                printf("Duplicate roll number rejected!\n");
                continue;
            }

            Seat *grown = (Seat *)realloc(seats, (size_t)(count + 1) * sizeof(Seat));
            if (!grown) break;
            seats = grown;

            seats[count].studentName = (char *)malloc(strlen(nameBuf) + 1);
            strcpy(seats[count].studentName, nameBuf);
            strcpy(seats[count].rollNumber, rollBuf);
            count++;

            sortByRoll(seats, count);
            assignSeats(seats, count, hallCap);
        } else if (choice == 2 && count > 0) {
            char targetRoll[20];
            printf("Enter roll number to remove: ");
            scanf(" %19s", targetRoll);
            int found = -1;
            for (int i = 0; i < count; i++) {
                if (strEqIgnoreCase(seats[i].rollNumber, targetRoll)) {
                    found = i;
                    break;
                }
            }
            if (found != -1) {
                free(seats[found].studentName);
                for (int i = found; i < count - 1; i++) {
                    seats[i] = seats[i + 1];
                }
                count--;
                if (count > 0) {
                    Seat *shrunk = (Seat *)realloc(seats, (size_t)count * sizeof(Seat));
                    if (shrunk) seats = shrunk;
                } else {
                    free(seats);
                    seats = (Seat *)malloc(sizeof(Seat));
                }
                assignSeats(seats, count, hallCap);
                printf("Student removed and seats reassigned.\n");
            } else {
                printf("Roll number not found.\n");
            }
        } else if (choice == 3) {
            char targetRoll[20];
            printf("Enter roll number to search: ");
            scanf(" %19s", targetRoll);
            int found = 0;
            for (int i = 0; i < count; i++) {
                if (strEqIgnoreCase(seats[i].rollNumber, targetRoll)) {
                    printf("Found: %s | Roll: %s | Seat: %s (Hall %d)\n",
                           seats[i].studentName, seats[i].rollNumber,
                           seats[i].seatNumber, seats[i].hallNumber);
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Student not found.\n");
        } else if (choice == 4) {
            int totalHalls = (count == 0) ? 0 : ((count - 1) / hallCap) + 1;
            for (int h = 1; h <= totalHalls; h++) {
                printf("\n--- Hall %d ---\n", h);
                for (int i = 0; i < count; i++) {
                    if (seats[i].hallNumber == h) {
                        printf("Seat %-7s | Roll: %-12s | Name: %s\n",
                               seats[i].seatNumber, seats[i].rollNumber, seats[i].studentName);
                    }
                }
            }
        }
    } while (choice != 5);

    for (int i = 0; i < count; i++) {
        free(seats[i].studentName);
    }
    free(seats);
    return 0;
}