#include "PacketHandler.h"
#include "Platform.h" 
#include <pcapplusplus/HttpLayer.h>
#include <pcapplusplus/IPv4Layer.h>
#include <pcapplusplus/Packet.h>
#include <pcapplusplus/TcpLayer.h>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <arpa/inet.h>
#endif
#include <iostream>

namespace http_monitor {

    PacketHandler::PacketHandler(CaptureStats& stats) 
        : m_stats(stats)
    {
    }

    void PacketHandler::on_packet( 
        pcpp::RawPacket* rawPacket,
        pcpp::PcapLiveDevice* /*dev*/,
        void* cookie
    ) 
    {
        auto* self = static_cast<PacketHandler*>(cookie);
        if (self) self->handle_packet(rawPacket);
    }

    void PacketHandler::handle_packet(pcpp::RawPacket* rawPacket) 
    { 
        try 
        {
            pcpp::Packet s__parsed(rawPacket);

            auto* tcpLayer = s__parsed.getLayerOfType<pcpp::TcpLayer>();
            if (!tcpLayer)
            {
                return;
            }

            if (ntohs(tcpLayer->getTcpHeader()->portDst) != 80) 
            {
                return;
            }

            auto* httpLayer = s__parsed.getLayerOfType<pcpp::HttpRequestLayer>();
            if (!httpLayer) 
            { 
                return; 
            }

            auto* ipLayer = s__parsed.getLayerOfType<pcpp::IPv4Layer>();

            std::string s__host = extract_host(httpLayer, ipLayer);
            m_stats.record_hit(s__host);

        }
        catch (const std::exception& ex) 
        {
            std::cerr << "PacketHandler::handle_packet: " << ex.what() << "\n";
        }
        catch (...) 
        {
            std::cerr << "PacketHandler::handle_packet: excepcion desconocida\n";
        }
    }

    std::string PacketHandler::extract_host( 
        pcpp::HttpRequestLayer* httpLayer,
        pcpp::IPv4Layer* ipLayer
    ) 
    {
        if (httpLayer) 
        {
            pcpp::HeaderField* s__field = httpLayer->getFieldByName("Host");
            if (s__field) 
            {
                std::string s__val = s__field->getFieldValue();
                const auto pos = s__val.find(':');
                if (pos != std::string::npos) s__val.erase(pos);
                if (!s__val.empty()) return s__val;
            }
        }

        if (ipLayer)
        {
            return std::string(ipLayer->getDstIPAddress().toString());
        }

        return std::string("unknown");
    }

} // namespace http_monitor