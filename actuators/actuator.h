// actuators/actuator.h (CONTENIDO CORRECTO)
#ifndef ACTUATOR_H
#define ACTUATOR_H

struct Actuator;

typedef void (*ActuatorActivateFn)(struct Actuator *self);
typedef void (*ActuatorDeactivateFn)(struct Actuator *self);
typedef int (*ActuatorGetStatusFn)(struct Actuator *self);

typedef struct Actuator {
    void *params;
    ActuatorActivateFn activate;
    ActuatorDeactivateFn deactivate;
    ActuatorGetStatusFn get_status;
} Actuator;

#endif // ACTUATOR_H
