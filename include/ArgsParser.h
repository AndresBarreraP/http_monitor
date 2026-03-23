#pragma once
#include "Config.h"

namespace http_monitor 
{

    /**
     * @brief Parsea los argumentos de línea de comandos y llena un Config.
     *
     * Argumentos soportados
     * ---------------------
     * | Argumento          | Descripción                                        |
     * |--------------------|----------------------------------------------------|
     * | `/L:<ruta>`        | Escribe el resumen en `<ruta>` (y también stdout)  |
     * | `-i <interfaz>`    | Interfaz de red a usar para la captura             |
     * | `<segundos>`       | Duración de captura en segundos (posicional)       |
     * | `--help` / `-h`    | Muestra el uso y termina limpiamente               |
     *
     */
    class ArgsParser 
    {
        public:
            /**
             * @brief Parsea argc/argv y llena cfg.
             */
            bool parse_cli(int argc, char* argv[], Config& cfg); 

        private:
            /**
             * @brief Imprime el mensaje de uso en stdout.
             */
            void print_usage() const; 
    };

} // namespace http_monitor