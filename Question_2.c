#include <stdio.h>

typedef struct
{
    char street[40];
    char city[30];
    char postalCode[10];
} Address;

typedef struct
{
    int hour;
    int minute;
    int second;
} TimeStamp;

struct PizzaOrder
{
    int orderID;
    char customerName[30];
    Address address;
    TimeStamp orderTime;
    TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    printf("\n====================================================================\n");
    printf("%-18s | %-22s | %-22s\n", "Field", "Order 1", "Order 2");
    printf("====================================================================\n");
    printf("%-18s | %-22d | %-22d\n", "Order ID", (*a).orderID, (*b).orderID);
    printf("%-18s | %-22s | %-22s\n", "Customer", (*a).customerName, (*b).customerName);
    printf("%-18s | %-22s | %-22s\n", "Street", (*a).address.street, (*b).address.street);
    printf("%-18s | %-22s | %-22s\n", "City", (*a).address.city, (*b).address.city);
    printf("%-18s | %-22s | %-22s\n", "Postal Code", (*a).address.postalCode, (*b).address.postalCode);
    printf("%-18s | %02d:%02d:%02d             | %02d:%02d:%02d\n",
           "Order Time",
           (*a).orderTime.hour, (*a).orderTime.minute, (*a).orderTime.second,
           (*b).orderTime.hour, (*b).orderTime.minute, (*b).orderTime.second);
    printf("%-18s | %02d:%02d:%02d             | %02d:%02d:%02d\n",
           "Delivery Time",
           (*a).deliveryTime.hour, (*a).deliveryTime.minute, (*a).deliveryTime.second,
           (*b).deliveryTime.hour, (*b).deliveryTime.minute, (*b).deliveryTime.second);
    printf("%-18s | %-22c | %-22c\n", "Pizza Size", (*a).pizzaSize, (*b).pizzaSize);
    printf("%-18s | %-22.2f | %-22.2f\n", "Price", (*a).price, (*b).price);
    printf("====================================================================\n");
}

int main(void)
{
    struct PizzaOrder orders[2];

    for (int i = 0; i < 2; i++)
    {
        printf("\nEnter Order %d ID: ", i + 1);
        scanf("%d", &orders[i].orderID);
        printf("Customer Name: ");
        scanf(" %29[^\n]", orders[i].customerName);
        printf("Street: ");
        scanf(" %39[^\n]", orders[i].address.street);
        printf("City: ");
        scanf(" %29[^\n]", orders[i].address.city);
        printf("Postal Code: ");
        scanf(" %9s", orders[i].address.postalCode);
        printf("Order Time (HH MM SS): ");
        scanf("%d %d %d", &orders[i].orderTime.hour,
              &orders[i].orderTime.minute,
              &orders[i].orderTime.second);
        printf("Pizza Size (S/M/L): ");
        scanf(" %c", &orders[i].pizzaSize);
        printf("Price: ");
        scanf("%f", &orders[i].price);
    }

    int cmpResult = 0;
    for (int i = 0; orders[0].address.city[i] != '\0' && orders[1].address.city[i] != '\0'; i++)
    {
        if (orders[0].address.city[i] < orders[1].address.city[i])
        {
            cmpResult = -1;
            break;
        }
        else if (orders[0].address.city[i] > orders[1].address.city[i])
        {
            cmpResult = 1;
            break;
        }
    }
    if (cmpResult == 0)
    {
        if (orders[0].address.city[0] != '\0' && orders[1].address.city[0] == '\0')
            cmpResult = 1;
        else if (orders[0].address.city[0] == '\0' && orders[1].address.city[0] != '\0')
            cmpResult = -1;
    }

    if (cmpResult < 0)
        printf("\n%s comes first alphabetically.\n", orders[0].address.city);
    else if (cmpResult > 0)
        printf("\n%s comes first alphabetically.\n", orders[1].address.city);
    else
        printf("\nBoth orders have the same city name.\n");

    for (int i = 0; i < 2; i++)
    {
        int idx = 0, valid = 1;
        while (orders[i].address.postalCode[idx] != '\0')
        {
            char ch = orders[i].address.postalCode[idx];
            if (ch < '0' || ch > '9')
            {
                valid = 0;
                break;
            }
            idx++;
        }
        if (!valid)
        {
            printf("Order %d postal code (%s): Invalid\n", i + 1, orders[i].address.postalCode);
        }
    }

    long sec0 = orders[0].orderTime.hour * 3600L + orders[0].orderTime.minute * 60L + orders[0].orderTime.second;
    long sec1 = orders[1].orderTime.hour * 3600L + orders[1].orderTime.minute * 60L + orders[1].orderTime.second;
    if (sec0 < sec1)
        printf("Order 1 (%s) was placed earlier.\n", orders[0].customerName);
    else if (sec1 < sec0)
        printf("Order 2 (%s) was placed earlier.\n", orders[1].customerName);
    else
        printf("Both orders were placed at the exact same time.\n");

    printf("\nBefore swap: Order 1 = %s, Order 2 = %s\n", orders[0].customerName, orders[1].customerName);
    swapOrders(&orders[0], &orders[1]);
    printf("After swap : Order 1 = %s, Order 2 = %s\n", orders[0].customerName, orders[1].customerName);

    int mins;
    do
    {
        printf("\nEnter minutes to add for delivery (1-120): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 120);

    for (int i = 0; i < 2; i++)
    {
        orders[i].deliveryTime.hour = orders[i].orderTime.hour;
        orders[i].deliveryTime.minute = orders[i].orderTime.minute + mins;
        orders[i].deliveryTime.second = orders[i].orderTime.second;

        if (orders[i].deliveryTime.minute >= 60)
        {
            orders[i].deliveryTime.minute -= 60;
            orders[i].deliveryTime.hour += 1;
        }
        if (orders[i].deliveryTime.minute >= 60)
        {
            orders[i].deliveryTime.minute -= 60;
            orders[i].deliveryTime.hour += 1;
        }
        if (orders[i].deliveryTime.hour >= 24)
        {
            orders[i].deliveryTime.hour = 0;
            printf("Order %d: Next day delivery\n", i + 1);
        }
    }

    printComparison(&orders[0], &orders[1]);

    float higher = orders[0].price;
    int higherIdx = 0;
    for (int i = 1; i < 2; i++)
    {
        if (orders[i].price > higher)
        {
            higher = orders[i].price;
            higherIdx = i;
        }
    }
    float diff = orders[0].price - orders[1].price;
    if (diff < 0)
        diff = -diff;
    printf("\nOrder %d (%s) has the higher price. Price difference: %.2f\n",
           higherIdx + 1, orders[higherIdx].customerName, diff);

    return 0;
}