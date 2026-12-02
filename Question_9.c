#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int main(void)
{
    int maxCapacity, count;
    printf("Enter venue maximum safe capacity: ");
    scanf("%d", &maxCapacity);
    printf("Enter initial number of gates: ");
    scanf("%d", &count);

    Gate *gates = (Gate *)malloc((size_t)count * sizeof(Gate));
    if (!gates)
        return 1;

    for (int i = 0; i < count; i++)
    {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    int choice;
    do
    {
        int totalEntries = 0, totalExits = 0;
        for (int i = 0; i < count; i++)
        {
            totalEntries += gates[i].entries;
            totalExits += gates[i].exits;
        }
        int inside = totalEntries - totalExits;

        printf("\nInside: %d / %d | 1. Add Gate  2. Record Entry  3. Record Exit  4. Close Gate  5. Report  6. Exit\nChoice: ",
               inside, maxCapacity);
        scanf("%d", &choice);

        if (choice == 1)
        {
            Gate *grown = (Gate *)realloc(gates, (size_t)(count + 1) * sizeof(Gate));
            if (!grown)
                break;
            gates = grown;
            gates[count].gateID = count + 1;
            gates[count].entries = 0;
            gates[count].exits = 0;
            gates[count].isOpen = 1;
            count++;
        }
        else if (choice == 2)
        {
            int gid, nEnter;
            printf("Gate ID and number entering: ");
            scanf("%d %d", &gid, &nEnter);
            if (gid >= 1 && gid <= count && nEnter > 0)
            {
                if (!gates[gid - 1].isOpen)
                {
                    printf("Gate %d is closed and cannot record entries.\n", gid);
                }
                else if (inside + nEnter > maxCapacity)
                {
                    printf("Rejected: exceeds maximum capacity (%d)!\n", maxCapacity);
                }
                else
                {
                    gates[gid - 1].entries += nEnter;
                    inside += nEnter;
                    if (inside * 10 >= maxCapacity * 9)
                    {
                        printf("WARNING: Venue has reached at least 90%% of capacity!\n");
                    }
                }
            }
        }
        else if (choice == 3)
        {
            int gid, nExit;
            printf("Gate ID and number exiting: ");
            scanf("%d %d", &gid, &nExit);
            if (gid >= 1 && gid <= count && nExit > 0)
            {
                if (gates[gid - 1].exits + nExit > inside)
                {
                    printf("Rejected: gate exits cannot exceed people currently inside (%d)!\n", inside);
                }
                else
                {
                    gates[gid - 1].exits += nExit;
                }
            }
        }
        else if (choice == 4)
        {
            int gid;
            printf("Enter Gate ID to close: ");
            scanf("%d", &gid);
            if (gid >= 1 && gid <= count)
            {
                gates[gid - 1].isOpen = 0;
                printf("Gate %d closed.\n", gid);
            }
        }
        else if (choice == 5)
        {
            Gate *sorted = (Gate *)malloc((size_t)count * sizeof(Gate));
            for (int i = 0; i < count; i++)
                sorted[i] = gates[i];
            for (int i = 0; i < count - 1; i++)
            {
                for (int j = 0; j < count - i - 1; j++)
                {
                    if (sorted[j].entries < sorted[j + 1].entries)
                    {
                        Gate t = sorted[j];
                        sorted[j] = sorted[j + 1];
                        sorted[j + 1] = t;
                    }
                }
            }
            printf("\nTotal Attendees (Entries): %d | Currently Inside: %d\n", totalEntries, inside);
            if (count > 0)
            {
                printf("Highest Attendance Gate: Gate %d (%d entries)\n", sorted[0].gateID, sorted[0].entries);
            }
            for (int i = 0; i < count; i++)
            {
                float share = (totalEntries > 0) ? (sorted[i].entries * 100.0f / totalEntries) : 0.0f;
                printf("Gate %d [%s] -> Entries: %d, Exits: %d, Share: %.1f%%\n",
                       sorted[i].gateID, sorted[i].isOpen ? "OPEN" : "CLOSED",
                       sorted[i].entries, sorted[i].exits, share);
            }
            free(sorted);
        }
    } while (choice != 6);

    free(gates);
    return 0;
}