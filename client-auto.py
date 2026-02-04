from socket import *
import random
import string
import time

# Configuración
serverName = "localhost" # O la IP del servidor si corres desde otra máquina
serverPort = 12000

# 1. Generar número aleatorio de mensajes (ej. entre 5 y 10)
num_messages = random.randint(5, 10)
print(f"--- Iniciando cliente automático ---")
print(f"Se enviarán {num_messages} mensajes generados aleatoriamente.\n")

for i in range(num_messages):
    # Generar contenido aleatorio (longitud 10 letras)
    letters = string.ascii_lowercase
    random_msg = ''.join(random.choice(letters) for _ in range(10))
    
    try:
        # Crear socket (necesario recrearlo porque el servidor cierra conexión al responder)
        clientSocket = socket(AF_INET, SOCK_STREAM)
        clientSocket.connect((serverName, serverPort))
        
        # Enviar mensaje
        print(f"Enviando mensaje {i+1}/{num_messages}: {random_msg}")
        clientSocket.send(random_msg.encode())
        
        # Recibir respuesta
        modifiedSentence = clientSocket.recv(1024)
        print(f"Recibido del servidor: {modifiedSentence.decode()}")
        
        clientSocket.close()
        
        # Pausa pequeña para poder leer los logs (opcional)
        time.sleep(0.5) 
        
    except Exception as e:
        print(f"Error en el mensaje {i+1}: {e}")

print("\n--- Todos los mensajes han sido enviados. Terminando cliente. ---")
