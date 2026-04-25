#include <stdio.h>
#include "motor.h"

#define ENABLE_PATH "/sys/class/pwm_motor/motor0/enable"
#define DUTY_PATH   "/sys/class/pwm_motor/motor0/duty"

void pwm_enable(void)
{
    FILE *f = fopen(ENABLE_PATH, "w");
    if (!f) return;
    fprintf(f, "1");
    fclose(f);
}

void pwm_disable(void)
{
    FILE *f = fopen(ENABLE_PATH, "w");
    if (!f) return;
    fprintf(f, "0");
    fclose(f);
}

void pwm_set_duty(int percent)
{
    FILE *f = fopen(DUTY_PATH, "w");
    if (!f) return;
    fprintf(f, "%d", percent);
    fclose(f);
}
