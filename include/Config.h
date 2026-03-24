#pragma once
#include <string>

namespace http_monitor 
{
    /**
    * @brief Configuración en tiempo de ejecución del monitor HTTP.
    *
    * Todos los campos tienen valores por defecto razonables para que el programa
    * pueda ejecutarse sin argumentos de línea de comandos. ArgsParser es el único
    * componente que escribe en esta estructura; el resto solo la lee.
    */
    struct Config 
    {
        /// Duración de la ventana de captura en segundos. Argumento posicional.
        int durationSecs = 30;

        /// Nombre de la interfaz de red a capturar. 
        std::string s__iface = "";

        /// Ruta del archivo de log de salida. 
        std::string s__logPath = "";

        /// Cantidad de hosts que se muestran en el histograma (top-K).
        int topK = 10;

        /// Ancho máximo en caracteres '*' de la barra del histograma.
        int barWidth = 20;

        /// Si es true, listar interfaces disponibles y salir sin capturar.
        bool listInterfaces = false;
    };

} // namespace http_monitor