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


    char texto[TAM_MSG];
    int vocales = 0;
    int i = 0;

    while (datos->mensaje[i] != '\0') {

         char letra = (char)tolower((unsigned char)datos->mensaje[i]);

         if (letra == 'a' || letra == 'e' || letra == 'i' ||
             letra == 'o' || letra == 'u') {
             vocales++;
         }

         texto[i] = (char)toupper((unsigned char)datos->mensaje[i]);
         i++;
    }

    texto[i] = '\0';

    snprintf(datos->mensaje, TAM_MSG,
         "Vocales: %d | %.240s", vocales, texto);

    datos->estado = 2;
    printf("RECEPTOR: Respuesta enviada: \"%s\"\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));
    return 0;
}
