#include "sensor.h"
#include <stdlib.h>
#include <time.h>

void sensor_init(void) {
    srand(time(NULL));
}

double sensor_read(void) {
    return (double)(rand() % 1001) / 10.0;
}
