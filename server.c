#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 12000

// Función que ejecutará cada hilo (thread)
void *handle_client(void *socket_desc) {
    int new_socket = *(int*)socket_desc;
    free(socket_desc); // Liberar memoria del puntero
    char buffer[1024] = {0};
    
    // Recibir mensaje
    int valread = read(new_socket, buffer, 1024);
    if (valread > 0) {
        printf("Mensaje recibido: %s\n", buffer);
        
        // Convertir a mayúsculas (procesamiento)
        for (int i = 0; buffer[i]; i++) {
            if (buffer[i] >= 'a' && buffer[i] <= 'z') {
                buffer[i] = buffer[i] - 32;
            }
        }
        
        // Simular retardo (Sleep 3 segundos)
        sleep(3);
        
        // Enviar respuesta
        send(new_socket, buffer, strlen(buffer), 0);
        printf("Respuesta enviada: %s\n", buffer);
    }
    
    close(new_socket);
    printf("Conexión cerrada.\n");
    return NULL;
}

int main() {
    int server_fd, new_socket, *new_sock;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Crear descriptor de archivo del socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Fallo al crear socket");
        exit(EXIT_FAILURE);
    }
    
    // Configurar socket para reutilizar puerto e IP
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Setsockopt falló");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind (Enlazar)
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Fallo en bind");
        exit(EXIT_FAILURE);
    }
    
    // Listen (Escuchar)
    if (listen(server_fd, 5) < 0) {
        perror("Fallo en listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Servidor C listo en el puerto %d...\n", PORT);
    
    while(1) {
        // Accept (Aceptar conexión)
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Fallo en accept");
            continue;
        }
        
        printf("Nueva conexión aceptada.\n");
        
        // Crear hilo para el cliente
        pthread_t thread_id;
        new_sock = malloc(1);
        *new_sock = new_socket;
        
        if(pthread_create(&thread_id, NULL, handle_client, (void*)new_sock) < 0) {
            perror("No se pudo crear el hilo");
            return 1;
        }
        // Detach para que el hilo libere recursos al terminar sin esperar 'join'
        pthread_detach(thread_id);
    }
    return 0;
}
