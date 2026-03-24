/*
Assumptions:
  - El programa corre en Linux (Ubuntu 22.04+) y Windows (10/11 con Npcap).
  - PcapPlusPlus (https://pcapplusplus.github.io/) debe estar instalado tanto en
    la máquina de compilación como en la de ejecución.
    Linux:   compilar desde fuente con cmake + sudo cmake --install build
    Windows: usar el instalador de Npcap + binarios de PcapPlusPlus para MSVC.
  - Linux:   libpcap-dev debe estar instalado (apt-get install libpcap-dev).
  - Windows: Npcap debe estar instalado (https://npcap.com/).
  - El usuario necesita privilegios de captura de red:
    Linux:   sudo ./http-monitor  (o setcap cap_net_raw+ep)
    Windows: ejecutar como Administrador.
  - Solo se inspecciona HTTP plano (TCP puerto 80). HTTPS/TLS está fuera del
    alcance en esta versión.
  - El header HTTP "Host" se usa como clave del histograma. Si está ausente,
    se usa la dirección IPv4 destino como fallback.
  - /L:<ruta> especifica el archivo de log. El reporte se escribe en stdout
    y en el archivo simultáneamente. Si se omite, solo va a stdout.
  - El argumento posicional entero define la duración en segundos (por defecto 30).
    Ctrl-C detiene la captura antes y aun así imprime el resumen.
  - La interfaz se auto-selecciona como el primer dispositivo no-loopback;
    usar -i <interfaz> para sobreescribir.
  - Bibliotecas de terceros:
      * PcapPlusPlus — captura de paquetes y parseo HTTP  (Apache 2.0)
      * libpcap/Npcap — backend de captura               (BSD / Npcap License)
    Solo STL de C++17 estándar; sin Boost ni otras bibliotecas adicionales.
  - Algoritmo del histograma: std::partial_sort -> O(N log K), donde N = hosts
    distintos y K = 10. Mejor que O(N log N) de un sort completo.
[Lumu Challenge]
*/

#include "ArgsParser.h"
#include "Config.h"
#include "HttpMonitor.h"
#include "Platform.h"
#include <iostream>

int main(int argc, char* argv[]) { // punto de entrada: inicializa plataforma, parsea args y ejecuta el monitor !!!

    // Inicializacion de plataforma (UTF-8 en consola Windows, Winsock, etc.)
    if (!platform::init()) {
        std::cerr << "[FATAL] Fallo en la inicializacion de plataforma.\n";
        return 1;
    }

    http_monitor::Config     cfg;
    http_monitor::ArgsParser parser;

    if (!parser.parse_cli(argc, argv, cfg)) {
        platform::shutdown();
        return 0;
    }

    http_monitor::HttpMonitor monitor(cfg);

    int result = 1;
    try {
        result = monitor.run_monitor();
    }
    catch (const std::exception& ex) {
        // guardrail:
        std::cerr << "[FATAL] Excepcion no manejada: " << ex.what() << "\n";
    }
    catch (...) {
        // guardrail:
        std::cerr << "[FATAL] Excepcion desconocida no manejada\n";
    }

    platform::shutdown();
    return result;
}