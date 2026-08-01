#ifndef SOCKET_H
#define SOCKET_H
int crear_socket(int dir_ip, int socket_tipo);
int asignar_socket(int dir_ip, int puerto, const char *ip_usuario, int server_socket);
int socket_listen(int server_socket);
int accept_connection(int server_socket);
#endif