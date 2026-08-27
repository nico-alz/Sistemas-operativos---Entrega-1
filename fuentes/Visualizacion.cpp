#include "../encabezados/Visualizacion.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <map>

#ifdef _WIN32
#include <windows.h>
#endif

namespace Visualizador {

void habilitarColoresWindows() {
#ifdef _WIN32
    // En Windows, la terminal no interpreta colores ANSI (\033[...]) a menos
    // que se active este modo explícitamente. En Linux/Mac no hace falta.
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    }
#endif
}

std::string colorEstado(EstadoProceso estado) {
    switch (estado) {
        case EstadoProceso::NUEVO:      return "\033[37m";
        case EstadoProceso::LISTO:      return "\033[33m";
        case EstadoProceso::EJECUTANDO: return "\033[32m";
        case EstadoProceso::BLOQUEADO:  return "\033[31m";
        case EstadoProceso::TERMINADO:  return "\033[34m";
    }
    return RESET;
}

void imprimirTick(int tick, const std::vector<Proceso>& procesos, int pidEjecutando, const std::string& algoritmo) {
    std::cout << "\n=========== [ " << algoritmo << " ] Reloj del sistema: tick " << tick << " ===========\n";
    std::cout << std::left
               << std::setw(22) << "PROCESO"
               << std::setw(10) << "PRIOR."
               << std::setw(14) << "RESTANTE"
               << std::setw(14) << "ESTADO" << "\n";
    std::cout << "--------------------------------------------------------------\n";

    for (const auto& p : procesos) {
        std::cout << colorEstado(p.estado);
        std::cout << std::left
                   << std::setw(22) << p.nombre
                   << std::setw(10) << p.prioridad
                   << std::setw(14) << p.rafagaRestante
                   << std::setw(14) << estadoToString(p.estado);
        std::cout << RESET << "\n";
    }

    if (pidEjecutando != -1) {
        std::cout << ">> CPU procesando datos de: PID " << pidEjecutando << "\n";
    } else {
        std::cout << ">> CPU inactiva (sin procesos listos)\n";
    }
}

void imprimirGantt(const std::vector<EventoTick>& historial, const std::vector<Proceso>& procesosOriginales) {
    std::cout << "\n\n=================== GANTT CHART (linea de tiempo de CPU) ===================\n";

    std::map<int, std::string> nombrePorPid;
    for (const auto& p : procesosOriginales) nombrePorPid[p.pid] = p.nombre;

    std::cout << "Tick :  ";
    for (const auto& e : historial) std::cout << std::setw(4) << e.tick;
    std::cout << "\n";

    std::cout << "CPU  :  ";
    for (const auto& e : historial) {
        if (e.pid == -1) {
            std::cout << "\033[90m" << std::setw(4) << "--" << RESET;
        } else {
            std::cout << "\033[32m" << std::setw(4) << ("P" + std::to_string(e.pid)) << RESET;
        }
    }
    std::cout << "\n\n";

    std::cout << "Leyenda: " << "\033[32mPx\033[0m = Proceso x ejecutando   "
               << "\033[90m--\033[0m = CPU inactiva\n";
}

void imprimirMetricas(const std::vector<Proceso>& procesos) {
    std::cout << "\n\n=================== METRICAS FINALES ===================\n";
    std::cout << std::left
               << std::setw(22) << "PROCESO"
               << std::setw(10) << "LLEGADA"
               << std::setw(10) << "RAFAGA"
               << std::setw(10) << "INICIO"
               << std::setw(10) << "FIN"
               << std::setw(10) << "ESPERA"
               << std::setw(10) << "RETORNO" << "\n";
    std::cout << "--------------------------------------------------------------------------\n";

    double sumaEspera = 0, sumaRetorno = 0;
    for (const auto& p : procesos) {
        std::cout << std::left
                   << std::setw(22) << p.nombre
                   << std::setw(10) << p.tiempoLlegada
                   << std::setw(10) << p.rafagaCPU
                   << std::setw(10) << p.tiempoInicio
                   << std::setw(10) << p.tiempoFin
                   << std::setw(10) << p.tiempoEspera
                   << std::setw(10) << p.tiempoRetorno << "\n";
        sumaEspera += p.tiempoEspera;
        sumaRetorno += p.tiempoRetorno;
    }

    std::cout << "--------------------------------------------------------------------------\n";
    std::cout << "Tiempo de espera promedio : " << (sumaEspera / procesos.size()) << " ticks\n";
    std::cout << "Tiempo de retorno promedio: " << (sumaRetorno / procesos.size()) << " ticks\n";
}

void pausa(int milisegundos) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milisegundos));
}

} // namespace Visualizador