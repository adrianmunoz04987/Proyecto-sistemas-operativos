#ifndef SINCRONIZACION_H
#define SINCRONIZACION_H

#include <pthread.h>
#include <semaphore.h>

extern pthread_mutex_t mutex_log;
extern sem_t sem_muelles;

void inicializar_sincronizacion(int cantidad_muelles);
void destruir_sincronizacion(void);
void escribir_log(const char *mensaje);

#endif
