#ifndef VISUALIZACION_H
#define VISUALIZACION_H

#include <vector>
#include <string>
#include "Proceso.h"

// Un "evento" del Gantt chart: qué pid ocupó la CPU en un tick dado
struct EventoTick {
    int tick;
    int pid;          // -1 = CPU inactiva
    bool esIO;
};

namespace Visualizador {
    // En Windows hay que activar el soporte de colores ANSI antes de imprimir
    void habilitarColoresWindows();

    std::string colorEstado(EstadoProceso estado);
    const std::string RESET = "\033[0m";

    void imprimirTick(int tick, const std::vector<Proceso>& procesos, int pidEjecutando, const std::string& algoritmo);
    void imprimirGantt(const std::vector<EventoTick>& historial, const std::vector<Proceso>& procesosOriginales);
    void imprimirMetricas(const std::vector<Proceso>& procesos);
    void pausa(int milisegundos);
}

#endif