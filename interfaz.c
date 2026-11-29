#include "interfaz.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_ENTRADA 128

/*
 * Devuelve:
 * 1: lectura correcta.
 * 0: fin de entrada o error.
 * -1: linea demasiado larga; se descarta lo restante.
 */

static int leer_linea(char *destino, int capacidad)
{
    char *salto;
    int caracter;

    if (fgets(destino, capacidad, stdin) == NULL) {
        return 0;
    }

    salto = strchr(destino, '\n');

    if (salto != NULL) {
        *salto = '\0';
        return 1;
    }

    /*
     * Si el siguiente caracter es el salto de linea,
     * el texto entro exactamente en el arreglo.
     */
    caracter = getchar();

    if (caracter == '\n' || caracter == EOF) {
        return 1;
    }

    while (caracter != '\n' && caracter != EOF) {
        caracter = getchar();
    }

    return -1;
}

static void recortar_espacios(char *texto)
{
    size_t inicio = 0;
    size_t fin = strlen(texto);

    while (inicio < fin &&
           isspace((unsigned char)texto[inicio])) {
        inicio++;
    }

    while (fin > inicio &&
           isspace((unsigned char)texto[fin - 1])) {
        fin--;
    }

    memmove(texto, texto + inicio, fin - inicio);
    texto[fin - inicio] = '\0';
}

static void mostrar_dibujo(int errores)
{
    char cabeza = errores >= 1 ? 'O' : ' ';
    char torso = errores >= 2 ? '|' : ' ';
    char brazo_izquierdo = errores >= 3 ? '/' : ' ';
    char brazo_derecho = errores >= 4 ? '\\' : ' ';
    char pierna_izquierda = errores >= 5 ? '/' : ' ';
    char pierna_derecha = errores >= 6 ? '\\' : ' ';

    printf(" +---+\n");
    printf(" |   |\n");
    printf(" %c   |\n", cabeza);
    printf("%c%c%c  |\n",
           brazo_izquierdo, torso, brazo_derecho);
    printf("%c %c  |\n",
           pierna_izquierda, pierna_derecha);
    printf("     |\n");
    printf("=========\n");
}

static void mostrar_palabra(const Partida *p)
{
    int i;

    printf("Palabra: ");

    for (i = 0; p->palabra_secreta[i] != '\0'; i++) {
        if (letra_fue_usada(p, p->palabra_secreta[i])) {
            printf("%c ", p->palabra_secreta[i]);
        } else {
            printf("_ ");
        }
    }

    printf("\n");
}

static void mostrar_letras_usadas(const Partida *p)
{
    const char alfabeto[] = "abcdefghijklmnopqrstuvwxyz";
    int i;
    int hay_letras = 0;

    printf("Letras usadas: ");

    for (i = 0; i < CANT_LETRAS; i++) {
        if (p->letras_usadas[i]) {
            printf("%c ", alfabeto[i]);
            hay_letras = 1;
        }
    }

    if (!hay_letras) {
        printf("(ninguna)");
    }

    printf("\n");
}

int leer_nombre(Jugador *jugador)
{
    int resultado;

    while (1) {
        printf("Ingresa tu nombre: ");
        fflush(stdout);

        resultado = leer_linea(jugador->nombre, MAX_NOMBRE);

        if (resultado == 0) {
            return 0;
        }

        if (resultado == -1) {
            printf("Nombre demasiado largo. Maximo: %d bytes.\n",
                   MAX_NOMBRE - 1);
            continue;
        }

        recortar_espacios(jugador->nombre);

        if (jugador->nombre[0] == '\0') {
            printf("El nombre no puede quedar vacio.\n");
            continue;
        }

        return 1;
    }
}

int leer_letra(char *letra)
{
    char entrada[MAX_ENTRADA];

    const char minusculas[] = "abcdefghijklmnopqrstuvwxyz";
    const char mayusculas[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int resultado;
    int i;

    while (1) {
        printf("Ingresa una letra: ");
        fflush(stdout);

        resultado = leer_linea(entrada, MAX_ENTRADA);

        if (resultado == 0) {
            return 0;
        }

        if (resultado == -1) {
            printf("Entrada demasiado larga. Ingresa una sola letra.\n");
            continue;
        }

        recortar_espacios(entrada);

        if (strlen(entrada) != 1) {
            printf("Ingresa exactamente una letra de A a Z.\n");
            continue;
        }

        for (i = 0; i < CANT_LETRAS; i++) {
            if (entrada[0] == minusculas[i] ||
                entrada[0] == mayusculas[i]) {
                *letra = minusculas[i];
                return 1;
            }
        }

        printf("Solo se aceptan letras de A a Z, sin tildes ni enie.\n");
    }
}

void mostrar_bienvenida(const Jugador *jugador)
{
    printf("\nHola, %s. Bienvenido al Ahorcado.\n", jugador->nombre);

    printf("Adivina la palabra antes de llegar a %d errores.\n",
           MAX_ERRORES);

    printf("Una letra repetida no suma errores.\n");

    printf("Puntaje: +%d por aparicion, -%d por error, +%d al ganar.\n",
           PUNTOS_POR_APARICION,
           PENALIZACION_ERROR,
           BONUS_VICTORIA);
}

void mostrar_estado(const Partida *p)
{
    printf("\n----------------------------------------\n");
    printf("Jugador: %s\n\n", p->jugador.nombre);

    mostrar_dibujo(p->errores);

    printf("\n");

    mostrar_palabra(p);
    mostrar_letras_usadas(p);

    printf("Letras distintas acertadas: %d\n",
           contar_letras_acertadas(p));

    printf("Apariciones descubiertas: %d de %zu\n",
           contar_apariciones_descubiertas(p),
           strlen(p->palabra_secreta));

    printf("Errores: %d / %d\n",
           p->errores, MAX_ERRORES);

    printf("Errores disponibles: %d\n",
           MAX_ERRORES - p->errores);

    printf("Puntaje actual: %d\n",
           calcular_puntaje(p));

    printf("----------------------------------------\n");
}

void mostrar_respuesta_jugada(
    const Partida *p,
    char letra,
    EstadoJugada resultado
)
{
    switch (resultado) {
        case JUGADA_VALIDA:

            if (letra_esta_en_palabra(p, letra)) {
                printf("\nLa letra '%c' esta en la palabra.\n", letra);
            } else {
                printf("\nLa letra '%c' no esta en la palabra.\n", letra);
            }

            break;

        case JUGADA_LETRA_INVALIDA:
            printf("\nLa letra ingresada no es valida.\n");
            break;

        case JUGADA_REPETIDA:
            printf("\nYa usaste la letra '%c'. No se suma un error.\n",
                   letra);
            break;

        case JUGADA_PARTIDA_TERMINADA:
            printf("\nLa partida ya termino.\n");
            break;
    }
}

void mostrar_resultado(const Partida *p)
{
    printf("\n========== RESULTADO ==========\n");

    if (p->ganada) {
        printf("Ganaste, %s.\n", p->jugador.nombre);
    } else {
        printf("Perdiste, %s.\n", p->jugador.nombre);
    }

    printf("Palabra secreta: %s\n", p->palabra_secreta);
    printf("Errores cometidos: %d\n", p->errores);

    printf("Letras utilizadas: %d\n",
           contar_letras_usadas(p));

    printf("Letras distintas acertadas: %d\n",
           contar_letras_acertadas(p));

    printf("Puntaje final: %d\n",
           calcular_puntaje(p));

    printf("===============================\n");
}

int preguntar_continuar(void)
{
    char entrada[MAX_ENTRADA];
    int resultado;

    while (1) {
        printf("\nQueres jugar otra partida? (s/n): ");
        fflush(stdout);

        resultado = leer_linea(entrada, MAX_ENTRADA);

        if (resultado == 0) {
            return 0;
        }

        if (resultado == -1) {
            printf("Responde con s o n.\n");
            continue;
        }

        recortar_espacios(entrada);

        if (strlen(entrada) == 1) {
            if (entrada[0] == 's' || entrada[0] == 'S') {
                return 1;
            }

            if (entrada[0] == 'n' || entrada[0] == 'N') {
                return 0;
            }
        }

        printf("Responde con s o n.\n");
    }
}

void mostrar_despedida(void)
{
    printf("\nGracias por jugar. Hasta la proxima.\n");
}