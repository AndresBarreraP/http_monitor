#include "CaptureStats.h"

namespace http_monitor 
{
    void CaptureStats::record_hit(const std::string& s__host) 
    { 
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_hostCounts[s__host]++;
        }
        m_totalRequests.fetch_add(1, std::memory_order_relaxed);
    }

    uint64_t CaptureStats::total_requests() const 
    { 
        return m_totalRequests.load(std::memory_order_relaxed);
    }

    std::unordered_map<std::string, uint64_t> CaptureStats::snapshot_hosts() const 
    { 
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_hostCounts;
    }

    void CaptureStats::reset_all() 
    { 
        std::lock_guard<std::mutex> lock(m_mutex);
        m_hostCounts.clear();
        m_totalRequests.store(0, std::memory_order_relaxed);
    }

} // namespace http_monitor