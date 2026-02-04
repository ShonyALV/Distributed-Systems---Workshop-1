#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 12000

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *hello = "hola desde c";
    char buffer[1024] = {0};
    
    // Crear socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Error al crear Socket \n");
        return -1;
    }
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    // Convertir dirección IP a binario. 
    // IMPORTANTE: Cambia "127.0.0.1" por la IP del servidor si corres desde otra PC
    if(inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\n Dirección inválida / No soportada \n");
        return -1;
    }
    
    // Conectar
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\n Conexión fallida \n");
        return -1;
    }
    
    // Enviar
    send(sock, hello, strlen(hello), 0);
    printf("Mensaje enviado: %s\n", hello);
    
    // Recibir
    read(sock, buffer, 1024);
    printf("Respuesta del servidor: %s\n", buffer);
    
    return 0;
}
