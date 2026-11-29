#ifndef JUEGO_H
#define JUEGO_H

#include "estado.h"

#define PUNTOS_POR_APARICION 10
#define PENALIZACION_ERROR 5
#define BONUS_VICTORIA 30

typedef enum {
    JUGADA_VALIDA,
    JUGADA_LETRA_INVALIDA,
    JUGADA_REPETIDA,
    JUGADA_PARTIDA_TERMINADA
} EstadoJugada;

void inicializar_partida(Partida *p, const Jugador *jugador);

EstadoJugada jugada_valida(const Partida *p, char letra);
EstadoJugada aplicar_jugada(Partida *p, char letra);

int letra_fue_usada(const Partida *p, char letra);
int letra_esta_en_palabra(const Partida *p, char letra);

int contar_letras_usadas(const Partida *p);
int contar_letras_acertadas(const Partida *p);
int contar_apariciones_descubiertas(const Partida *p);

int partida_terminada(const Partida *p);
int calcular_puntaje(const Partida *p);

#endif