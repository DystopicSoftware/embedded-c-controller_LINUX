# Compilador C
CC = gcc

# Banderas de compilación
CFLAGS = -Wall -Wextra -std=c11

# Directorios
SENSOR_DIR = sensor
ACTUATORS_DIR = actuators
CONTROLLER_DIR = controller

# Archivos de cabecera (para dependencias)
VPATH = $(SENSOR_DIR):$(ACTUATORS_DIR):$(CONTROLLER_DIR)
DEPS = $(SENSOR_DIR)/sensor.h \
       $(ACTUATORS_DIR)/actuator.h \
       $(ACTUATORS_DIR)/led_actuator.h \
       $(ACTUATORS_DIR)/buzzer_actuator.h

# Fuentes
SENSOR_SRC = $(SENSOR_DIR)/sensor.c
ACTUATORS_SRC = $(ACTUATORS_DIR)/led_actuator.c \
                $(ACTUATORS_DIR)/buzzer_actuator.c
CONTROLLER_SRC = $(CONTROLLER_DIR)/ctl.c

# Todos los archivos fuente
SRCS = $(SENSOR_SRC) $(ACTUATORS_SRC) $(CONTROLLER_SRC)

# Objetos
OBJS = $(patsubst %.c, %.o, $(SRCS))

# Nombre del ejecutable
TARGET_64 = ctl64
TARGET_32 = ctl32

.PHONY: all clean ctl64 ctl32

all: $(TARGET_64)

$(TARGET_64): CFLAGS += -D_POSIX_C_SOURCE=200809L # Necesario para clock_gettime
$(TARGET_64): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ -lrt # -lrt para clock_gettime

# Regla para compilar 32-bit (requiere herramientas de cross-compilación)
# Esto puede fallar si no tienes las librerías de desarrollo de 32 bits instaladas.
$(TARGET_32): CFLAGS += -m32 -D_POSIX_C_SOURCE=200809L
$(TARGET_32): $(OBJS:.o=32.o) # Nombres de objetos diferentes para evitar conflictos
	$(CC) $(CFLAGS) $(OBJS:.o=32.o) -o $@ -lrt

# Regla genérica para compilar archivos .c a .o
%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -I$(SENSOR_DIR) -I$(ACTUATORS_DIR) -I$(CONTROLLER_DIR) -c $< -o $@

# Regla para compilar archivos .c a .o para 32-bit
%32.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -I$(SENSOR_DIR) -I$(ACTUATORS_DIR) -I$(CONTROLLER_DIR) -c $< -o $@

clean:
	rm -f $(OBJS) $(OBJS:.o=32.o) $(TARGET_64) $(TARGET_32)
	@echo "Limpieza completa."