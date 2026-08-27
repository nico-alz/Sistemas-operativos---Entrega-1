#include "../encabezados/Proceso.h"

std::string estadoToString(EstadoProceso estado) {
    switch (estado) {
        case EstadoProceso::NUEVO:      return "NUEVO";
        case EstadoProceso::LISTO:      return "LISTO";
        case EstadoProceso::EJECUTANDO: return "EJECUTANDO";
        case EstadoProceso::BLOQUEADO:  return "BLOQUEADO";
        case EstadoProceso::TERMINADO:  return "TERMINADO";
    }
    return "DESCONOCIDO";
}

Proceso::Proceso(int pid, std::string nombre, int tiempoLlegada, int rafagaCPU,
                  int prioridad, bool requiereIO, int momentoIO, int duracionIO)
    : pid(pid), nombre(nombre), tiempoLlegada(tiempoLlegada), rafagaCPU(rafagaCPU),
      rafagaRestante(rafagaCPU), prioridad(prioridad), estado(EstadoProceso::NUEVO),
      requiereIO(requiereIO), momentoIO(momentoIO), duracionIO(duracionIO),
      ioRestante(0), ioYaOcurrio(false),
      tiempoInicio(-1), tiempoFin(-1), tiempoEspera(0), tiempoRetorno(0) {}