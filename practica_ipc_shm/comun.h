#ifndef COMUN_H
#define COMUN_H

#define NOMBRE_SHM "/ipc_practica_clase"
#define TAM_MSG 256

typedef struct {
    int estado;            /* 0 = inicial, 1 = mensaje listo, 2 = respuesta lista */
    char mensaje[TAM_MSG]; /* Bufer de texto compartido */
} DatosCompartidos;

#endif
