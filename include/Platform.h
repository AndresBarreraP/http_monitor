#pragma once
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>   
#include <windows.h>   
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>  
#endif

namespace platform {

    /**
     * @brief Inicializa subsistemas dependientes de plataforma.
     *
     * @return true si la inicialización fue exitosa.
     */
    inline bool init() 
    { 
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        WSADATA wsaData;
        return WSAStartup(MAKEWORD(2, 2), &wsaData) == 0;
#else
        return true;
#endif
    }

    /**
     * @brief Libera recursos de plataforma al terminar.
     *
     * En Windows: llama WSACleanup().
     * En Linux:   no-op.
     */
    inline void shutdown() 
    { 
#ifdef _WIN32
        WSACleanup();
#endif
    }

} // namespace platform