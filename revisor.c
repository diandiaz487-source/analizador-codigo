
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINEA 500
#define MAX_PILA 1000

int totalErrores = 0;

/* Pila para revisar parentesis, corchetes y llaves */
char pila[MAX_PILA];
int lineasApertura[MAX_PILA];
int tope = -1;

/* Revisa si una palabra pertenece al lenguaje Python */
int esReservada(char palabra[]) {
    char *reservadas[] = {
        "if", "else", "elif", "for", "while",
        "def", "return", "class", "import", "from",
        "as", "try", "except", "finally", "with",
        "pass", "break", "continue", "in", "is",
        "and", "or", "not", "True", "False", "None",
        "lambda", "global", "nonlocal", "del",
        "raise", "assert", "yield", "async", "await",
        "match", "case"
    };

    int total = sizeof(reservadas) / sizeof(reservadas[0]);

    for (int i = 0; i < total; i++) {
        if (strcmp(palabra, reservadas[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

/* Revisa si un caracter inicia un identificador */
int esInicioIdentificador(char caracter) {
    return isalpha((unsigned char)caracter) || caracter == '_';
}

/* Revisa si un caracter forma parte de un identificador */
int esParteIdentificador(char caracter) {
    return isalnum((unsigned char)caracter) || caracter == '_';
}

/* Revisa si un caracter es una comilla */
int esComilla(char caracter) {
    return caracter == '"' || caracter == '\'';
}

/* Revisa si un caracter es un operador */
int esOperador(char caracter) {
    return strchr("+-*/%=<>!&|^~@", caracter) != NULL;
}

/* Revisa si un caracter es un delimitador */
int esDelimitador(char caracter) {
    return strchr("()[]{}:,;.", caracter) != NULL;
}

/* Revisa si un caracter es un numero */
int esNumero(char caracter) {
    return isdigit((unsigned char)caracter);
}

/* Muestra si una palabra es reservada o identificador */
void mostrarTipoPalabra(char palabra[]) {
    if (esReservada(palabra)) {
        printf("Palabra reservada: %s\n", palabra);
    }
    else {
        printf("Identificador: %s\n", palabra);
    }
}

/* Analiza un identificador completo */
void analizarIdentificador(char linea[], int *posicion) {
    char palabra[MAX_LINEA];
    int j = 0;

    while (esParteIdentificador(linea[*posicion]) &&
           j < MAX_LINEA - 1) {
        palabra[j++] = linea[(*posicion)++];
    }

    palabra[j] = '\0';
    mostrarTipoPalabra(palabra);
}

/* Analiza un numero entero o decimal */
void analizarNumero(char linea[], int *posicion) {
    char numero[MAX_LINEA];
    int j = 0;

    while (esNumero(linea[*posicion]) && j < MAX_LINEA - 1) {
        numero[j++] = linea[(*posicion)++];
    }

    if (linea[*posicion] == '.' &&
        esNumero(linea[*posicion + 1]) &&
        j < MAX_LINEA - 2) {

        numero[j++] = linea[(*posicion)++];

        while (esNumero(linea[*posicion]) &&
               j < MAX_LINEA - 1) {
            numero[j++] = linea[(*posicion)++];
        }
    }

    numero[j] = '\0';
    printf("Numero: %s\n", numero);
}

/* Analiza una cadena de texto */
void analizarCadena(char linea[], int *posicion, int numeroLinea) {
    char cadena[MAX_LINEA];
    int j = 0;
    char comilla = linea[*posicion];
    int cerrada = 0;

    cadena[j++] = linea[(*posicion)++];

    while (linea[*posicion] != '\0' && j < MAX_LINEA - 2) {

        if (linea[*posicion] == '\\' &&
            linea[*posicion + 1] != '\0') {

            cadena[j++] = linea[(*posicion)++];
            cadena[j++] = linea[(*posicion)++];
            continue;
        }

        if (linea[*posicion] == comilla) {
            cadena[j++] = linea[(*posicion)++];
            cerrada = 1;
            break;
        }

        cadena[j++] = linea[(*posicion)++];
    }

    cadena[j] = '\0';

    if (cerrada) {
        printf("Cadena de texto: %s\n", cadena);
    }
    else {
        printf("Error en linea %d: Cadena de texto sin cerrar: %s\n",
               numeroLinea, cadena);
        totalErrores++;
    }
}

/* Analiza un comentario */
void analizarComentario(char linea[], int *posicion) {
    printf("Comentario: %s", &linea[*posicion]);
    *posicion = strlen(linea);
}

/* Verifica si una instruccion necesita dos puntos */
int faltaDosPuntos(char linea[]) {
    int i = 0;
    int j = 0;
    char palabra[20];
    char segundaPalabra[20];
    char comilla = '\0';

    while (isspace((unsigned char)linea[i])) {
        i++;
    }

    while (esParteIdentificador(linea[i]) && j < 19) {
        palabra[j++] = linea[i++];
    }

    palabra[j] = '\0';

    if (strcmp(palabra, "async") == 0) {
        j = 0;

        while (isspace((unsigned char)linea[i])) {
            i++;
        }

        while (esParteIdentificador(linea[i]) && j < 19) {
            segundaPalabra[j++] = linea[i++];
        }

        segundaPalabra[j] = '\0';

        if (strcmp(segundaPalabra, "def") != 0 &&
            strcmp(segundaPalabra, "for") != 0 &&
            strcmp(segundaPalabra, "with") != 0) {
            return 0;
        }
    }
    else if (strcmp(palabra, "if") != 0 &&
             strcmp(palabra, "else") != 0 &&
             strcmp(palabra, "elif") != 0 &&
             strcmp(palabra, "for") != 0 &&
             strcmp(palabra, "while") != 0 &&
             strcmp(palabra, "def") != 0 &&
             strcmp(palabra, "class") != 0 &&
             strcmp(palabra, "try") != 0 &&
             strcmp(palabra, "except") != 0 &&
             strcmp(palabra, "finally") != 0 &&
             strcmp(palabra, "with") != 0 &&
             strcmp(palabra, "match") != 0 &&
             strcmp(palabra, "case") != 0) {
        return 0;
    }

    while (linea[i] != '\0') {
        if (comilla != '\0') {
            if (linea[i] == '\\' && linea[i + 1] != '\0') {
                i += 2;
                continue;
            }

            if (linea[i] == comilla) {
                comilla = '\0';
            }
        }
        else {
            if (esComilla(linea[i])) {
                comilla = linea[i];
            }
            else if (linea[i] == '#') {
                break;
            }
            else if (linea[i] == ':') {
                return 0;
            }
        }

        i++;
    }

    return 1;
}

/* Verifica si un delimitador de apertura tiene cierre */
void analizarDelimitador(char caracter, int numeroLinea) {

    if (caracter == '(' || caracter == '[' || caracter == '{') {

        if (tope < MAX_PILA - 1) {
            tope++;
            pila[tope] = caracter;
            lineasApertura[tope] = numeroLinea;
        }
        else {
            printf("Error en linea %d: Se excedio la capacidad de delimitadores.\n",
                   numeroLinea);
            totalErrores++;
        }
    }

    else if (caracter == ')' || caracter == ']' || caracter == '}') {

        if (tope == -1) {
            printf("Error en linea %d: Delimitador de cierre '%c' sin apertura.\n",
                   numeroLinea, caracter);
            totalErrores++;
        }
        else {
            char apertura = pila[tope];

            if ((apertura == '(' && caracter == ')') ||
                (apertura == '[' && caracter == ']') ||
                (apertura == '{' && caracter == '}')) {
                tope--;
            }
            else {
                printf("Error en linea %d: El delimitador '%c' no corresponde con '%c'.\n",
                       numeroLinea, caracter, apertura);
                totalErrores++;

                /* Retira la apertura incorrecta para continuar el analisis */
                tope--;
            }
        }
    }
}

/* Reconoce y muestra un operador completo */
void analizarOperador(char linea[], int *posicion) {
    char *operadores[] = {
        "**=", "//=", ">>=", "<<=",
        "==", "!=", ">=", "<=", "+=", "-=",
        "*=", "/=", "%=", "//", "**",
        ">>", "<<", "&=", "|=", "^=",
        "->", ":=", "+", "-", "*", "/",
        "%", "=", "<", ">", "!", "&",
        "|", "^", "~", "@"
    };

    int total = sizeof(operadores) / sizeof(operadores[0]);

    for (int i = 0; i < total; i++) {
        int longitud = strlen(operadores[i]);

        if (strncmp(&linea[*posicion], operadores[i], longitud) == 0) {
            printf("Operador: %s\n", operadores[i]);
            *posicion += longitud;
            return;
        }
    }

    printf("Error: operador no reconocido.\n");
    totalErrores++;
    (*posicion)++;
}

/* Analiza un operador o delimitador */
void analizarCaracter(char linea[], int *posicion, int numeroLinea) {
    char caracter = linea[*posicion];

    if (esOperador(caracter)) {
        analizarOperador(linea, posicion);
        return;
    }

    if (esDelimitador(caracter)) {
        printf("Caracter: %c - Tipo: Delimitador\n", caracter);
        analizarDelimitador(caracter, numeroLinea);
        (*posicion)++;
        return;
    }

    printf("Error en linea %d: Caracter no reconocido '%c'.\n",
           numeroLinea, caracter);
    totalErrores++;
    (*posicion)++;
}

/* Analiza todos los elementos de una linea */
void analizarLinea(char linea[], int numeroLinea) {
    int i = 0;

    printf("\nAnalizando linea:\n");

    if (faltaDosPuntos(linea)) {
        printf("Error en linea %d: Falta ':' en la instruccion.\n",
               numeroLinea);
        totalErrores++;
    }

    while (linea[i] != '\0') {

        if (isspace((unsigned char)linea[i])) {
            i++;
            continue;
        }

        if (linea[i] == '#') {
            analizarComentario(linea, &i);
            break;
        }

        if (esComilla(linea[i])) {
            analizarCadena(linea, &i, numeroLinea);
            continue;
        }

        if (esInicioIdentificador(linea[i])) {
            analizarIdentificador(linea, &i);
            continue;
        }

        if (esNumero(linea[i])) {
            analizarNumero(linea, &i);
            continue;
        }

        analizarCaracter(linea, &i, numeroLinea);
    }
}

/* Revisa los delimitadores que quedaron sin cerrar */
void revisarDelimitadoresPendientes() {
    while (tope >= 0) {
        printf("Error en linea %d: Falta cerrar el delimitador '%c'.\n",
               lineasApertura[tope], pila[tope]);
        totalErrores++;
        tope--;
    }
}

/* Lee el archivo y analiza cada linea */
int leerArchivo(char ruta[]) {
    FILE *archivo;
    char linea[MAX_LINEA];
    int numeroLinea = 0;

    totalErrores = 0;
    tope = -1;

    archivo = fopen(ruta, "r");

    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo.\n");
        return 0;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        numeroLinea++;

        printf("\nLinea %d: %s", numeroLinea, linea);

        analizarLinea(linea, numeroLinea);
    }

    fclose(archivo);

    revisarDelimitadoresPendientes();

    printf("\nAnalisis finalizado.\n");
    printf("Total de lineas: %d\n", numeroLinea);
    printf("Total de errores encontrados: %d\n", totalErrores);

    if (totalErrores == 0) {
        printf("No se encontraron errores en el analisis.\n");
    }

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

    if (!leerArchivo(ruta)) {
        return 1;
    }

    return 0;
}
