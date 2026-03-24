#include "Histogram.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

namespace http_monitor 
{
    Histogram::Histogram(const Config& cfg) 
        : m_cfg(cfg)
    {
    }

    void Histogram::print_report(
        uint64_t                                          totalRequests,
        const std::unordered_map<std::string, uint64_t>&  hostCounts,
        std::vector<std::ostream*>                        streams
    ) const 
    {
        auto write_all = [&](const std::string& s__line) 
        {
            for (std::ostream* os : streams) *os << s__line;
        };

        write_all("\n");
        write_all("╔══════════════════════════════════════════════════════════════╗\n");
        write_all("║         HTTP MONITOR — RESUMEN DE CAPTURA                   ║\n");
        write_all("╚══════════════════════════════════════════════════════════════╝\n\n");

        {
            std::ostringstream s__oss;
            s__oss << "  Total de peticiones HTTP detectadas : " << totalRequests << "\n"
                << "  Hosts distintos observados          : " << hostCounts.size() << "\n\n";
            write_all(s__oss.str());
        }

        if (hostCounts.empty()) 
        {
            write_all("  No se capturó tráfico HTTP en el puerto 80.\n\n");
            return;
        }

        using Pair_t = std::pair<uint64_t, std::string>;
        std::vector<Pair_t> s__entries;
        s__entries.reserve(hostCounts.size());
        for (const auto& kv : hostCounts)
        {
            s__entries.emplace_back(kv.second, kv.first);
        }

        const size_t k = std::min(static_cast<size_t>(m_cfg.topK), s__entries.size());
        std::partial_sort(
            s__entries.begin(),
            s__entries.begin() + static_cast<std::ptrdiff_t>(k),
            s__entries.end(),
            [](const Pair_t& a, const Pair_t& b) { return a.first > b.first; }
        );

        const uint64_t maxCount = s__entries[0].first;

        constexpr int COL_HOST = 36;
        constexpr int COL_COUNT = 8;

        {
            std::ostringstream s__oss;
            s__oss << "  TOP " << k << " HOSTS MÁS SOLICITADOS (descendente)\n"
                << "  " << std::string(62, '-') << "\n";
            write_all(s__oss.str());
        }

        for (size_t i = 0; i < k; ++i) 
        {
            const std::string& s__host = s__entries[i].second;
            const uint64_t     count = s__entries[i].first;
            const std::string  s__bar = build_bar(count, maxCount);

            std::ostringstream s__oss;
            s__oss << "  "
                << std::left << std::setw(COL_HOST) << s__host
                << std::right << std::setw(COL_COUNT) << count
                << "  " << s__bar << "\n";
            write_all(s__oss.str());
        }

        write_all("  " + std::string(62, '-') + "\n\n");
    }

    std::string Histogram::build_bar(uint64_t value, uint64_t maxValue) const 
    { 
        if (maxValue == 0) 
        { 
            return std::string("*"); 
        }
        const int stars = std::max(1, static_cast<int>(
            std::round(static_cast<double>(value) /
                static_cast<double>(maxValue) * m_cfg.barWidth)));
        return std::string(static_cast<size_t>(stars), '*');
    }

} // namespace http_monitor