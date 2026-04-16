#include <stdio.h>
#include "../include/estadisticas.h"

void mostrar_estadisticas(Camion camiones[], int n, const char *algoritmo) {
    double suma_espera = 0;
    double suma_turnaround = 0;

    for (int i = 0; i < n; i++) {
        suma_espera += camiones[i].tiempo_espera;
        suma_turnaround += camiones[i].turnaround;
    }

    printf("\n=== ESTADISTICAS %s ===\n", algoritmo);
    printf("Tiempo de espera promedio: %.2f\n", suma_espera / n);
    printf("Turnaround promedio: %.2f\n", suma_turnaround / n);
}
