#include <stdio.h> 
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>   
#include "socket.h"
#include "files.h"

#define IP_HOST "127.0.0.1"
#define port 8080

int main(void){
    //1. Creamos el socket
    int server_socket = crear_socket(2,SOCK_STREAM);
    //2. Llamamos a Bind para asignar el socket ya creado.
    asignar_socket(AF_INET, port, IP_HOST, server_socket);
    //3. Usamos listen para permitir que el scoket espere una conexion.
    socket_listen(server_socket);
    //4. Usamos accept para, valga la redundancia, aceptar conexiones.
    int socket_temp = accept_connection(server_socket);
    Archivo pagina = file_read("www/index.html");
    char headers[256];

    snprintf(headers, sizeof(headers),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %ld\r\n"
        "\r\n",
            pagina.tamaño);
    send(socket_temp, headers, strlen(headers), 0);
    send(socket_temp,pagina.contenido, pagina.tamaño,0);
    close(socket_temp);

    return 0;
}