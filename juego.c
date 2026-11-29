#include "juego.h"

#include <stdlib.h>
#include <string.h>

/*
 * El diccionario es interno a este archivo.
 * Todas sus palabras deben estar en minusculas,
 * sin tildes y tener menos de MAX_PALABRA caracteres.
 */
static const char *const DICCIONARIO[] = {
    "algoritmo",
    "programa",
    "variable",
    "matriz",
    "vector",
    "teclado",
    "pantalla",
    "archivo",
    "funcion",
    "memoria",
    "puntero",
    "computadora",
    "estructura",
    "compilador",
    "biblioteca"
};

static const char ALFABETO[] = "abcdefghijklmnopqrstuvwxyz";

/* Funciones internas: no forman parte de juego.h. */

static int indice_letra(char letra)
{
    int i;

    for (i = 0; i < CANT_LETRAS; i++) {
        if (ALFABETO[i] == letra) {
            return i;
        }
    }

    return -1;
}

static int palabra_completa(const Partida *p)
{
    int i;

    for (i = 0; p->palabra_secreta[i] != '\0'; i++) {
        if (!letra_fue_usada(p, p->palabra_secreta[i])) {
            return 0;
        }
    }

    return 1;
}

static void actualizar_final(Partida *p)
{
    p->ganada = palabra_completa(p);
    p->terminada = p->ganada || p->errores >= MAX_ERRORES;
}

void inicializar_partida(Partida *p, const Jugador *jugador)
{
    int i;
    int cantidad_palabras;
    int indice;

    cantidad_palabras =
        (int)(sizeof(DICCIONARIO) / sizeof(DICCIONARIO[0]));

    indice = rand() % cantidad_palabras;

    p->jugador = *jugador;
    strcpy(p->palabra_secreta, DICCIONARIO[indice]);

    for (i = 0; i < CANT_LETRAS; i++) {
        p->letras_usadas[i] = 0;
    }

    p->errores = 0;
    p->terminada = 0;
    p->ganada = 0;
}

int letra_fue_usada(const Partida *p, char letra)
{
    int indice = indice_letra(letra);

    if (indice == -1) {
        return 0;
    }

    return p->letras_usadas[indice];
}

int letra_esta_en_palabra(const Partida *p, char letra)
{
    int i;

    for (i = 0; p->palabra_secreta[i] != '\0'; i++) {
        if (p->palabra_secreta[i] == letra) {
            return 1;
        }
    }

    return 0;
}

EstadoJugada jugada_valida(const Partida *p, char letra)
{
    if (p->terminada) {
        return JUGADA_PARTIDA_TERMINADA;
    }

    if (indice_letra(letra) == -1) {
        return JUGADA_LETRA_INVALIDA;
    }

    if (letra_fue_usada(p, letra)) {
        return JUGADA_REPETIDA;
    }

    return JUGADA_VALIDA;
}

EstadoJugada aplicar_jugada(Partida *p, char letra)
{
    EstadoJugada estado;
    int indice;

    /*
     * La validacion se centraliza en jugada_valida.
     * Asi aplicar_jugada tampoco modifica el estado
     * si alguien la llama con una accion invalida.
     */
    estado = jugada_valida(p, letra);

    if (estado != JUGADA_VALIDA) {
        return estado;
    }

    indice = indice_letra(letra);
    p->letras_usadas[indice] = 1;

    if (!letra_esta_en_palabra(p, letra)) {
        p->errores++;
    }

    actualizar_final(p);

    return JUGADA_VALIDA;
}

int contar_letras_usadas(const Partida *p)
{
    int i;
    int cantidad = 0;

    for (i = 0; i < CANT_LETRAS; i++) {
        if (p->letras_usadas[i]) {
            cantidad++;
        }
    }

    return cantidad;
}

int contar_letras_acertadas(const Partida *p)
{
    int i;
    int cantidad = 0;

    /*
     * Cuenta letras distintas acertadas.
     * Si la palabra tiene dos 'a', cuenta una letra.
     */
    for (i = 0; i < CANT_LETRAS; i++) {
        if (p->letras_usadas[i] &&
            letra_esta_en_palabra(p, ALFABETO[i])) {
            cantidad++;
        }
    }

    return cantidad;
}

int contar_apariciones_descubiertas(const Partida *p)
{
    int i;
    int cantidad = 0;

    /*
     * Cuenta posiciones descubiertas.
     * Si la palabra tiene dos 'a' y se ingreso 'a',
     * cuenta dos apariciones.
     */
    for (i = 0; p->palabra_secreta[i] != '\0'; i++) {
        if (letra_fue_usada(p, p->palabra_secreta[i])) {
            cantidad++;
        }
    }

    return cantidad;
}

int partida_terminada(const Partida *p)
{
    return p->terminada;
}

int calcular_puntaje(const Partida *p)
{
    int puntaje;

    puntaje =
        contar_apariciones_descubiertas(p) * PUNTOS_POR_APARICION
        - p->errores * PENALIZACION_ERROR;

    if (p->ganada) {
        puntaje += BONUS_VICTORIA;
    }

    if (puntaje < 0) {
        puntaje = 0;
    }

    return puntaje;
}