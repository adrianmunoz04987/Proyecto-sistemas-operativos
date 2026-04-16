#include "../include/camion.h"

void inicializar_camion(Camion *c, int id, int prioridad, int burst, int llegada) {
    c->id = id;
    c->prioridad = prioridad;
    c->burst_total = burst;
    c->burst_restante = burst;
    c->estado = NUEVO;
    c->tiempo_llegada = llegada;
    c->tiempo_inicio = -1;
    c->tiempo_final = -1;
    c->tiempo_espera = 0;
    c->turnaround = 0;
}

const char* estado_a_texto(EstadoCamion estado) {
    switch (estado) {
        case NUEVO: return "NUEVO";
        case LISTO: return "LISTO";
        case EJECUCION: return "EJECUCION";
        case BLOQUEADO: return "BLOQUEADO";
        case TERMINADO: return "TERMINADO";
        default: return "DESCONOCIDO";
    }
}
