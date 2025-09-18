#include "led_actuator.h"
#include <stdio.h>

static int led_is_active = 0;

static void led_activate(Actuator *self) {
    (void)self; // Evita el warning de 'unused parameter'
    printf("LED ACTIVO\n");
    led_is_active = 1;
}

static void led_deactivate(Actuator *self) {
    (void)self;
    printf("LED INACTIVO\n");
    led_is_active = 0;
}

static int led_get_status(Actuator *self) {
    (void)self;
    return led_is_active;
}

void init_led_actuator(Actuator *actuator) {
    actuator->activate = led_activate;
    actuator->deactivate = led_deactivate;
    actuator->get_status = led_get_status;
}
