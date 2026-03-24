#include "ArgsParser.h"
#include <iostream>
#include <stdexcept>

namespace http_monitor 
{
    bool ArgsParser::parse_cli(int argc, char* argv[], Config& cfg) 
    { 
        for (int i = 1; i < argc; ++i) 
        {
            std::string s__arg(argv[i]);

            if (s__arg == "--help" || s__arg == "-h") 
            {
                print_usage();
                return false;
            }

            if (s__arg == "--list-interfaces") 
            {
                cfg.listInterfaces = true;
                return true;
            }

            if (s__arg.size() > 3 &&
                s__arg[0] == '/' &&
                (s__arg[1] == 'L' || s__arg[1] == 'l') &&
                s__arg[2] == ':')
            {
                cfg.s__logPath = s__arg.substr(3);
                continue;
            }

            if (s__arg == "-i" && i + 1 < argc) 
            {
                cfg.s__iface = std::string(argv[++i]);
                continue;
            }

            try 
            {
                int val = std::stoi(s__arg);
                if (val <= 0) throw std::invalid_argument("debe ser positivo");
                cfg.durationSecs = val;
            }
            catch (const std::exception&) 
            {
                std::cerr << "[WARN] Argumento desconocido ignorado: " << s__arg << "\n";
            }
        }
        return true;
    }

    void ArgsParser::print_usage() const 
    { 
        std::cout
            << "\nUso: http-monitor [opciones] [<segundos>]\n\n"
            << "Opciones:\n"
            << "  /L:<ruta>           Escribe el resumen en este archivo (y en stdout)\n"
            << "  -i <interfaz>       Interfaz por nombre, descripcion parcial o GUID\n"
            << "  --list-interfaces   Lista todas las interfaces disponibles y sale\n"
            << "  <segundos>          Duracion de captura en segundos (por defecto: 30)\n"
            << "  --help / -h         Muestra esta ayuda\n\n"
            << "Ejemplos Linux:\n"
            << "  sudo ./http-monitor 60\n"
            << "  sudo ./http-monitor --list-interfaces\n"
            << "  sudo ./http-monitor -i eth0 /L:captura.log 60\n\n"
            << "Ejemplos Windows (como Administrador):\n"
            << "  http-monitor.exe --list-interfaces\n"
            << "  http-monitor.exe -i \"Wi-Fi\" /L:captura.log 60\n\n";
    }

} // namespace http_monitor