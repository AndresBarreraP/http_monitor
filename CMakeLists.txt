cmake_minimum_required(VERSION 3.14)
project(http-monitor LANGUAGES CXX)

if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
endif()

# =========================
# C++ Standard
# =========================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =========================
# Sources
# =========================
set(SOURCES
    src/main.cpp
    src/ArgsParser.cpp
    src/CaptureStats.cpp
    src/PacketHandler.cpp
    src/Histogram.cpp
    src/HttpMonitor.cpp
)

add_executable(http-monitor ${SOURCES})

target_include_directories(http-monitor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# =========================
# PcapPlusPlus integration
# =========================
if (WIN32)

    set(PCAPPP_ROOT "C:/Users/andres.barrera/Downloads/PcapPlusPlus/build/Dist")
    set(NPCAP_ROOT "C:/Program Files/Npcap")

    # Includes
    target_include_directories(http-monitor PRIVATE
        ${PCAPPP_ROOT}/include
        ${NPCAP_ROOT}/Include
    )

    # Libraries
    target_link_libraries(http-monitor PRIVATE
        ${PCAPPP_ROOT}/lib/Pcap++.lib
        ${PCAPPP_ROOT}/lib/Packet++.lib
        ${PCAPPP_ROOT}/lib/Common++.lib
        ${NPCAP_ROOT}/Lib/x64/wpcap.lib
        ${NPCAP_ROOT}/Lib/x64/Packet.lib
        Ws2_32
        Iphlpapi  
    )

else()

    find_package(PkgConfig REQUIRED)
    pkg_check_modules(PCAPPP REQUIRED PcapPlusPlus)

    target_include_directories(http-monitor PRIVATE
        ${PCAPPP_INCLUDE_DIRS}
    )

    target_link_libraries(http-monitor PRIVATE
        ${PCAPPP_LIBRARIES}
        pthread
    )

endif()

# =========================
# Compiler flags
# =========================
if (MSVC)
    target_compile_options(http-monitor PRIVATE /W3)
    target_compile_definitions(http-monitor PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(http-monitor PRIVATE -Wall -Wextra -O2)
endif()