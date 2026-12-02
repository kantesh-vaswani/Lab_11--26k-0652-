#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Invalid level %d. Must be between 0 and 5.\n", newLevel);
        return;
    }
    if (!d->isOn) {
        printf("Device '%s' is OFF. Turn it ON first before setting level.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (!d->isOn) return 0.0f;
    return d->powerRating * hours * (d->level / 5.0f);
}

void updateHours(Device *d, float hours) {
    if (d->isOn && hours > 0.0f) {
        d->hoursUsed += hours;
    }
}

void printDeviceStatus(Device *d) {
    const char *typeName = (d->deviceType == 'L') ? "Light" :
                           (d->deviceType == 'F') ? "Fan" : "AC";
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n",
           d->deviceName, typeName, d->isOn ? "ON" : "OFF",
           d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    for (int i = 0; i < n; i++) {
        Device *p = devices + i;
        p->isOn = 0;
        p->level = 0;
    }
}

int main(void) {
    int n;
    printf("Enter number of smart devices: ");
    scanf("%d", &n);
    if (n <= 0) return 0;

    Device *devices = (Device *)malloc((size_t)n * sizeof(Device));
    if (!devices) return 1;

    for (int i = 0; i < n; i++) {
        printf("\nDevice %d Name: ", i + 1);
        scanf(" %29[^\n]", devices[i].deviceName);
        printf("Type (L=Light, F=Fan, C=AC): ");
        scanf(" %c", &devices[i].deviceType);
        printf("Power Rating (Watts): ");
        scanf("%f", &devices[i].powerRating);
        printf("Initial State (1=ON, 0=OFF): ");
        scanf("%d", &devices[i].isOn);
        if (devices[i].isOn) {
            printf("Level (0-5): ");
            scanf("%d", &devices[i].level);
        } else {
            devices[i].level = 0;
        }
        printf("Hours Used Today: ");
        scanf("%f", &devices[i].hoursUsed);
    }

    int onCount = 0;
    float totalInstantPower = 0.0f;
    float maxPower = -1.0f;
    Device *maxPowerDev = NULL;
    Device *maxHoursDev = &devices[0];
    float totalEnergyWh = 0.0f;

    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        if (ptr->isOn) onCount++;

        float instPower = ptr->isOn ? (ptr->powerRating * (ptr->level / 5.0f)) : 0.0f;
        totalInstantPower += instPower;
        if (instPower > maxPower) {
            maxPower = instPower;
            maxPowerDev = ptr;
        }

        if (ptr->hoursUsed > maxHoursDev->hoursUsed) {
            maxHoursDev = ptr;
        }

        totalEnergyWh += calculatePowerUsage(ptr, ptr->hoursUsed);
    }

    printf("\nDevices ON: %d / %d\n", onCount, n);
    if (maxPowerDev) {
        printf("Highest Power Consumer: %s (%.2f W)\n", maxPowerDev->deviceName, maxPower);
    }
    printf("Total Instant Power Consumption: %.2f W\n", totalInstantPower);

    printf("\n--- Device Status ---\n");
    for (int i = 0; i < n; i++) {
        printDeviceStatus(&devices[i]);
    }

    printf("\nMost Used Device: %s (%.1f hrs)\n", maxHoursDev->deviceName, maxHoursDev->hoursUsed);
    if (maxHoursDev->hoursUsed > 8.0f) {
        printf("WARNING: %s has exceeded 8 hours of usage!\n", maxHoursDev->deviceName);
    }

    float totalKWh = totalEnergyWh / 1000.0f;
    printf("Total Daily Energy Cost (@ Rs. 15/kWh): Rs. %.2f\n", totalKWh * 15.0f);

    masterOff(devices, n);
    printf("\nAll devices turned OFF via masterOff.\n");

    free(devices);
    return 0;
}