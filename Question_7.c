#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int day;
    int month;
    int year;
} Date;

typedef struct
{
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

static int isLeapYear(int y)
{
    return ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0));
}

static int daysInMonth(int m, int y)
{
    int mdays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeapYear(y))
        return 29;
    return mdays[m - 1];
}

void calculateDueDate(Checkout *c)
{
    c->dueDate = c->checkoutTime;
    int remaining = c->returnDueDays;
    while (remaining > 0)
    {
        int dim = daysInMonth(c->dueDate.month, c->dueDate.year);
        c->dueDate.day++;
        if (c->dueDate.day > dim)
        {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12)
            {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
        remaining--;
    }
}

static long dateToDays(Date d)
{
    long days = 0;
    for (int y = 1; y < d.year; y++)
    {
        days += isLeapYear(y) ? 366L : 365L;
    }
    for (int m = 1; m < d.month; m++)
    {
        days += daysInMonth(m, d.year);
    }
    days += d.day;
    return days;
}

int main(void)
{
    int count = 0;
    Checkout *list = (Checkout *)malloc(sizeof(Checkout));
    if (!list)
        return 1;

    int choice;
    do
    {
        printf("\n1. Add Checkout  2. Return Book  3. Overdue & Fines  4. Member Counts  5. Table  6. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            Checkout c;
            printf("Member ID: ");
            scanf(" %9s", c.memberID);

            int memberBooks = 0;
            for (int i = 0; i < count; i++)
            {
                if (strcmp(list[i].memberID, c.memberID) == 0)
                    memberBooks++;
            }
            if (memberBooks >= 3)
            {
                printf("Error: Member %s already has %d books checked out (max 3).\n",
                       c.memberID, memberBooks);
                continue;
            }

            printf("Book Title: ");
            scanf(" %59[^\n]", c.bookTitle);
            printf("Checkout Date (DD MM YYYY): ");
            scanf("%d %d %d", &c.checkoutTime.day, &c.checkoutTime.month, &c.checkoutTime.year);
            printf("Return Period (days): ");
            scanf("%d", &c.returnDueDays);
            calculateDueDate(&c);

            Checkout *grown = (Checkout *)realloc(list, (size_t)(count + 1) * sizeof(Checkout));
            if (!grown)
                break;
            list = grown;
            list[count++] = c;
            printf("Checked out! Due Date: %02d/%02d/%04d\n", c.dueDate.day, c.dueDate.month, c.dueDate.year);
        }
        else if (choice == 2 && count > 0)
        {
            char title[60];
            printf("Enter book title to return: ");
            scanf(" %59[^\n]", title);
            int found = -1;
            for (int i = 0; i < count; i++)
            {
                if (strcmp(list[i].bookTitle, title) == 0)
                {
                    found = i;
                    break;
                }
            }
            if (found != -1)
            {
                for (int i = found; i < count - 1; i++)
                    list[i] = list[i + 1];
                count--;
                if (count > 0)
                {
                    Checkout *shrunk = (Checkout *)realloc(list, (size_t)count * sizeof(Checkout));
                    if (shrunk)
                        list = shrunk;
                }
                printf("Book returned and record removed.\n");
            }
            else
            {
                printf("Checkout record not found.\n");
            }
        }
        else if (choice == 3)
        {
            Date today;
            printf("Enter today's date (DD MM YYYY): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            long todayDays = dateToDays(today);
            for (int i = 0; i < count; i++)
            {
                long dueDays = dateToDays(list[i].dueDate);
                if (todayDays > dueDays)
                {
                    long lateDays = todayDays - dueDays;
                    printf("OVERDUE: '%s' (Member %s) - %ld days late | Fine: Rs. %ld\n",
                           list[i].bookTitle, list[i].memberID, lateDays, lateDays * 20L);
                }
            }
        }
        else if (choice == 4)
        {
            for (int i = 0; i < count; i++)
            {
                int alreadyPrinted = 0;
                for (int k = 0; k < i; k++)
                {
                    if (strcmp(list[k].memberID, list[i].memberID) == 0)
                    {
                        alreadyPrinted = 1;
                        break;
                    }
                }
                if (!alreadyPrinted)
                {
                    int cnt = 0;
                    for (int j = 0; j < count; j++)
                    {
                        if (strcmp(list[j].memberID, list[i].memberID) == 0)
                            cnt++;
                    }
                    printf("Member %-10s : %d book(s)\n", list[i].memberID, cnt);
                }
            }
        }
        else if (choice == 5)
        {
            printf("\n%-30s | %-10s | %-10s | %-10s\n",
                   "Book Title", "Member ID", "Checked Out", "Due Date");
            printf("--------------------------------------------------------------------\n");
            for (int i = 0; i < count; i++)
            {
                printf("%-30s | %-10s | %02d/%02d/%04d | %02d/%02d/%04d\n",
                       list[i].bookTitle, list[i].memberID,
                       list[i].checkoutTime.day, list[i].checkoutTime.month, list[i].checkoutTime.year,
                       list[i].dueDate.day, list[i].dueDate.month, list[i].dueDate.year);
            }
        }
    } while (choice != 6);

    free(list);
    return 0;
}