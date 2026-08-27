#ifndef ProcesoH
#define ProcesoH
#include <string>


// Los 5 estados del ciclo de vida de un proceso
enum class EstadoProceso {
    NUEVO,
    LISTO,
    EJECUTANDO,
    BLOQUEADO,
    TERMINADO
};

std::string estadoToString(EstadoProceso estado);

class Proceso {
public:
    int pid;
    std::string nombre;
    int tiempoLlegada;
    int rafagaCPU;
    int rafagaRestante;
    int prioridad;
    EstadoProceso estado;

    bool requiereIO;
    int momentoIO;
    int duracionIO;
    int ioRestante;
    bool ioYaOcurrio;

    int tiempoInicio;
    int tiempoFin;
    int tiempoEspera;
    int tiempoRetorno;

    Proceso(int pid, std::string nombre, int tiempoLlegada, int rafagaCPU,
            int prioridad, bool requiereIO = false, int momentoIO = -1, int duracionIO = 0);
};

#endif