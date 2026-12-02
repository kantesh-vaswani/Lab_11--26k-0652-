#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int hour;
    int minute;
    float temperature;
} Reading;

static int toMinutes(int h, int m)
{
    return h * 60 + m;
}

int main(void)
{
    float highAlert, lowAlert;
    printf("Enter high alert threshold (C): ");
    scanf("%f", &highAlert);
    printf("Enter low alert threshold (C): ");
    scanf("%f", &lowAlert);

    int count = 0;
    Reading *readings = (Reading *)malloc(sizeof(Reading));
    if (!readings)
        return 1;

    int choice;
    do
    {
        printf("\n1. Append Reading  2. Delete Reading  3. Summary Report  4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            Reading r;
            printf("Enter time (HH MM): ");
            scanf("%d %d", &r.hour, &r.minute);
            if (r.hour < 0 || r.hour > 23 || r.minute < 0 || r.minute > 59)
            {
                printf("Invalid time values!\n");
                continue;
            }
            if (count > 0)
            {
                int prevMin = toMinutes(readings[count - 1].hour, readings[count - 1].minute);
                int curMin = toMinutes(r.hour, r.minute);
                if (curMin < prevMin)
                {
                    printf("Rejected: time is earlier than previous reading (%02d:%02d).\n",
                           readings[count - 1].hour, readings[count - 1].minute);
                    continue;
                }
            }
            printf("Enter temperature (C): ");
            scanf("%f", &r.temperature);

            Reading *grown = (Reading *)realloc(readings, (size_t)(count + 1) * sizeof(Reading));
            if (!grown)
                break;
            readings = grown;
            readings[count++] = r;
        }
        else if (choice == 2 && count > 0)
        {
            int idx;
            printf("Enter reading index to delete (1 to %d): ", count);
            scanf("%d", &idx);
            if (idx >= 1 && idx <= count)
            {
                for (int i = idx - 1; i < count - 1; i++)
                {
                    readings[i] = readings[i + 1];
                }
                count--;
                if (count > 0)
                {
                    Reading *shrunk = (Reading *)realloc(readings, (size_t)count * sizeof(Reading));
                    if (shrunk)
                        readings = shrunk;
                }
                printf("Reading deleted.\n");
            }
            else
            {
                printf("Invalid index.\n");
            }
        }
        else if (choice == 3)
        {
            if (count == 0)
            {
                printf("No readings recorded.\n");
                continue;
            }
            float sum = 0.0f;
            float maxT = readings[0].temperature, minT = readings[0].temperature;
            int maxIdx = 0, minIdx = 0;
            int highCount = 0, lowCount = 0;
            int curStreak = 0, maxStreak = 0;

            for (int i = 0; i < count; i++)
            {
                float t = readings[i].temperature;
                sum += t;
                if (t > maxT)
                {
                    maxT = t;
                    maxIdx = i;
                }
                if (t < minT)
                {
                    minT = t;
                    minIdx = i;
                }
                if (t > highAlert)
                {
                    highCount++;
                    curStreak++;
                    if (curStreak > maxStreak)
                        maxStreak = curStreak;
                }
                else
                {
                    curStreak = 0;
                }
                if (t < lowAlert)
                    lowCount++;
            }

            printf("\n--- Daily Temperature Summary ---\n");
            for (int i = 0; i < count; i++)
            {
                printf("#%d  %02d:%02d  ->  %.2f C\n",
                       i + 1, readings[i].hour, readings[i].minute, readings[i].temperature);
            }
            printf("Highest: %.2f C at %02d:%02d\n", maxT, readings[maxIdx].hour, readings[maxIdx].minute);
            printf("Lowest : %.2f C at %02d:%02d\n", minT, readings[minIdx].hour, readings[minIdx].minute);
            printf("Average: %.2f C | Range: %.2f C\n", sum / count, maxT - minT);
            printf("High Alerts (> %.2f C): %d | Low Alerts (< %.2f C): %d\n",
                   highAlert, highCount, lowAlert, lowCount);
            printf("Longest Continuous High Alert Streak: %d readings\n", maxStreak);

            for (int i = 1; i < count; i++)
            {
                float diff = readings[i].temperature - readings[i - 1].temperature;
                if (diff < 0)
                    diff = -diff;
                if (diff > 5.0f)
                {
                    printf("Sudden change of %.2f C between %02d:%02d and %02d:%02d\n",
                           diff, readings[i - 1].hour, readings[i - 1].minute,
                           readings[i].hour, readings[i].minute);
                }
            }
        }
    } while (choice != 4);

    free(readings);
    return 0;
}