#ifndef PLANIFICADOR_H
#define PLANIFICADOR_H

#include "camion.h"

void simular_fifo(Camion camiones[], int n, int muelles);
void simular_round_robin(Camion camiones[], int n, int muelles, int quantum);

#endif
