#include "ArgsParser.h"
#include "Config.h"
#include "HttpMonitor.h"
#include "Platform.h"
#include <iostream>

int main(int argc, char* argv[]) 
{ 
    if (!platform::init()) 
    {
        std::cerr << "[FATAL] Fallo en la inicializacion de plataforma.\n";
        return 1;
    }

    http_monitor::Config     cfg{};
    http_monitor::ArgsParser parser{};

    if (!parser.parse_cli(argc, argv, cfg)) 
    {
        platform::shutdown();
        return 0;
    }

    http_monitor::HttpMonitor monitor(cfg);

    int result = 1;
    try 
    {
        result = monitor.run_monitor();
    }
    catch (const std::exception& ex) 
    {
        std::cerr << "[FATAL] Excepcion no manejada: " << ex.what() << "\n";
    }
    catch (...) 
    {
        std::cerr << "[FATAL] Excepcion desconocida no manejada\n";
    }

    platform::shutdown();
    return result;
}