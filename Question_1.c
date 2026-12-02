#include <stdio.h>

struct LoyaltyCard
{
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
};

void printCard(struct LoyaltyCard c)
{
    printf("============================\n");
    printf("  BREW HAVEN LOYALTY CARD \n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(struct LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main()
{
    struct LoyaltyCard c[2];
    for (int i = 0; i < 2; i++)
    {
        printf("Enter Customer %d name: ", i + 1);
        scanf("%s", c[i].customerName);
        printf("Enter Customer %d card number: ", i + 1);
        scanf("%d", &c[i].cardNumber);
        printf("Enter no. of cups bought by customer %d : ", i + 1);
        scanf("%d", &c[i].cupsBought);
        printf("Enter total money spent by customer %d : ", i + 1);
        scanf("%f", &c[i].totalSpent);
    }

    if (c[0].cupsBought > c[1].cupsBought)
    {
        printf("Customer 1 has bought more cups.\n");
    }
    else if (c[1].cupsBought > c[0].cupsBought)
    {
        printf("Customer 2 has bought more cups.\n");
    }
    else
    {
        printf("Both customers bought the same number of cups.\n");
    }

    printCard(c[0]);
    printCard(c[1]);
    float avgSpent[2] = {0.0f};
    for (int i = 0; i < 2; i++)
    {

        if (c[i].cupsBought > 0)
        {
            avgSpent[i] = (float)c[i].totalSpent / c[i].cupsBought;
        }
        else
        {
            avgSpent[i] = 0.0f;
        }
        printf("Average money spent by customer %d is %.2f\n", i + 1, avgSpent[i]);
    }

    for (int i = 0; i < 2; i++)
    {
        int tierCode;
        if (c[i].cupsBought < 10)
            tierCode = 1;
        else if (c[i].cupsBought <= 24)
            tierCode = 2;
        else if (c[i].cupsBought <= 49)
            tierCode = 3;
        else
            tierCode = 4;

        switch (tierCode)
        {
        case 1:
            printf("Tier for customer %d : Bronze.\n", i + 1);
            break;
        case 2:
            printf("Tier for customer %d : Silver.\n", i + 1);
            break;
        case 3:
            printf("Tier for customer %d : Gold.\n", i + 1);
            break;
        case 4:
            printf("Tier for customer %d : Platinum.\n", i + 1);
            break;
        }
    }

    for (int i = 0; i < 2; i++)
    {
        int bonuscups = 0;
        int temp = c[i].cupsBought;
        while (temp >= 10)
        {
            bonuscups++;
            temp -= 10;
        }
        addCups(&c[i], bonuscups, avgSpent[i]);
        printf("Bonus Cups for customer %d: %d\n", i + 1, bonuscups);
    }

    printCard(c[0]);
    printCard(c[1]);

    return 0;
}