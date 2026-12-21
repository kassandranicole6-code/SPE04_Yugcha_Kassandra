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


    for (int i = 0; datos->mensaje[i] != '\0'; i++) {

    	char letra = datos->mensaje[i];

    	if (letra >= 'a' && letra <= 'z') {

           if (letra == 'z') {
               datos->mensaje[i] = 'a';
           } else {
               datos->mensaje[i] = letra + 1;
        }

    } else if (letra >= 'A' && letra <= 'Z') {

        if (letra == 'Z') {
            datos->mensaje[i] = 'A';
        } else {
            datos->mensaje[i] = letra + 1;
        }
      }
    }

    datos->estado = 2;
    printf("RECEPTOR: Respuesta enviada: \"%s\"\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));
    return 0;
}
