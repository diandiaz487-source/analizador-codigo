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

/* Entrada: recibe una palabra.
   Proceso: la compara con la lista de palabras reservadas de Python.
   Salida: devuelve 1 si es reservada y 0 si no lo es. */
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

/* Entrada: recibe un caracter.
   Proceso: comprueba si puede iniciar el nombre de un identificador.
   Salida: devuelve 1 si es una letra o guion bajo y 0 en caso contrario. */
int esInicioIdentificador(char caracter) {
    return isalpha((unsigned char)caracter) || caracter == '_';
}

/* Entrada: recibe un caracter.
   Proceso: comprueba si puede formar parte de un identificador.
   Salida: devuelve 1 si es letra, digito o guion bajo y 0 en caso contrario. */
int esParteIdentificador(char caracter) {
    return isalnum((unsigned char)caracter) || caracter == '_';
}

/* Entrada: recibe un caracter.
   Proceso: verifica si corresponde a una comilla simple o doble.
   Salida: devuelve 1 si es comilla y 0 si no lo es. */
int esComilla(char caracter) {
    return caracter == '"' || caracter == '\'';
}

/* Entrada: recibe un caracter.
   Proceso: comprueba si pertenece al conjunto de operadores reconocidos.
   Salida: devuelve 1 si es operador y 0 si no lo es. */
int esOperador(char caracter) {
    return strchr("+-*/%=<>!&|^~@", caracter) != NULL;
}

/* Entrada: recibe un caracter.
   Proceso: verifica si corresponde a un parentesis, corchete, llave o separador.
   Salida: devuelve 1 si es delimitador y 0 si no lo es. */
int esDelimitador(char caracter) {
    return strchr("()[]{}:,;.", caracter) != NULL;
}

/* Entrada: recibe un caracter.
   Proceso: comprueba si representa un digito numerico.
   Salida: devuelve 1 si es digito y 0 si no lo es. */
int esNumero(char caracter) {
    return isdigit((unsigned char)caracter);
}

/* Entrada: recibe una palabra completa.
   Proceso: determina si la palabra es reservada o un identificador.
   Salida: muestra en pantalla el tipo de palabra reconocido. */
void mostrarTipoPalabra(char palabra[]) {
    if (esReservada(palabra)) {
        printf("Palabra reservada: %s\n", palabra);
    }
    else {
        printf("Identificador: %s\n", palabra);
    }
}

/* Entrada: recibe la linea de codigo y la posicion actual del analisis.
   Proceso: extrae los caracteres que forman un identificador completo.
   Salida: muestra su clasificacion y actualiza la posicion del analisis. */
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

/* Entrada: recibe la linea de codigo y la posicion actual del analisis.
   Proceso: extrae los digitos que forman un numero entero o decimal.
   Salida: muestra el numero reconocido y actualiza la posicion del analisis. */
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

/* Entrada: recibe la linea, la posicion actual y el numero de linea.
   Proceso: recorre la cadena y comprueba si tiene comilla de cierre.
   Salida: muestra la cadena o reporta un error si no esta cerrada. */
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

/* Entrada: recibe la linea y la posicion donde comienza el comentario.
   Proceso: toma el texto desde el caracter '#' hasta el final de la linea.
   Salida: muestra el comentario y actualiza la posicion al final de la linea. */
void analizarComentario(char linea[], int *posicion) {
    printf("Comentario: %s", &linea[*posicion]);
    *posicion = strlen(linea);
}

/* Entrada: recibe una linea de codigo.
   Proceso: identifica algunas estructuras de Python y comprueba si les falta ':'.
   Salida: devuelve 1 si falta ':' y 0 si no se detecta esa omision. */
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

/* Entrada: recibe un delimitador y el numero de linea donde aparece.
   Proceso: utiliza una pila para comparar delimitadores de apertura y cierre.
   Salida: registra aperturas y cierres, o aumenta el contador si detecta inconsistencias. */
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

/* Entrada: recibe la linea de codigo y la posicion actual del analisis.
   Proceso: busca el operador reconocido mas largo que comienza en esa posicion.
   Salida: muestra el operador y actualiza la posicion, o registra un error si no coincide. */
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

/* Entrada: recibe la linea, la posicion actual y el numero de linea.
   Proceso: determina si el caracter corresponde a un operador o delimitador.
   Salida: muestra su clasificacion o registra un caracter no reconocido. */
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

/* Entrada: recibe una linea de codigo y su numero dentro del archivo.
   Proceso: recorre la linea y llama a las funciones que reconocen cada elemento.
   Salida: muestra los elementos identificados y registra los errores encontrados. */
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

/* Entrada: utiliza la pila global con los delimitadores de apertura pendientes.
   Proceso: revisa los elementos que quedaron en la pila al terminar el archivo.
   Salida: informa los delimitadores sin cerrar y aumenta el contador de errores. */
void revisarDelimitadoresPendientes() {
    while (tope >= 0) {
        printf("Error en linea %d: Falta cerrar el delimitador '%c'.\n",
               lineasApertura[tope], pila[tope]);
        totalErrores++;
        tope--;
    }
}

/* Entrada: recibe la ruta del archivo que se desea analizar.
   Proceso: abre el archivo, lo lee linea por linea y ejecuta el analisis.
   Salida: devuelve 1 si pudo completar la lectura o 0 si no pudo abrir el archivo. */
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

/* Entrada: no recibe parametros; solicita al usuario la ruta del archivo.
   Proceso: inicia el programa y llama a la funcion que lee y analiza el archivo.
   Salida: devuelve 0 si termina correctamente o 1 si ocurre un error. */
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

