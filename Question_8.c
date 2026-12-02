#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

static float rateFor(char carType, char unit)
{
    if (carType == 'E')
        return (unit == 'D') ? 8000.0f : 500.0f;
    if (carType == 'S')
        return (unit == 'D') ? 12000.0f : 800.0f;
    return (unit == 'D') ? 20000.0f : 1500.0f; /* 'L' */
}

static int durationInHours(int dur, char unit)
{
    return (unit == 'D') ? dur * 24 : dur;
}

int main(void)
{
    int econAvail = 5, sedanAvail = 4, luxAvail = 3;
    int count = 0;
    Rental *rentals = NULL;

    char more = 'y';
    while (more == 'y' || more == 'Y')
    {
        Rental r;
        printf("\nCustomer Name: ");
        scanf(" %49[^\n]", r.customerName);
        printf("Car Type (E=Economy, S=Sedan, L=Luxury): ");
        scanf(" %c", &r.carType);
        if (r.carType >= 'a' && r.carType <= 'z')
            r.carType = (char)(r.carType - ('a' - 'A'));

        if (r.carType == 'E' && econAvail <= 0)
        {
            printf("No Economy cars available!\n");
        }
        else if (r.carType == 'S' && sedanAvail <= 0)
        {
            printf("No Sedan cars available!\n");
        }
        else if (r.carType == 'L' && luxAvail <= 0)
        {
            printf("No Luxury cars available!\n");
        }
        else
        {
            if (r.carType == 'E')
                econAvail--;
            else if (r.carType == 'S')
                sedanAvail--;
            else
                luxAvail--;

            printf("Duration: ");
            scanf("%d", &r.duration);
            printf("Unit (H=hours, D=days): ");
            scanf(" %c", &r.unit);
            if (r.unit >= 'a' && r.unit <= 'z')
                r.unit = (char)(r.unit - ('a' - 'A'));

            float baseRate = rateFor(r.carType, r.unit);
            float subtotal = baseRate * r.duration;
            int hours = durationInHours(r.duration, r.unit);

            float discountRate = 0.0f;
            if (hours > 7 * 24)
                discountRate = 0.10f;
            else if (hours > 3 * 24)
                discountRate = 0.05f;

            float afterDiscount = subtotal * (1.0f - discountRate);
            float tax = afterDiscount * 0.16f;
            r.totalCost = afterDiscount + tax;

            Rental *grown = (Rental *)realloc(rentals, (size_t)(count + 1) * sizeof(Rental));
            if (!grown)
                break;
            rentals = grown;
            rentals[count++] = r;

            printf("Invoice -> %s | %d %c (%d hrs) | Base: %.2f | Disc: %.0f%% | Tax(16%%): %.2f | Total: Rs. %.2f\n",
                   r.customerName, r.duration, r.unit, hours, subtotal, discountRate * 100.0f, tax, r.totalCost);
        }

        printf("Record another rental? (y/n): ");
        scanf(" %c", &more);
    }

    int totalHours = 0, maxHours = -1, maxIdx = 0;
    float totalRev = 0.0f, revE = 0.0f, revS = 0.0f, revL = 0.0f;

    Rental *p = rentals;
    for (int i = 0; i < count; i++)
    {
        int h = durationInHours((p + i)->duration, (p + i)->unit);
        totalHours += h;
        if (h > maxHours)
        {
            maxHours = h;
            maxIdx = i;
        }
        totalRev += (p + i)->totalCost;
        if ((p + i)->carType == 'E')
            revE += (p + i)->totalCost;
        else if ((p + i)->carType == 'S')
            revS += (p + i)->totalCost;
        else
            revL += (p + i)->totalCost;
    }

    if (count > 0)
    {
        printf("\n--- End of Day Summary ---\n");
        printf("Total Rental Time: %d hours | Average Duration: %.2f hours\n",
               totalHours, (float)totalHours / count);
        printf("Highest Duration: %d hours by %s\n", maxHours, rentals[maxIdx].customerName);
        printf("Total Revenue: Rs. %.2f (Economy: %.2f, Sedan: %.2f, Luxury: %.2f)\n",
               totalRev, revE, revS, revL);
    }

    free(rentals);
    return 0;
}