#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINEA 500
void analizarLinea(char linea[]);

/* Revisa si una palabra pertenece al lenguaje Python */
int esReservada(char palabra[]) {

    char *reservadas[] = {
        "if", "else", "elif", "for", "while",
        "def", "return", "class", "import", "from",
        "as", "try", "except", "finally", "with",
        "pass", "break", "continue", "in", "is",
        "and", "or", "not", "True", "False", "None",
         "lambda", "global", "nonlocal",
        "del", "raise", "assert", "yield", "async", "await"
    };

    int total = sizeof(reservadas) / sizeof(reservadas[0]);

    for (int i = 0; i < total; i++) {

        if (strcmp(palabra, reservadas[i]) == 0) {
            return 1;
        }
    }

    return 0;
}
/* Revisa si un caracter puede iniciar un identificador */
int esInicioIdentificador(char caracter) {

    return isalpha((unsigned char)caracter) || caracter == '_';
}

/* Revisa si un caracter puede formar parte de un identificador */
int esParteIdentificador(char caracter) {

    return isalnum((unsigned char)caracter) || caracter == '_';
}
/* Revisa si una cadena es un identificador valido */
int esIdentificadorCompleto(char palabra[]) {

    if (!esInicioIdentificador(palabra[0])) {
        return 0;
    }

    for (int i = 1; palabra[i] != '\0'; i++) {

        if (!esParteIdentificador(palabra[i])) {
            return 0;
        }
    }

    return !esReservada(palabra);
}
/* Identifica si una palabra es reservada de Python */
void mostrarTipoPalabra(char palabra[]) {

    if (esReservada(palabra)) {
        printf("Palabra reservada: %s\n", palabra);
    }
    else if (esIdentificadorCompleto(palabra)) {
        printf("Identificador: %s\n", palabra);
    }
    else {
        printf("Palabra no reconocida: %s\n", palabra);
    }
}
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

        printf("\nLinea %d: %s", numeroLinea, linea);

        analizarLinea(linea);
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
/* Revisa si un caracter corresponde a un operador */
int esOperador(char caracter) {

    return strchr("+-*/%=<>!&|^~", caracter) != NULL;
}

/* Revisa si un caracter es un delimitador */
int esDelimitador(char caracter) {

    return strchr("()[]{}:,.;", caracter) != NULL;
}

/* Revisa si un caracter corresponde a un digito */
int esNumero(char caracter) {

    return isdigit((unsigned char)caracter);
}
/* Revisa si una cadena contiene un numero entero o decimal */
int esNumeroCompleto(char palabra[]) {

    int puntos = 0;
    int digitos = 0;

    for (int i = 0; palabra[i] != '\0'; i++) {

        if (isdigit((unsigned char)palabra[i])) {
            digitos++;
        }
        else if (palabra[i] == '.' && puntos == 0) {
            puntos++;
        }
        else {
            return 0;
        }
    }

    return digitos > 0;
}
/* Revisa si un caracter representa una comilla */
int esComilla(char caracter) {

    return caracter == '"' || caracter == '\'';
}
/* Revisa si una cadena tiene comillas de apertura y cierre */
int esCadenaCompleta(char palabra[]) {

    int longitud = strlen(palabra);

    if (longitud < 2) {
        return 0;
    }

    if (!esComilla(palabra[0])) {
        return 0;
    }

    if (palabra[longitud - 1] != palabra[0]) {
        return 0;
    }

    return 1;
}
/* Revisa si un caracter indica el inicio de un comentario */
int esComentario(char caracter) {

    return caracter == '#';
}
/* Revisa si una linea contiene un comentario */
int tieneComentario(char linea[]) {

    for (int i = 0; linea[i] != '\0'; i++) {

        if (linea[i] == '#') {
            return 1;
        }
    }

    return 0;
}
/* Identifica el tipo de elemento al que pertenece un caracter */
char *reconocerCaracter(char caracter) {

    if (esInicioIdentificador(caracter)) {
        return "Identificador";
    }

    if (esNumero(caracter)) {
        return "Numero";
    }

    if (esComilla(caracter)) {
        return "Cadena de texto";
    }

    if (esComentario(caracter)) {
        return "Comentario";
    }

    if (esOperador(caracter)) {
        return "Operador";
    }

    if (esDelimitador(caracter)) {
        return "Delimitador";
    }

    if (isspace((unsigned char)caracter)) {
        return "Espacio";
    }

    return "Caracter desconocido";
}
/* Analiza los caracteres de una linea de codigo */
/* Analiza las palabras y caracteres de una linea */
void analizarLinea(char linea[]) {

    int i = 0;

    printf("\nAnalizando linea:\n");

    while (linea[i] != '\0') {

        if (isspace((unsigned char)linea[i])) {
            i++;
            continue;
        }

        /* Reconoce un comentario y analiza el resto de la linea */
        if (esComentario(linea[i])) {
            printf("Comentario: %s", &linea[i]);
            break;
        }
        /* Reconoce cadenas de texto completas */
        if (esComilla(linea[i])) {

            char cadena[MAX_LINEA];
            int j = 0;
            char comilla = linea[i];

            cadena[j++] = linea[i++];

            while (linea[i] != '\0' &&
                   linea[i] != comilla &&
                   j < MAX_LINEA - 2) {

                cadena[j++] = linea[i++];
            }

            if (linea[i] == comilla) {
                cadena[j++] = linea[i++];
                cadena[j] = '\0';

                if (esCadenaCompleta(cadena)) {
                    printf("Cadena de texto: %s\n", cadena);
                }
            }
            else {
                cadena[j] = '\0';
                printf("Cadena sin cerrar: %s\n", cadena);
            }

            continue;
        }
        if (esInicioIdentificador(linea[i])) {
            char palabra[MAX_LINEA];
            int j = 0;

            while (esParteIdentificador(linea[i]) && j < MAX_LINEA - 1) {
                palabra[j++] = linea[i++];
            }

            palabra[j] = '\0';

            mostrarTipoPalabra(palabra);
        }
        else {

            printf("Caracter: %c - Tipo: %s\n",
                   linea[i], reconocerCaracter(linea[i]));

            i++;
        }
    }
}
