#include <stdio.h>
#include <string.h>
#include "temp.h"

#define TEMP_PATH "/sys/class/lm75/lm75_0/temp"

int read_temp_mdeg(void)
{
    FILE *f;
    char buf[32];
    int temp;

    f = fopen(TEMP_PATH, "r");
    if (!f) {
        perror("Temp read failed");
        return -1;
    }

    if (!fgets(buf, sizeof(buf), f)) {
        fclose(f);
        return -1;
    }

    fclose(f);

    if (strncmp(buf, "error", 5) == 0) {
        printf("Sensor not connected\n");
        return -1;
    }

    if (sscanf(buf, "%d", &temp) != 1) {
        printf("Invalid temp format\n");
        return -1;
    }

    return temp;
}

float temp_to_celsius(int mdeg)
{
    return mdeg / 1000.0;
}

float temp_to_fahrenheit(int mdeg)
{
    float c = temp_to_celsius(mdeg);
    return (c * 9.0 / 5.0) + 32.0;
}
