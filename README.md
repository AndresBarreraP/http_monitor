
# 🛰️ Monitor HTTP

**Prueba Técnica – Desarrollador C++ en Lumu Technologies**

Herramienta de línea de comandos que monitorea la actividad HTTP en una máquina durante un tiempo determinado y muestra un resumen con el total de solicitudes y un histograma de los hosts más consultados.

---

## 📌 Características

- Captura tráfico HTTP en tiempo real usando PcapPlusPlus  
- Cuenta el número total de solicitudes HTTP  
- Genera un histograma con los 10 hosts más consultados  
- Tiempo de monitoreo configurable  
- Opción de guardar resultados en un archivo de log  

---

## 🧱 Requisitos

- Linux (probado en Ubuntu 24.04)  
- C++17 o superior  
- cmake  
- libpcap  
- PcapPlusPlus  

---

## ⚙️ Instalación y compilación

### 1. Instalar dependencias
```bash
sudo apt-get update
sudo apt-get install -y git cmake build-essential libpcap-dev
```
### 2. Instalar PcapPlusPlus
```bash
git clone --branch v24.09 https://github.com/seladb/PcapPlusPlus.git
cd PcapPlusPlus

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
sudo cmake --install build

sudo ldconfig
```
### 3. Compilar el proyecto
```bash
cd http-monitor

cmake -S . -B build
cmake --build build -j$(nproc)
```
## 🚀 Uso
```bash
git clone https://github.com/AndresBarreraP/http_monitor.git
cd http_monitor
sudo ./build/http-monitor --list-interfaces
sudo ./build/http-monitor -i <interface> /L:<ruta_archivo_log> <tiempo_monitoreo_en_segundos>
```

## ⚙️ Parámetros

- `-i <interfaz>`: Nombre de la interfaz de red (ej: `wlp2s0`, `eth0`, `any`)
- `/L:<archivo>`: Ruta del archivo donde se guarda el log
- `<segundos>`: Duración de la captura

### Ejemplo:
```bash
sudo ./build/http-monitor --list-interfaces
```
### 📊 Ejemplo de salida
```bash
Interfaces de red disponibles (10):
------------------------------------------------------------------------
#   Nombre              Descripcion
------------------------------------------------------------------------
1   wlp2s0
2   any                 Pseudo-device that captures on all interfaces
3   lo
4   docker0
5   bluetooth0          Bluetooth adapter number 0
6   bluetooth-monitor   Bluetooth Linux Monitor
7   nflog               Linux netfilter log (NFLOG) interface
8   nfqueue             Linux netfilter queue (NFQUEUE) interface
9   dbus-system         D-Bus system bus
10  dbus-session        D-Bus session bus
------------------------------------------------------------------------

Uso:
  Linux:   sudo ./http-monitor -i <Nombre> 60
  Windows: http-monitor.exe -i "<Descripcion>" 60

```
----------

### Ejemplo:
```bash
sudo ./build/http-monitor -i wlp2s0 /L:captura.log 60
```
### 📊 Ejemplo de salida
```bash
[HTTP Monitor]
  Interfaz  : wlp2s0
  Desc      :
  Duracion  : 30 segundo(s)
  Filtro    : TCP dst port 80 (HTTP plano)
  Log       : captura.log
  Presione Ctrl+C para detener antes.

  Capturando...     30s / 30s  |  160 peticiones HTTP

╔══════════════════════════════════════════════════════════════╗
║         HTTP MONITOR — RESUMEN DE CAPTURA                   ║
╚══════════════════════════════════════════════════════════════╝

  Total de peticiones HTTP detectadas : 160
  Hosts distintos observados          : 2

  TOP 2 HOSTS MÁS SOLICITADOS (descendente)
  --------------------------------------------------------------
  192.168.18.6                             157  ********************
  uniqueoldyoungverse.neverssl.com           3  *
  --------------------------------------------------------------

```
----------
## 🧠 Supuestos

-   Solo se analiza tráfico HTTP (puerto 80)
-   El tráfico HTTPS no se inspecciona 
-   Se requieren privilegios de administrador (sudo)
-   La interfaz de red es detectada automáticamente o está predefinida
-   La extracción de hosts se basa en cabeceras HTTP
----------
## 📦 Librerías de terceros

-   PcapPlusPlus → captura y análisis de paquetes
-   libpcap → captura de bajo nivel

## ⚠️ Limitaciones

-   No soporta inspección de HTTPS
-   Requiere permisos elevados (sudo)
-   Depende de la disponibilidad de interfaces de red
-   En entornos de alto tráfico puede requerir optimización

----------

## 🧪 Notas

-   Diseñado para claridad y trazabilidad según las reglas del reto
-   El código sigue estrictamente las convenciones solicitadas

----------

## 📐 Análisis de Complejidad Algorítmica — Generación del Histograma

El flujo del histograma se ejecuta una sola vez, al finalizar la captura.
Opera sobre el mapa `hostCounts` acumulado durante el monitoreo y tiene tres etapas:

---

### Etapa 1 — Construcción del vector de entradas
```cpp
for (const auto& kv : hostCounts)
{
    s__entries.emplace_back(kv.second, kv.first);
}
```

- **Tiempo:** O(n) — un único recorrido sobre los n hosts distintos observados
- **Espacio:** O(n) — copia todas las entradas del mapa a un vector

---

### Etapa 2 — Ordenamiento parcial (selección top-K)
```cpp
std::partial_sort(
    s__entries.begin(),
    s__entries.begin() + static_cast<std::ptrdiff_t>(k),
    s__entries.end(),
    [](const Pair_t& a, const Pair_t& b) { return a.first > b.first; }
);
```

`std::partial_sort` usa internamente **heapselect + heapsort**:

- Construye un max-heap de tamaño k → O(n log k)
- Extrae y ordena los k ganadores → O(k log k)
- **Tiempo total: O(n log k)**
- **Espacio extra: O(1)** — ordena en sitio

Esto es estrictamente mejor que un ordenamiento completo O(n log n)
cuando k << n, que es el caso típico aquí (k = 10, n = potencialmente
miles de hosts distintos).

---

### Etapa 3 — Renderizado de las barras
```cpp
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
```

- **`build_bar`:** O(W) donde W = `barWidth` (por defecto 20) — solo construye un string
- **Bucle sobre k filas:** O(k · W)
- Como k y W son constantes pequeñas en la práctica: **O(1) amortizado**

---