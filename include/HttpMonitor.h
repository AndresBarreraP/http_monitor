#pragma once
#include "CaptureStats.h"
#include "Config.h"
#include "Histogram.h"
#include "PacketHandler.h"
#include <atomic>
#include <memory>
#include <ostream>
#include <vector>

namespace pcpp { class PcapLiveDevice; }

namespace http_monitor {

    /**
     * @brief Orquestador principal del ciclo de vida de captura HTTP.
     */
    class HttpMonitor {
    public:
        /**
         * @brief Construye el monitor y registra los handlers de senal.
         * @param cfg Configuracion en tiempo de ejecucion completamente llena.
         */
        explicit HttpMonitor(const Config& cfg); 

        /**
         * @brief Destructor — cierra el dispositivo de captura si aun esta abierto.
         */
        ~HttpMonitor(); 

        HttpMonitor(const HttpMonitor&) = delete;
        HttpMonitor& operator=(const HttpMonitor&) = delete;
        HttpMonitor(HttpMonitor&&) = delete;
        HttpMonitor& operator=(HttpMonitor&&) = delete;

        /**
         * @brief Ejecuta el ciclo de vida completo: abrir -> capturar -> reportar.
         *        Si Config::listInterfaces es true, solo lista las interfaces y sale.
         * @return 0 en exito, 1 en error.
         */
        int run_monitor(); 

        /**
         * @brief Handler de senal — activa el flag de parada.
         * @param signo Numero de senal recibida (no se usa).
         */
        static void request_stop(int signo); 

    private:
        /**
         * @brief Imprime tabla de todas las interfaces de red disponibles.
         *        Muestra indice, nombre y descripcion de cada dispositivo.
         */
        void list_interfaces() const; 

        /**
         * @brief Busca la interfaz segun Config::s__iface.
         *
         * @return Puntero no nulo al PcapLiveDevice seleccionado.
         * @throws std::runtime_error si no se encuentra ninguna interfaz adecuada.
         */
        pcpp::PcapLiveDevice* select_device() const; 

        /**
         * @brief Aplica filtro BPF (TCP dst port 80) al dispositivo.
         * @param dev El dispositivo de captura abierto.
         */
        void apply_filter(pcpp::PcapLiveDevice* dev) const; 

        /**
         * @brief Bloquea hasta que transcurre la duracion o se solicita parada.
         * @param durationSecs Segundos maximos de espera.
         */
        void run_waitloop(int durationSecs) const; 

        /**
         * @brief Abre stdout + archivo de log opcional con RAII via unique_ptr.
         * @return Vector de punteros raw a ostream listos para escribir.
         */
        std::vector<std::ostream*> open_outputs(); 

        const Config& m_cfg;
        CaptureStats   m_stats;
        PacketHandler  m_handler;
        Histogram      m_histogram;

        pcpp::PcapLiveDevice* m_dev = nullptr;

        std::vector<std::unique_ptr<std::ostream>> m_ownedStreams;

        static std::atomic<bool> s_stop;     ///< Flag de parada desde el handler de señal
        static HttpMonitor* s_instance;      ///< Instancia activa para el handler de senal
    };

} // namespace http_monitor