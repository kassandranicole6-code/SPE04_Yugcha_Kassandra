#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "comun.h"

int main(void) {

    int fd = shm_open(NOMBRE_SHM, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    if (ftruncate(fd, sizeof(DatosCompartidos)) == -1) {
        perror("ftruncate");
        close(fd);
        shm_unlink(NOMBRE_SHM);
        return 1;
    }

    DatosCompartidos *datos = mmap(NULL, sizeof(DatosCompartidos),
                                   PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (datos == MAP_FAILED) {
        perror("mmap");
        close(fd);
        shm_unlink(NOMBRE_SHM);
        return 1;
    }

    close(fd);

   datos->estado = 0;
    printf("EMISOR: Escribe un mensaje para enviar al receptor: ");
    fflush(stdout);

    if (fgets(datos->mensaje, TAM_MSG, stdin) == NULL) {
        fprintf(stderr, "Error al leer el mensaje.\n");
        munmap(datos, sizeof(DatosCompartidos));
        shm_unlink(NOMBRE_SHM);
        return 1;
    }

    datos->mensaje[strcspn(datos->mensaje, "\n")] = '\0';

    datos->estado = 1;
    printf("EMISOR: Mensaje enviado. Esperando respuesta del receptor...\n");
    fflush(stdout);

    while (datos->estado != 2) {
        usleep(100000);
    }

    printf("EMISOR: Respuesta recibida: \"%s\"\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));
    shm_unlink(NOMBRE_SHM);
    printf("EMISOR: Memoria compartida eliminada de /dev/shm.\n");

    return 0;
}
