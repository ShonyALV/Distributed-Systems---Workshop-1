from socket import *
import threading
import time

def handle_client(connectionSocket, addr):
    print(f"Nuevo cliente conectado desde: {addr}")
    try:
        # Recibir mensaje
        sentence = connectionSocket.recv(1024).decode()
        print(f"Mensaje recibido de {addr}: {sentence}")
        
        # Procesamiento (simulamos carga con sleep)
        capitalizedSentence = sentence.upper()
        time.sleep(3) 
        
        # Enviar respuesta
        connectionSocket.send(capitalizedSentence.encode())
    except Exception as e:
        print(f"Error con el cliente {addr}: {e}")
    finally:
        # Cerrar conexión
        connectionSocket.close()
        print(f"Conexión cerrada con {addr}")

def start_server():
    serverPort = 12000
    serverSocket = socket(AF_INET, SOCK_STREAM)
    # Esta línea permite reutilizar el puerto si reinicias rápido el servidor
    serverSocket.setsockopt(SOL_SOCKET, SO_REUSEADDR, 1) 
    serverSocket.bind(("", serverPort))
    serverSocket.listen(5) # Aumentamos la cola de espera
    print("El servidor está listo y esperando conexiones concurrentes...")

    while True:
        connectionSocket, addr = serverSocket.accept()
        # En lugar de procesar aquí, creamos un hilo
        thread = threading.Thread(target=handle_client, args=(connectionSocket, addr))
        thread.start()
        print(f"Clientes activos (hilos): {threading.active_count() - 1}")

if __name__ == "__main__":
    start_server()
