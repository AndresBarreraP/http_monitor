#include "HttpMonitor.h"

#include <pcapplusplus/PcapLiveDevice.h>
#include <pcapplusplus/PcapLiveDeviceList.h>

#include <chrono>
#include <csignal>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

namespace http_monitor {

    std::atomic<bool> HttpMonitor::s_stop{ false };
    HttpMonitor* HttpMonitor::s_instance = nullptr;


    HttpMonitor::HttpMonitor(const Config& cfg) 
        : m_cfg(cfg)
        , m_handler(m_stats)
        , m_histogram(cfg)
    {
        s_instance = this;
        std::signal(SIGINT, HttpMonitor::request_stop);
        std::signal(SIGTERM, HttpMonitor::request_stop);
    }

    HttpMonitor::~HttpMonitor()
    { 
        if (m_dev) 
        {
            m_dev->stopCapture();
            m_dev->close();
            m_dev = nullptr;
        }
        s_instance = nullptr;
    }

    int HttpMonitor::run_monitor() 
    {
        if (m_cfg.listInterfaces) 
        {
            list_interfaces();
            return 0;
        }

        try 
        {
            m_dev = select_device();
        }
        catch (const std::exception& ex) 
        {
            std::cerr << "[ERROR] select_device: " << ex.what() << "\n\n"
                << "  Use --list-interfaces para ver los nombres exactos disponibles.\n\n";
            return 1;
        }

        std::cout << "\n[HTTP Monitor]\n"
            << "  Interfaz  : " << m_dev->getName() << "\n"
            << "  Desc      : " << m_dev->getDesc() << "\n"
            << "  Duracion  : " << m_cfg.durationSecs << " segundo(s)\n"
            << "  Filtro    : TCP dst port 80 (HTTP plano)\n";

        if (!m_cfg.s__logPath.empty()) 
        { 
            std::cout << "  Log       : " << m_cfg.s__logPath << "\n"; 
        }
            

        std::cout << "  Presione Ctrl+C para detener antes.\n\n";

        try 
        {
            if (!m_dev->open())
            {
                throw std::runtime_error(
                    std::string("No se puede abrir ") + m_dev->getName() +
                    " -- ejecute como Administrador (Windows) o con sudo (Linux).");
            }
        }
        catch (const std::exception& ex) 
        {
            std::cerr << "[ERROR] open: " << ex.what() << "\n";
            return 1;
        }

        apply_filter(m_dev);

        try 
        {
            if (!m_dev->startCapture(PacketHandler::on_packet, &m_handler))
            {
                throw std::runtime_error("startCapture() retorno false");
            }
        }
        catch (const std::exception& ex) 
        {
            std::cerr << "[ERROR] startCapture: " << ex.what() << "\n";
            m_dev->close();
            m_dev = nullptr;
            return 1;
        }

        run_waitloop(m_cfg.durationSecs);

        m_dev->stopCapture();
        m_dev->close();
        m_dev = nullptr;

        std::vector<std::ostream*> s__outputs = open_outputs();
        m_histogram.print_report(
            m_stats.total_requests(),
            m_stats.snapshot_hosts(),
            s__outputs
        );

        return 0;
    }


    void HttpMonitor::request_stop(int /*signo*/) 
    { 
        s_stop.store(true);
    }

    void HttpMonitor::list_interfaces() const 
    { 
        const std::vector<pcpp::PcapLiveDevice*>& devList =
            pcpp::PcapLiveDeviceList::getInstance().getPcapLiveDevicesList();

        std::cout << "\nInterfaces de red disponibles (" << devList.size() << "):\n"
            << std::string(72, '-') << "\n"
            << std::left
            << std::setw(4) << "#"
            << std::setw(20) << "Nombre"
            << "Descripcion\n"
            << std::string(72, '-') << "\n";

        int idx = 1;
        for (const pcpp::PcapLiveDevice* d : devList) 
        {
            std::string s__name(d->getName());
            std::string s__desc(d->getDesc());

            if (s__desc.size() > 48)
            {
                s__desc = s__desc.substr(0, 45) + "...";
            }

            std::cout << std::setw(4) << idx++
                << std::setw(20) << s__name.substr(0, 18)
                << s__desc << "\n";
        }

        std::cout << std::string(72, '-') << "\n\n"
            << "Uso:\n"
            << "  Linux:   sudo ./http-monitor -i <Nombre> 60\n"
            << "  Windows: http-monitor.exe -i \"<Descripcion>\" 60\n\n";
    }

    pcpp::PcapLiveDevice* HttpMonitor::select_device() const 
    { 
        const std::vector<pcpp::PcapLiveDevice*>& devList =
            pcpp::PcapLiveDeviceList::getInstance().getPcapLiveDevicesList();

        if (m_cfg.s__iface.empty()) 
        {
            for (pcpp::PcapLiveDevice* d : devList) 
            {
                std::string s__name(d->getName());
                if (s__name != "lo" && s__name.find("loopback") == std::string::npos)
                {
                    return d;
                }
            }
            throw std::runtime_error("No se encontro ninguna interfaz de red adecuada");
        }

        pcpp::PcapLiveDevice* s__byName =
            pcpp::PcapLiveDeviceList::getInstance()
            .getPcapLiveDeviceByName(m_cfg.s__iface);

        if (s__byName) 
        { 
            return s__byName; 
        }

        std::string s__query = m_cfg.s__iface;
        for (char& c : s__query) 
        {
            c = static_cast<char>(std::tolower(c));
        } 

        for (pcpp::PcapLiveDevice* d : devList) 
        {
            std::string s__desc(d->getDesc());
            std::string s__descLower = s__desc;
            for (char& c : s__descLower)
            {
                c = static_cast<char>(std::tolower(c));
            }

            std::string s__nameLower(d->getName());
            for (char& c : s__nameLower) 
            {
                c = static_cast<char>(std::tolower(c));
            } 

            if (s__descLower.find(s__query) != std::string::npos ||
                s__nameLower.find(s__query) != std::string::npos)
            {
                return d;
            }
        }

        throw std::runtime_error(
            "Interfaz no encontrada: \"" + m_cfg.s__iface + "\"\n"
            "  Use --list-interfaces para ver los nombres exactos.");
    }

    void HttpMonitor::apply_filter(pcpp::PcapLiveDevice* dev) const 
    { 
        pcpp::ProtoFilter s__protoFilter(pcpp::TCP);
        pcpp::PortFilter  s__portFilter(80, pcpp::DST);
        pcpp::AndFilter   s__andFilter;
        s__andFilter.addFilter(&s__protoFilter);
        s__andFilter.addFilter(&s__portFilter);
        dev->setFilter(s__andFilter);
    }

    void HttpMonitor::run_waitloop(int durationSecs) const 
    { 
        const auto s__t0 = std::chrono::steady_clock::now();
        s_stop.store(false);

        while (!s_stop.load()) 
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(250));

            const auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::steady_clock::now() - s__t0).count();

            std::cout << "\r  Capturando...  "
                << std::setw(5) << elapsed << "s / " << durationSecs << "s"
                << "  |  " << m_stats.total_requests() << " peticiones HTTP"
                << "   " << std::flush;

            if (elapsed >= durationSecs) 
            { 
                break; 
            }
        }
        std::cout << "\n";
    }

    std::vector<std::ostream*> HttpMonitor::open_outputs() 
    { 
        std::vector<std::ostream*> s__ptrs;
        s__ptrs.push_back(&std::cout);

        if (m_cfg.s__logPath.empty()) 
        { 
            return s__ptrs; 
        }

        auto s__fs = std::make_unique<std::ofstream>(
            m_cfg.s__logPath, std::ios::out | std::ios::trunc);

        if (!s__fs->is_open()) 
        {
            std::cerr << "[WARN] No se pudo abrir el archivo de log: "
                << m_cfg.s__logPath
                << " -- la salida ira solo a stdout.\n";
            return s__ptrs;
        }

        s__ptrs.push_back(s__fs.get());
        m_ownedStreams.push_back(std::move(s__fs));
        return s__ptrs;
    }

} // namespace http_monitor
