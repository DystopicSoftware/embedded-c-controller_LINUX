#include "buzzer_actuator.h"
#include <stdio.h>

static int buzzer_is_active = 0;

static void buzzer_activate(Actuator *self) {
    (void)self; // Evita el warning
    printf("Buzzer ACTIVO\n");
    buzzer_is_active = 1;
}

static void buzzer_deactivate(Actuator *self) {
    (void)self;
    printf("Buzzer INACTIVO\n");
    buzzer_is_active = 0;
}

static int buzzer_get_status(Actuator *self) {
    (void)self;
    return buzzer_is_active;
}

void init_buzzer_actuator(Actuator *actuator) {
    actuator->activate = buzzer_activate;
    actuator->deactivate = buzzer_deactivate;
    actuator->get_status = buzzer_get_status;
}
