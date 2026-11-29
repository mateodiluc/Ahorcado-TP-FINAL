#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "juego.h"

/*
 * Las funciones de lectura devuelven 0 cuando
 * se cierra la entrada o ocurre un error de lectura.
 */

int leer_nombre(Jugador *jugador);
int leer_letra(char *letra);
int preguntar_continuar(void);

void mostrar_bienvenida(const Jugador *jugador);
void mostrar_estado(const Partida *p);

void mostrar_respuesta_jugada(
    const Partida *p,
    char letra,
    EstadoJugada resultado
);

void mostrar_resultado(const Partida *p);
void mostrar_despedida(void);

#endif