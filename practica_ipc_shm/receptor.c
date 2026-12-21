#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "comun.h"

int main(void) {

    int fd = shm_open(NOMBRE_SHM, O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open (asegurate de ejecutar primero ./emisor)");
        return 1;
    }

    DatosCompartidos *datos = mmap(NULL, sizeof(DatosCompartidos),
                                   PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (datos == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }

    close(fd);

    printf("RECEPTOR: Conectado. Esperando mensaje del emisor...\n");
    fflush(stdout);

    while (datos->estado != 1) {
        usleep(100000);
    }

    printf("RECEPTOR: Mensaje recibido: \"%s\"\n", datos->mensaje);

    size_t longitud = strlen(datos->mensaje);

    for (size_t i = 0; i < longitud / 2; i++) {
        char temporal = datos->mensaje[i];
        datos->mensaje[i] = datos->mensaje[longitud - 1 - i];
        datos->mensaje[longitud - 1 - i] = temporal;
    }

    datos->estado = 2;
    printf("RECEPTOR: Respuesta enviada: \"%s\"\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));
    return 0;
}
