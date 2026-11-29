#ifndef ESTADO_H
#define ESTADO_H

#define MAX_NOMBRE 50
#define MAX_PALABRA 30
#define CANT_LETRAS 26
#define MAX_ERRORES 6

typedef struct {
    char nombre[MAX_NOMBRE];
} Jugador;

typedef struct {
    Jugador jugador;
    char palabra_secreta[MAX_PALABRA];

    /*
     * Cada posicion indica si la letra correspondiente fue usada.
     * Indice 0: a, indice 1: b, ..., indice 25: z.
     */
    int letras_usadas[CANT_LETRAS];

    int errores;
    int terminada;
    int ganada;

} Partida;

#endif