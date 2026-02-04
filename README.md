# Distributed Systems - Workshop 1: Client/Server Architecture

Este repositorio contiene la implementación práctica de una arquitectura Cliente-Servidor utilizando **Python** y **C**. El proyecto explora la comunicación mediante sockets TCP/IP, el manejo de concurrencia a través de multihilos (multithreading) y la interoperabilidad entre distintos lenguajes de programación.

## 👥 Integrantes
* **Jhony** (ShonyALV)
* **Kevin Sánchez**

## 📂 Contenido del Workshop
El desarrollo cubre las siguientes actividades:
1. **Socket Básico:** Implementación de conexión TCP simple (bloqueante).
2. **Concurrencia:** Implementación de servidor multihilo (`threading` en Python, `pthread` en C) para atender múltiples clientes simultáneamente.
3. **Automatización:** Desarrollo de clientes automatizados que generan tráfico y mensajes aleatorios para pruebas de carga.
4. **Interoperabilidad:** Pruebas de comunicación cruzada (Cliente Python -> Servidor C y viceversa) ejecutándose en hosts distribuidos.

## 🛠️ Requisitos
* **Python 3.x**
* **GCC Compiler** (para los archivos en C)
* Sistema Operativo Linux (recomendado para la biblioteca `pthread`)

## 🚀 Instrucciones de Ejecución

### Versión Python
1. **Servidor:**
   ```bash
   python3 server-threaded.py
   ```


2. **Cliente (Automático):**

    ```bash
    python3 client-auto.py
    ```

### Versión C
1. **Compilación:**

    ```bash
    gcc server.c -o servidor -lpthread
    gcc client-auto.c -o cliente-auto
    ```

2. **Ejecución:**

    ```bash
    ./servidor
    ./cliente-auto
    ```

## 📄 Estructura de Archivos

- `server-threaded.py`: Servidor concurrente en Python.

- `client-auto.py`: Cliente automatizado en Python.

- `server.c`: Servidor concurrente en C (usa pthreads).

- `client-auto.c`: Cliente automatizado en C.

- `workshop1-description.pdf`: Instrucciones originales del taller.