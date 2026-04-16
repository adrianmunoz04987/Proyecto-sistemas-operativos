#include <stdio.h>
#include "../include/planificador.h"
#include "../include/estadisticas.h"

void simular_fifo(Camion camiones[], int n, int muelles) {
    int tiempo_actual = 0;
    (void)muelles;

    printf("\n=== SIMULACION FIFO ===\n");

    for (int i = 0; i < n; i++) {
        camiones[i].estado = LISTO;

        if (tiempo_actual < camiones[i].tiempo_llegada) {
            tiempo_actual = camiones[i].tiempo_llegada;
        }

        camiones[i].tiempo_inicio = tiempo_actual;
        camiones[i].estado = EJECUCION;

        tiempo_actual += camiones[i].burst_total;

        camiones[i].tiempo_final = tiempo_actual;
        camiones[i].estado = TERMINADO;

        camiones[i].tiempo_espera = camiones[i].tiempo_inicio - camiones[i].tiempo_llegada;
        camiones[i].turnaround = camiones[i].tiempo_final - camiones[i].tiempo_llegada;

        printf("Camion %d | Espera: %d | Turnaround: %d\n",
               camiones[i].id,
               camiones[i].tiempo_espera,
               camiones[i].turnaround);
    }

    mostrar_estadisticas(camiones, n, "FIFO");
}

void simular_round_robin(Camion camiones[], int n, int muelles, int quantum) {
    int tiempo_actual = 0;
    int terminados = 0;
    (void)muelles;

    printf("\n=== SIMULACION ROUND ROBIN ===\n");

    for (int i = 0; i < n; i++) {
        camiones[i].burst_restante = camiones[i].burst_total;
        camiones[i].estado = LISTO;
        camiones[i].tiempo_inicio = -1;
        camiones[i].tiempo_final = -1;
    }

    while (terminados < n) {
        int progreso = 0;

        for (int i = 0; i < n; i++) {
            if (camiones[i].burst_restante > 0 && camiones[i].tiempo_llegada <= tiempo_actual) {
                progreso = 1;

                if (camiones[i].tiempo_inicio == -1) {
                    camiones[i].tiempo_inicio = tiempo_actual;
                }

                camiones[i].estado = EJECUCION;

                int uso = (camiones[i].burst_restante > quantum) ? quantum : camiones[i].burst_restante;
                tiempo_actual += uso;
                camiones[i].burst_restante -= uso;

                if (camiones[i].burst_restante == 0) {
                    camiones[i].tiempo_final = tiempo_actual;
                    camiones[i].estado = TERMINADO;
                    camiones[i].turnaround = camiones[i].tiempo_final - camiones[i].tiempo_llegada;
                    camiones[i].tiempo_espera = camiones[i].turnaround - camiones[i].burst_total;
                    terminados++;
                } else {
                    camiones[i].estado = LISTO;
                }
            }
        }

        if (!progreso) {
            tiempo_actual++;
        }
    }

    for (int i = 0; i < n; i++) {
        printf("Camion %d | Espera: %d | Turnaround: %d\n",
               camiones[i].id,
               camiones[i].tiempo_espera,
               camiones[i].turnaround);
    }

    mostrar_estadisticas(camiones, n, "ROUND ROBIN");
}
