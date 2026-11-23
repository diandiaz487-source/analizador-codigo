#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINEA 500

/* Lee el archivo y muestra cada linea con su numero */
int leerArchivo(char ruta[]) {

    FILE *archivo;
    char linea[MAX_LINEA];
    int numeroLinea = 0;

    archivo = fopen(ruta, "r");

    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo.\n");
        return 0;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {

        numeroLinea++;

        printf("%d: %s", numeroLinea, linea);
    }

    fclose(archivo);

    printf("\nArchivo leido correctamente.\n");
    printf("Total de lineas: %d\n", numeroLinea);

    return 1;
}

/* Funcion principal del programa */
int main() {

    char ruta[200];

    printf("ANALIZADOR DE CODIGO\n");
    printf("--------------------\n");

    printf("Escribe la ruta del archivo .txt: ");

    if (fgets(ruta, sizeof(ruta), stdin) == NULL) {
        printf("Error al leer la ruta.\n");
        return 1;
    }

    ruta[strcspn(ruta, "\n")] = '\0';

    leerArchivo(ruta);

    return 0;
}
