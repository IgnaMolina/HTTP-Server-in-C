#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>  
#include "files.h" 

//Abrimos el archivo
Archivo file_read( const char* path){
    //Asignamos archivo como invalido para los casos en que falle.
    Archivo archivo;
    archivo.tamaño = -1;
    archivo.contenido = NULL;
    //Veamos el tamaño del archivo
    struct stat info;
    if(stat(path, &info) == -1){
        printf("Error.\n");
        return archivo; 
    }
    //Pedimos la memoria necesaria.
    char *buffer = malloc(info.st_size +1);
    if(buffer == NULL){
        printf("Error al pedir memoria.\n");
        return archivo; 
    }
    //Abrimos el archivo
    int file = open(path, O_RDONLY);
    if(file == -1){
        printf("Error al abrir el archivo");
        free(buffer);
        return archivo; 
    }
    //Leemos el contednido con read().
    //read() recibe el descriptor de arhcivo(open),  un puntero al buffer (malloc) y cantidad max de bytes ( malloc tamb).
    if(read(file, buffer, info.st_size) == -1){
        printf("Ocurrio un error al leer el archivo.\n");
        free(buffer);
        close(file);
        return archivo; 
    } 
    archivo.tamaño = info.st_size;
    archivo.contenido = buffer;
    close(file);
    return archivo;
}
