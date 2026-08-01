#ifndef FILES_H
#define FILES_H

#include <sys/types.h>
typedef  struct{
    char *contenido;
    off_t tamaño;
} Archivo;
Archivo file_read( const char* path);

#endif