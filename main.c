#include "interfaz.h"
#include "juego.h"

#include <stdlib.h>
#include <time.h>

int main(void)
{
    Jugador jugador;
    Partida partida;
    char letra;
    EstadoJugada resultado;
    int continuar;

    /*
     * La semilla se inicializa una sola vez,
     * no al comenzar cada nueva partida.
     */
    srand((unsigned int)time(NULL));

    if (!leer_nombre(&jugador)) {
        mostrar_despedida();
        return 0;
    }

    mostrar_bienvenida(&jugador);

    do {
        inicializar_partida(&partida, &jugador);
        mostrar_estado(&partida);

        while (!partida_terminada(&partida)) {
            if (!leer_letra(&letra)) {
                mostrar_despedida();
                return 0;
            }

            /*
             * Aplicar jugada valida antes de modificar.
             * Si la jugada es invalida, el estado queda igual.
             */
            resultado = aplicar_jugada(&partida, letra);

            mostrar_respuesta_jugada(&partida, letra, resultado);
            mostrar_estado(&partida);
        }

        mostrar_resultado(&partida);
        continuar = preguntar_continuar();

    } while (continuar);

    mostrar_despedida();

    return 0;
}