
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
cd /home/andres/lumu-http-monitor

cmake -S . -B build
cmake --build build -j$(nproc)
```
## 🚀 Uso
```bash
sudo ./build/http-monitor /L:<ruta_archivo_log> <tiempo_monitoreo_en_segundos>
```
### Ejemplo:
```bash
sudo ./build/lumu-monitor /L:output.log 30
```
### 📊 Ejemplo de salida
```bash
domain1.com 110 **********
domain2.com 82 ********
domain3.com 51 *****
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
