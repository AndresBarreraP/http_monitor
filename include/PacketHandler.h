#pragma once
#include "CaptureStats.h"

namespace pcpp 
{
    class RawPacket;
    class PcapLiveDevice;
    class HttpRequestLayer;
    class IPv4Layer;
}

namespace http_monitor 
{
    /**
     * @brief Gestiona el callback de captura de PcapPlusPlus y la extracción del host HTTP.
     */
    class PacketHandler 
    {
    public:
        /**
         * @brief Construye un PacketHandler vinculado al store de estadísticas dado.
         *
         * @param stats Referencia al CaptureStats que recibirá los hits.
         */
        explicit PacketHandler(CaptureStats& stats); 

        /**
         * @brief Trampoline estático pasado a PcapLiveDevice::startCapture().
         *
         * El parámetro cookie debe apuntar a la instancia PacketHandler dueña.
         *
         * @param rawPacket Paquete raw capturado (propiedad de PcapPlusPlus).
         * @param dev       Dispositivo de captura (no se usa aquí).
         * @param cookie    Debe ser `this` PacketHandler*.
         */
        static void on_packet( // callback pcap: parsea y despacha cada paquete raw !!!
            pcpp::RawPacket* rawPacket,
            pcpp::PcapLiveDevice* dev,
            void* cookie
        );

    private:
        /**
         * @brief Parsea un paquete raw y actualiza las estadísticas si es HTTP.
         *
         * @param rawPacket El paquete a inspeccionar.
         */
        void handle_packet(pcpp::RawPacket* rawPacket); 

        /**
         * @brief Extrae el host de la petición desde el header Host o la IP destino.
         *
         * @param httpLayer Capa HTTP parseada (puede ser nullptr).
         * @param ipLayer   Capa IPv4 usada como fallback (puede ser nullptr).
         * @return String del host, o "unknown" si ninguna capa está disponible.
         */
        static std::string extract_host( // resuelve el string del host desde la capa HTTP o IP !!!
            pcpp::HttpRequestLayer* httpLayer,
            pcpp::IPv4Layer* ipLayer
        );

        CaptureStats& m_stats;
    };
} // namespace http_monitor