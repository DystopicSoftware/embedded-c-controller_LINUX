#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>      // <-- ASEGÚRATE DE QUE ESTA LÍNEA EXISTA
#include <time.h>
#include <stdbool.h>

// --- INCLUSIONES DE NUESTROS MÓDULOS ---
#include "sensor.h"      // <-- ASEGÚRATE DE QUE ESTA LÍNEA EXISTA
#include "led_actuator.h"
#include "buzzer_actuator.h"

// --- PROTOTIPO DE FUNCIÓN LOCAL ---
void log_state(long long timestamp_ns, double sensor_value);

// --- CONSTANTES ---
#define THRESHOLD_VALUE 50.0
#define SAMPLE_INTERVAL_MS 100
#define BUZZER_DEACT_DELAY_MS 1000
#define LED_DEACT_DELAY_MS 5000

// --- VARIABLES GLOBALES ---
static Actuator led;
static Actuator buzzer;
static struct timespec current_time;
static struct timespec last_sample_time;
static struct timespec buzzer_deactivation_time;
static struct timespec led_deactivation_time;

// --- FUNCIONES AUXILIARES ---
struct timespec get_monotonic_time(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts;
}

int timespec_cmp(const struct timespec *t1, const struct timespec *t2) {
    if (t1->tv_sec < t2->tv_sec) return -1;
    if (t1->tv_sec > t2->tv_sec) return 1;
    if (t1->tv_nsec < t2->tv_nsec) return -1;
    if (t1->tv_nsec > t2->tv_nsec) return 1;
    return 0;
}

struct timespec timespec_add_ms(struct timespec ts, long ms) {
    ts.tv_sec += ms / 1000;
    ts.tv_nsec += (ms % 1000) * 1000000;
    if (ts.tv_nsec >= 1000000000) {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000;
    }
    return ts;
}
// --- FUNCIÓN PRINCIPAL ---
int main(void) {
    printf("--- Controlador de Lazo Cerrado Iniciado ---\n");

    sensor_init();
    init_led_actuator(&led);
    init_buzzer_actuator(&buzzer);
    printf("Sensor y actuadores inicializados.\n");

    current_time = get_monotonic_time();
    last_sample_time = current_time;
    buzzer_deactivation_time = timespec_add_ms(current_time, 99999999);
    led_deactivation_time = timespec_add_ms(current_time, 99999999);

    while (1) {
        current_time = get_monotonic_time();
        
        struct timespec next_sample_time = timespec_add_ms(last_sample_time, SAMPLE_INTERVAL_MS);
        if (timespec_cmp(&current_time, &next_sample_time) >= 0) {
            double sensor_value = sensor_read();
            long long timestamp_ns = (long long)current_time.tv_sec * 1000000000 + current_time.tv_nsec;
            log_state(timestamp_ns, sensor_value);

            if (sensor_value >= THRESHOLD_VALUE) {
                if (!led.get_status(&led)) led.activate(&led);
                if (!buzzer.get_status(&buzzer)) buzzer.activate(&buzzer);
                buzzer_deactivation_time = timespec_add_ms(current_time, 99999999);
                led_deactivation_time = timespec_add_ms(current_time, 99999999);
            } else {
                struct timespec now_plus_1ms = timespec_add_ms(current_time, 1);
                if (led.get_status(&led) && timespec_cmp(&led_deactivation_time, &now_plus_1ms) > 0) {
                    led_deactivation_time = timespec_add_ms(current_time, LED_DEACT_DELAY_MS);
                }
                if (buzzer.get_status(&buzzer) && timespec_cmp(&buzzer_deactivation_time, &now_plus_1ms) > 0) {
                    buzzer_deactivation_time = timespec_add_ms(current_time, BUZZER_DEACT_DELAY_MS);
                }
            }
            last_sample_time = current_time;
        }

        if (led.get_status(&led) && timespec_cmp(&current_time, &led_deactivation_time) >= 0) {
            led.deactivate(&led);
        }
        if (buzzer.get_status(&buzzer) && timespec_cmp(&current_time, &buzzer_deactivation_time) >= 0) {
            buzzer.deactivate(&buzzer);
        }

        usleep(10000);
    }
    return 0;
}

// --- DEFINICIÓN DE LA FUNCIÓN DE LOG ---
void log_state(long long timestamp_ns, double sensor_value) {
    printf("LOG: %lld ns | Sensor: %.2f | LED: %s | Buzzer: %s\n",
           timestamp_ns, sensor_value,
           led.get_status(&led) ? "ON" : "OFF",
           buzzer.get_status(&buzzer) ? "ON" : "OFF");
}
