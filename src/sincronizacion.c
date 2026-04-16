#include <stdio.h>
#include "../include/sincronizacion.h"

pthread_mutex_t mutex_log;
sem_t sem_muelles;

void inicializar_sincronizacion(int cantidad_muelles) {
    pthread_mutex_init(&mutex_log, NULL);
    sem_init(&sem_muelles, 0, cantidad_muelles);
}

void destruir_sincronizacion(void) {
    pthread_mutex_destroy(&mutex_log);
    sem_destroy(&sem_muelles);
}

void escribir_log(const char *mensaje) {
    pthread_mutex_lock(&mutex_log);
    printf("%s\n", mensaje);
    pthread_mutex_unlock(&mutex_log);
}
