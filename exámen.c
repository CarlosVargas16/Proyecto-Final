/*Vargas Rodriguez Carlos Antonnio
Exámen*/

#include <stdio.h>

#define MAX_OYENTES 100
#define CANCIONES 10

// -------------------- PROTOTIPOS --------------------
void leerVotos(int votos[][3], int *numOyentes);
void calcularPuntajesCanciones(int votos[][3], int numOyentes, int puntosCancion[]);
void obtenerTop2(int puntosCancion[], int *primero, int *segundo);
void calcularPuntajeOyentes(int votos[][3], int numOyentes, int primero, int segundo, int puntajeOyente[]);
int obtenerGanador(int puntajeOyente[], int numOyentes);

// ----------------------------------------------------
int main() {
    int votos[MAX_OYENTES][3];
    int numOyentes = 0;

    int puntosCancion[CANCIONES] = {0};
    int puntajeOyente[MAX_OYENTES] = {0};

    int primero, segundo;
    int ganador;

    // 1. Leer votos
    leerVotos(votos, &numOyentes);

    // 2. Calcular votos por canción
    calcularPuntajesCanciones(votos, numOyentes, puntosCancion);

    // Mostrar votos por canción
    printf("\nPuntos por cancion:\n");
    for (int i = 0; i < CANCIONES; i++) {
        printf("Cancion %d: %d votos\n", i, puntosCancion[i]);
    }

    // 2. Obtener el top 2 de canciones
    obtenerTop2(puntosCancion, &primero, &segundo);

    printf("\n1a cancion mas votada: %d\n", primero);
    printf("2a cancion mas votada: %d\n", segundo);

    // 3. Calcular puntos de oyentes
    calcularPuntajeOyentes(votos, numOyentes, primero, segundo, puntajeOyente);

    // Mostrar puntos por oyente
    printf("\nPuntos por oyente:\n");
    for (int i = 0; i < numOyentes; i++) {
        printf("Oyente %d: %d puntos\n", i, puntajeOyente[i]);
    }

    // 3. Obtener ganador
    ganador = obtenerGanador(puntajeOyente, numOyentes);

    printf("\nGANADOR DEL CONCURSO: OYENTE %d\n", ganador);

    return 0;
}

// ----------------------------------------------------
// FUNCION 1: Lee los votos de cada oyente
// ----------------------------------------------------
void leerVotos(int votos[][3], int *numOyentes) {
    int a, b, c;

    printf("Ingrese los votos (3 numeros por oyente).\n");
    printf("Para terminar introduzca -1 como primer numero.\n\n");

    while (*numOyentes < MAX_OYENTES) {
        printf("Oyente %d: ", *numOyentes);
        scanf("%d", &a);

        if (a == -1) break;

        scanf("%d %d", &b, &c);

        votos[*numOyentes][0] = a;
        votos[*numOyentes][1] = b;
        votos[*numOyentes][2] = c;

        (*numOyentes)++;
    }
}

// ----------------------------------------------------
// FUNCION 2: Calcula los puntos obtenidos por canción
// ----------------------------------------------------
void calcularPuntajesCanciones(int votos[][3], int numOyentes, int puntosCancion[]) {
    for (int i = 0; i < numOyentes; i++) {
        puntosCancion[votos[i][0]] += 3;  // 1er lugar
        puntosCancion[votos[i][1]] += 2;  // 2do
        puntosCancion[votos[i][2]] += 1;  // 3ro
    }
}

// ----------------------------------------------------
// FUNCION 3: Encuentra las 2 canciones más votadas
// ----------------------------------------------------
void obtenerTop2(int puntosCancion[], int *primero, int *segundo) {
    int max1 = -1, max2 = -1;
    *primero = -1;
    *segundo = -1;

    for (int i = 0; i < CANCIONES; i++) {
        if (puntosCancion[i] > max1) {
            max2 = max1;
            *segundo = *primero;
            max1 = puntosCancion[i];
            *primero = i;
        } else if (puntosCancion[i] > max2) {
            max2 = puntosCancion[i];
            *segundo = i;
        }
    }
}

// ----------------------------------------------------
// FUNCION 4: Calcula puntos ganados por los oyentes
// ----------------------------------------------------
void calcularPuntajeOyentes(int votos[][3], int numOyentes, int primero, int segundo, int puntajeOyente[]) {
    for (int i = 0; i < numOyentes; i++) {
        int acierta1 = 0, acierta2 = 0;

        // Revisa si contiene la canción más votada (primera)
        if (votos[i][0] == primero || votos[i][1] == primero || votos[i][2] == primero)
            acierta1 = 1;

        // Revisa si contiene la segunda más votada
        if (votos[i][0] == segundo || votos[i][1] == segundo || votos[i][2] == segundo)
            acierta2 = 1;

        // Reglas de puntaje
        if (acierta1) puntajeOyente[i] += 30;
        if (acierta2) puntajeOyente[i] += 20;
        if (acierta1 && acierta2) puntajeOyente[i] += 10; // bonus
    }
}

// ----------------------------------------------------
// FUNCION 5: Determina el oyente con mayor puntaje
// ----------------------------------------------------
int obtenerGanador(int puntajeOyente[], int numOyentes) {
    int max = -1;
    int indice = 0;

    for (int i = 0; i < numOyentes; i++) {
        if (puntajeOyente[i] > max) {
            max = puntajeOyente[i];
            indice = i;
        }
    }

    return indice;
}
