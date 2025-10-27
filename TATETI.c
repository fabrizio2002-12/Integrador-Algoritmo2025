#include <stdio.h>

#define VACIO ' '
#define JUGADOR1 'X'
#define JUGADOR2 'O'

// Prototipos
void inicializarTablero(char tablero[3][3]);
void mostrarTablero(char tablero[3][3]);
int hayGanador(char tablero[3][3]);
int tableroLleno(char tablero[3][3]);
void jugar();

// Programa principal
int main() {
    jugar();
    return 0;
}

// Implementaciones

void jugar() {
    char tablero[3][3];
    int fila, columna, turno = 1;
    int ganador = 0;
    char jugador1[30], jugador2[30];

    printf("Ingrese nombre del Jugador 1 (X): ");
    scanf(" %[^\n]", jugador1);

    printf("Ingrese nombre del Jugador 2 (O): ");
    scanf(" %[^\n]", jugador2);

    inicializarTablero(tablero);

    printf("\n=== JUEGO DEL TA-TE-TI ===\n");
    mostrarTablero(tablero);

    while (!hayGanador(tablero) && !tableroLleno(tablero)) {
        printf("\nTurno de %s (%c)\n", (turno == 1) ? jugador1 : jugador2,
                                      (turno == 1) ? JUGADOR1 : JUGADOR2);
        printf("Ingrese fila (1-3): ");
        scanf("%d", &fila);
        printf("Ingrese columna (1-3): ");
        scanf("%d", &columna);

        fila--; columna--;

        if (fila >= 0 && fila < 3 && columna >= 0 && columna < 3 && tablero[fila][columna] == VACIO) {
            tablero[fila][columna] = (turno == 1) ? JUGADOR1 : JUGADOR2;
            mostrarTablero(tablero);
            if (hayGanador(tablero)) {
                printf("\n¡%s gana!\n", (turno == 1) ? jugador1 : jugador2);
                ganador = 1;
                break;
            }
            turno = (turno == 1) ? 2 : 1;
        } else {
            printf("Movimiento inválido, intente otra vez.\n");
        }
    }

    if (!ganador)
        printf("\nEmpate. No hay ganador.\n");
}

void inicializarTablero(char tablero[3][3]) {
    int i,j;
	for( i = 0; i < 3; i++)
        for ( j = 0; j < 3; j++)
            tablero[i][j] = VACIO;
}

void mostrarTablero(char tablero[3][3]) {
    int i;
	printf("\n");
    for ( i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", tablero[i][0], tablero[i][1], tablero[i][2]);
        if (i < 2) printf("\n-----------\n");
    }
    printf("\n");
}

int hayGanador(char tablero[3][3]) {
    int i,j;
	// Filas
    for ( i = 0; i < 3; i++)
        if (tablero[i][0] != VACIO && tablero[i][0] == tablero[i][1] && tablero[i][1] == tablero[i][2])
            return 1;

    // Columnas
    for ( j = 0; j < 3; j++)
        if (tablero[0][j] != VACIO && tablero[0][j] == tablero[1][j] && tablero[1][j] == tablero[2][j])
            return 1;

    // Diagonales
    if (tablero[0][0] != VACIO && tablero[0][0] == tablero[1][1] && tablero[1][1] == tablero[2][2])
        return 1;
    if (tablero[0][2] != VACIO && tablero[0][2] == tablero[1][1] && tablero[1][1] == tablero[2][0])
        return 1;

    return 0;
}

int tableroLleno(char tablero[3][3]) {
    int i,j;
	for ( i = 0; i < 3; i++)
        for ( j = 0; j < 3; j++)
            if (tablero[i][j] == VACIO)
                return 0;
    return 1;
}

