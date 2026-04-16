#include <stdio.h>
#include "../include/camion.h"
#include "../include/sincronizacion.h"
#include "../include/planificador.h"

int main(void) {
    int cantidad_muelles = 3;
    int quantum = 2;

    Camion camiones_fifo[4];
    Camion camiones_rr[4];

    inicializar_camion(&camiones_fifo[0], 1, 2, 5, 0);
    inicializar_camion(&camiones_fifo[1], 2, 1, 3, 1);
    inicializar_camion(&camiones_fifo[2], 3, 3, 4, 2);
    inicializar_camion(&camiones_fifo[3], 4, 2, 2, 3);

    for (int i = 0; i < 4; i++) {
        camiones_rr[i] = camiones_fifo[i];
    }

    inicializar_sincronizacion(cantidad_muelles);

    printf("Simulador de Terminal de Carga Automatizada\n");
    printf("Muelles disponibles: %d\n", cantidad_muelles);
    printf("Quantum RR: %d\n", quantum);

    simular_fifo(camiones_fifo, 4, cantidad_muelles);
    simular_round_robin(camiones_rr, 4, cantidad_muelles, quantum);

    destruir_sincronizacion();
    return 0;
}
