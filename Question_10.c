#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int month;
    int year;
} Date;

typedef struct
{
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

static char toLowerMed(char c)
{
    if (c >= 'A' && c <= 'Z')
        return (char)(c + ('a' - 'A'));
    return c;
}

static int medNameEqIgnoreCase(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (toLowerMed(a[i]) != toLowerMed(b[i]))
            return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

int main(void)
{
    int count = 0;
    Medicine *inv = (Medicine *)malloc(sizeof(Medicine));
    if (!inv)
        return 1;

    int choice;
    do
    {
        printf("\n1. Add  2. Remove  3. Sell  4. Restock  5. Alerts & Expiry  6. Highest Value & Search  7. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            Medicine m;
            printf("Medicine Name: ");
            scanf(" %39[^\n]", m.medicineName);
            int dup = 0;
            for (int i = 0; i < count; i++)
            {
                if (medNameEqIgnoreCase(inv[i].medicineName, m.medicineName))
                {
                    dup = 1;
                    break;
                }
            }
            if (dup)
            {
                printf("Duplicate medicine name rejected!\n");
                continue;
            }
            printf("Quantity Available: ");
            scanf("%d", &m.quantityAvailable);
            printf("Unit Price: ");
            scanf("%f", &m.unitPrice);
            printf("Reorder Level: ");
            scanf("%d", &m.reorderLevel);
            printf("Expiry (MM YYYY): ");
            scanf("%d %d", &m.expiry.month, &m.expiry.year);

            Medicine *grown = (Medicine *)realloc(inv, (size_t)(count + 1) * sizeof(Medicine));
            if (!grown)
                break;
            inv = grown;
            inv[count++] = m;
        }
        else if (choice == 2 && count > 0)
        {
            char name[40];
            printf("Medicine Name to remove: ");
            scanf(" %39[^\n]", name);
            int found = -1;
            for (int i = 0; i < count; i++)
            {
                if (medNameEqIgnoreCase(inv[i].medicineName, name))
                {
                    found = i;
                    break;
                }
            }
            if (found != -1)
            {
                for (int i = found; i < count - 1; i++)
                    inv[i] = inv[i + 1];
                count--;
                if (count > 0)
                {
                    Medicine *shrunk = (Medicine *)realloc(inv, (size_t)count * sizeof(Medicine));
                    if (shrunk)
                        inv = shrunk;
                }
                printf("Medicine removed.\n");
            }
            else
            {
                printf("Not found.\n");
            }
        }
        else if (choice == 3)
        {
            char name[40];
            int qty;
            printf("Medicine Name and Quantity to sell: ");
            scanf(" %39[^\n] %d", name, &qty);
            int found = 0;
            for (int i = 0; i < count; i++)
            {
                if (medNameEqIgnoreCase(inv[i].medicineName, name))
                {
                    found = 1;
                    if (qty <= 0 || qty > inv[i].quantityAvailable)
                    {
                        printf("Rejected: insufficient stock (%d available).\n", inv[i].quantityAvailable);
                    }
                    else
                    {
                        inv[i].quantityAvailable -= qty;
                        printf("Sold %d units. Bill Amount: Rs. %.2f\n", qty, qty * inv[i].unitPrice);
                    }
                    break;
                }
            }
            if (!found)
                printf("Medicine not found.\n");
        }
        else if (choice == 4)
        {
            char name[40];
            int qty;
            printf("Medicine Name and Quantity to restock: ");
            scanf(" %39[^\n] %d", name, &qty);
            for (int i = 0; i < count; i++)
            {
                if (medNameEqIgnoreCase(inv[i].medicineName, name))
                {
                    if (qty > 0)
                        inv[i].quantityAvailable += qty;
                    printf("Updated stock for %s: %d units.\n", inv[i].medicineName, inv[i].quantityAvailable);
                    break;
                }
            }
        }
        else if (choice == 5)
        {
            int curM, curY;
            float totalVal = 0.0f;
            printf("Enter current month and year (MM YYYY): ");
            scanf("%d %d", &curM, &curY);
            int curYM = curY * 12 + curM;

            for (int i = 0; i < count; i++)
            {
                totalVal += inv[i].quantityAvailable * inv[i].unitPrice;
                if (inv[i].quantityAvailable < inv[i].reorderLevel)
                {
                    printf("LOW STOCK: %s (%d left, reorder at %d)\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].reorderLevel);
                }
                int expYM = inv[i].expiry.year * 12 + inv[i].expiry.month;
                if (expYM < curYM)
                {
                    printf("EXPIRED: %s (%02d/%04d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
                else if (expYM <= curYM + 3)
                {
                    printf("EXPIRING SOON (<=3 mos): %s (%02d/%04d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
            }
            printf("Total Inventory Value: Rs. %.2f\n", totalVal);
        }
        else if (choice == 6 && count > 0)
        {
            int bestIdx = 0;
            float bestVal = inv[0].quantityAvailable * inv[0].unitPrice;
            for (int i = 1; i < count; i++)
            {
                float v = inv[i].quantityAvailable * inv[i].unitPrice;
                if (v > bestVal)
                {
                    bestVal = v;
                    bestIdx = i;
                }
            }
            printf("Highest Stock Value: %s (Rs. %.2f)\n", inv[bestIdx].medicineName, bestVal);

            char query[40];
            printf("Enter medicine name to search: ");
            scanf(" %39[^\n]", query);
            for (int i = 0; i < count; i++)
            {
                if (medNameEqIgnoreCase(inv[i].medicineName, query))
                {
                    printf("Name: %s | Qty: %d | Price: %.2f | Reorder: %d | Exp: %02d/%04d\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
                           inv[i].reorderLevel, inv[i].expiry.month, inv[i].expiry.year);
                }
            }
        }
    } while (choice != 7);

    printf("\n--- Final Complete Inventory ---\n");
    for (int i = 0; i < count; i++)
    {
        printf("%-25s | Qty: %-4d | Price: %-7.2f | Exp: %02d/%04d\n",
               inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
               inv[i].expiry.month, inv[i].expiry.year);
    }

    free(inv);
    return 0;
}