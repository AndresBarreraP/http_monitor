#pragma once
#include "CaptureStats.h"
#include "Config.h"
#include <ostream>
#include <string>
#include <vector>

namespace http_monitor 
{
    /**
     * @brief Renderiza el resumen de captura como un histograma ASCII.
     */
    class Histogram 
    {
    public:
        /**
            * @brief Construye un Histogram con la configuración de renderizado dada.
            *
            * @param cfg Referencia a la configuración en tiempo de ejecución (topK, barWidth).
            */
        explicit Histogram(const Config& cfg); 

        /**
            * @brief Renderiza el resumen completo de captura en uno o más streams de salida.
            *
            * @param totalRequests Total de peticiones HTTP contadas durante la captura.
            * @param hostCounts    Mapa de hostname → cantidad de peticiones.
            * @param streams       Vector de punteros a streams de salida donde escribir.
            */
        void print_report(
            uint64_t                                          totalRequests,
            const std::unordered_map<std::string, uint64_t>& hostCounts,
            std::vector<std::ostream*>                        streams
        ) const;

    private:
        /**
            * @brief Construye una barra ASCII de '*' escalada a value/maxValue.
            *
            * @param value    Cantidad de peticiones para este host.
            * @param maxValue Cantidad del host con más peticiones (referencia de barra completa).
            * @return String de caracteres '*', longitud mínima 1.
            */
        std::string build_bar(uint64_t value, uint64_t maxValue) const;

        const Config& m_cfg; 
    };

} // namespace http_monitor