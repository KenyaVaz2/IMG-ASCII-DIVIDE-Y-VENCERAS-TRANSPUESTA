//rotar imagen con matriz

#include <stdio.h>
#include <stdlib.h>

#define TAM 128

void leerMatriz(FILE **ap, char matriz[TAM][TAM], int *filas, int *columnas);
void imprimirM(char matriz[TAM][TAM], int filas, int columnas);
void rotarM(char matriz[TAM][TAM], char trans[TAM][TAM], int filas, int columnas, int *ct);
void imprimirT(char matriz[TAM][TAM], int filas, int columnas);

void principal() 
{
    FILE *ap = fopen("banner.txt", "r");
    if (ap == NULL) {
        printf("Error al abrir el archivo\n");
        return;
    }

    char matriz[TAM][TAM];
    char trans[TAM][TAM];  // Matriz para almacenar la rotación
    int filas = 0, columnas = 0;
    int ct=0;
    leerMatriz(&ap, matriz, &filas, &columnas);
    imprimirM(matriz, filas, columnas);
    
    rotarM(matriz, trans, filas, columnas, &ct);
    imprimirT(trans, columnas, filas);  // Imprimir la matriz rotada (traspuesta)
	FILE *pp = fopen("transpuesta.csv","w");
	if(pp==NULL){
		printf("Error al abrir el archivo");
	}
	fprintf(pp,"%d,%d\n",columnas,ct);
	fflush(pp);
	fclose(pp);
    fclose(ap);
}

int main() 
{
    principal();
    return 0;
}

void leerMatriz(FILE **ap, char matriz[TAM][TAM], int *filas, int *columnas) 
{
    char c;
    int columnaActual = 0;
    *filas = 0;
    *columnas = 0;

    while ((c = fgetc(*ap)) != EOF) 
    {
        if (c == '\n') 
        {
            if (columnaActual > *columnas) 
            {
                *columnas = columnaActual;
            }
            (*filas)++;
            columnaActual = 0; // Reinicia la columna al empezar una nueva línea
        } 
        else 
        {
            if (*filas < TAM && columnaActual < TAM) 
            {
                matriz[*filas][columnaActual] = c;
                columnaActual++;
            }
        }
    }

    if (columnaActual > *columnas) 
    {
        *columnas = columnaActual;
    }
    (*filas)++;
}

void imprimirM(char matriz[TAM][TAM], int filas, int columnas) 
{
    printf("La imagen cargada tiene %d filas y %d columnas.\n", filas, columnas);
    for (int i = 0; i < filas; i++) 
    {
        for (int j = 0; j < columnas; j++) 
        {
            printf("%c", matriz[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void rotarM(char matriz[TAM][TAM], char trans[TAM][TAM], int filas, int columnas, int *ct)
{
	(*ct)++;
	(*ct)++;
    for (int i = 0; i < filas; i++)
    {
    	(*ct)++;
    	
    	(*ct)++;
    	(*ct)++;
        for (int j = 0; j < columnas; j++)
        {
        	(*ct)++;
        	(*ct)++;
            trans[columnas - j - 1][i] = matriz[i][j]; 
            (*ct)++;
        }
        (*ct)++;
        (*ct)++;
    }
    (*ct)++;
}

void imprimirT(char matriz[TAM][TAM], int filas, int columnas) 
{
    printf("La imagen rotada tiene %d filas y %d columnas.\n", filas, columnas);
    for (int i = 0; i < filas; i++) 
    {
        for (int j = 0; j < columnas; j++) 
        {
            printf("%c", matriz[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

