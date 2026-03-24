#pragma once
#include <atomic>
#include <mutex>
#include <string>
#include <unordered_map>

namespace http_monitor 
{
    /**
     * @brief Contenedor thread-safe de contadores de captura HTTP.
     */
    class CaptureStats 
    {
    public:
        /**
            * @brief Registra una petición HTTP para el host dado.
            *
            * @param s__host Nombre de host extraído del header Host,
            *                o la IP destino como fallback.
            */
        void record_hit(const std::string& s__host); 

        /**
            * @brief Retorna el total de peticiones HTTP vistas hasta ahora.
            *
            * @return Snapshot atómico del contador de peticiones.
            */
        uint64_t total_requests() const;

        /**
            * @brief Retorna una copia del mapa host → cantidad.
            *
            * @return Copia snapshot del mapa interno de conteo por host.
            */
        std::unordered_map<std::string, uint64_t> snapshot_hosts() const; 

        /**
            * @brief Reinicia todos los contadores a cero.
            */
        void reset_all();

    private:
        mutable std::mutex                        m_mutex{};
        std::unordered_map<std::string, uint64_t> m_hostCounts{};
        std::atomic<uint64_t>                     m_totalRequests{ 0 }; 
    };

} // namespace http_monitor