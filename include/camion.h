#ifndef CAMION_H
#define CAMION_H

#include <pthread.h>

typedef enum {
    NUEVO,
    LISTO,
    EJECUCION,
    BLOQUEADO,
    TERMINADO
} EstadoCamion;

typedef struct {
    int id;
    int prioridad;
    int burst_total;
    int burst_restante;
    EstadoCamion estado;
    int tiempo_llegada;
    int tiempo_inicio;
    int tiempo_final;
    int tiempo_espera;
    int turnaround;
    pthread_t hilo;
} Camion;

void inicializar_camion(Camion *c, int id, int prioridad, int burst, int llegada);
const char* estado_a_texto(EstadoCamion estado);

#endif
