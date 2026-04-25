#include <stdio.h>
#include <unistd.h>
#include "temp.h"
#include "motor.h"

int main()
{
    int temp_mdeg;
    float temp_c;

    while (1) {

        temp_mdeg = read_temp_mdeg();
        if (temp_mdeg < 0) {
            sleep(1);
            continue;
        }

        temp_c = temp_to_celsius(temp_mdeg);

        printf("Temp: %.2f °C\n", temp_c);

        if (temp_c < 30) {
            pwm_disable();
            printf("Fan OFF\n");

        } else if (temp_c < 40) {
            pwm_enable();
            pwm_set_duty(30);
            printf("Fan 30%%\n");

        } else if (temp_c < 50) {
            pwm_enable();
            pwm_set_duty(60);
            printf("Fan 60%%\n");

        } else {
            pwm_enable();
            pwm_set_duty(100);
            printf("Fan 100%%\n");
        }

        sleep(2);
    }

    return 0;
}
