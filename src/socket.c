#include <stdio.h>      // Entrada/salida estándar (printf, perror)
#include <stdlib.h>     // Utilidades generales (malloc, free, exit)
#include <string.h>     // Manipulación de cadenas (memset, strcpy, strlen)
#include <errno.h>      // Códigos de error globales   
#include <unistd.h>     // Llamadas al sistema (read, write, close)
#include <sys/types.h>  // Definición de tipos de datos (pid_t, socklen_t, etc.)   
#include <sys/socket.h>   // Funciones de socket (socket, bind, listen, accept)
#include <netinet/in.h>   // Estructuras de direcciones Internet (struct sockaddr_in)
#include <arpa/inet.h>    // Funciones de conversión de direcciones (inet_pton, inet_ntoa)   
#include "socket.h"
#define SERVER_PORT 8080

int verificar_error(int retorno, const char *nombre_funcion){
    //Chequeo recibe socket, que es el valor que da cada funcion como: socket, bind, accept, etc. tipo_socket es una lista de caracteres que se le debe pasar con el nombre de lo que se esta haciendo: creando_socket, asignadno_socket,etc.
    //Chequeamos si es -1, dio error, imprimimos el mensaje personalziado 
    if(retorno == -1){
        printf("Fallo %s.\n", nombre_funcion);
        printf("Socket() %s.\n", strerror(errno));
        return -1;
    }
    return retorno;
}

int crear_socket(int dir_ip, int socket_tipo){
    int server_socket = socket(dir_ip, socket_tipo, 0);
    if(verificar_error(server_socket,"crear_socket") == -1){
        return -1;
    }
    printf("Socket generado correctamente: %d.\n", server_socket);
    return server_socket;
}
int asignar_socket(int dir_ip, int puerto, const char *ip_usuario, int server_socket){
    //Creamos el apodo para el sockader_in (este esta dentro de las librerias).
    struct sockaddr_in server; 
    memset (&server, 0, sizeof(server));

    server.sin_family = dir_ip;
    server.sin_port = htons(puerto);
    server.sin_addr.s_addr = inet_addr(ip_usuario);

    int socket_asignado = bind(server_socket,(struct sockaddr *) &server, sizeof(struct sockaddr_in));
    //Verificamos la integridad del socket
    if(verificar_error(socket_asignado, "Socket_asignado") == -1){
        close(server_socket);
        return -1;
    }

    return socket_asignado;
}
int socket_listen(int server_socket){
    int socket_listen = listen(server_socket, 3);
    if(verificar_error(socket_listen, "socket_listen") == -1){
        close(server_socket);
        return -1;
    } 
    printf("El socket esta escuchando.\n");
    return socket_listen; 
}
int accept_connection(int server_socket){
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    int accept_call = accept(server_socket, (struct sockaddr *) &client_addr, &client_len);
    if(verificar_error(accept_call, "accept_call") == -1){
        
        return -1;
    }
    printf("El socket acepto llamada en socket(%d).\n", accept_call);
    
    return accept_call;
}

