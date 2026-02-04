#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 12000
#define SERVER_IP "127.0.0.1" // Tu servidor está en la misma máquina

// Función para generar string aleatorio
void generate_random_string(char *s, int length) {
    static const char charset[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; i++) {
        int key = rand() % (int)(sizeof(charset) - 1);
        s[i] = charset[key];
    }
    s[length] = '\0';
}

int main() {
    // Inicializar semilla aleatoria
    srand(time(NULL));

    // Decidir aleatoriamente cuántos mensajes enviar (entre 5 y 10)
    int num_messages = (rand() % 6) + 5; 
    printf("--- Iniciando Cliente Automático en C ---\n");
    printf("Se enviarán %d mensajes al servidor.\n\n", num_messages);

    for (int i = 0; i < num_messages; i++) {
        int sock = 0;
        struct sockaddr_in serv_addr;
        char buffer[1024] = {0};
        char message[11]; // 10 letras + null terminator

        // 1. Crear el socket
        if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            printf("\n Error al crear Socket \n");
            return -1;
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(PORT);

        // Convertir dirección IP
        if(inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
            printf("\n Dirección inválida \n");
            return -1;
        }

        // 2. Conectar al servidor
        if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            printf("\n Conexión fallida. ¿Está corriendo el servidor? \n");
            return -1;
        }

        // 3. Generar mensaje y enviar
        generate_random_string(message, 10);
        printf("[Msg %d] Enviando: %s\n", i+1, message);
        send(sock, message, strlen(message), 0);

        // 4. Recibir respuesta
        int valread = read(sock, buffer, 1024);
        if (valread > 0) {
            printf("[Msg %d] Respuesta del Servidor: %s\n", i+1, buffer);
        }

        // 5. Cerrar socket
        close(sock);
        
        // Pequeña pausa para no saturar la terminal visualmente
        sleep(1); 
    }

    printf("\n--- Fin de la transmisión del cliente C ---\n");
    return 0;
}
