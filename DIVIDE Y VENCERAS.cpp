#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 128

int contadorDivideYVenceras=0;
int contadorMatrizAux=0;

void cargarArchivo(const char*nombreArchivo,char matriz[MAX_SIZE][MAX_SIZE],int*tamano)
{
 	FILE*archivo=fopen(nombreArchivo,"r");
 	if(!archivo)
 	{
  		printf("Error al abrir el archivo:%s\n",nombreArchivo);
  		exit(1);
 	}
 	char linea[MAX_SIZE];
 	int filas=0,columnas=0;
 	while(fgets(linea,sizeof(linea),archivo)&&filas<MAX_SIZE){
  	int len=strlen(linea);
  	if(linea[len-1]=='\n')
  	{
   		linea[len-1]='\0';
   		len--;
  	}
  	for(int i=0;i<MAX_SIZE;i++)
  	{
   		matriz[filas][i]=(i<len)?linea[i]:'.';
  	}
  	columnas=(len>columnas)?len:columnas;
  	filas++;
 	}
 	fclose(archivo);
 	*tamano=(filas>columnas)?filas:columnas;
 	for(int i=0;i<*tamano;i++)
	{
  		for(int j=0;j<*tamano;j++)
		{
   			if(i>=filas||j>=columnas)
			{
    			matriz[i][j]='.';
   			}
  		}
 	}
}

void imprimirMatriz(char matriz[MAX_SIZE][MAX_SIZE],int n)
{
 	for(int i=0;i<n;i++)
 	{
  		for(int j=0;j<n;j++)
  		{
   			printf("%c",matriz[i][j]);
  		}
  		printf("\n");
 	}
}

void divideYVenceras(char matriz[MAX_SIZE][MAX_SIZE],int x,int y,int n)
{
 	if(n<=1)
	{
		contadorDivideYVenceras++;
		contadorDivideYVenceras++;
		return;
 	}
 	contadorDivideYVenceras++;
 	
 	contadorDivideYVenceras++;
 	contadorDivideYVenceras++;
 	for(int i=0;i<n-1;i++)
	{
		contadorDivideYVenceras++;
  		char temp=matriz[x][y+i]; contadorDivideYVenceras++;
  		matriz[x][y+i]=matriz[x+i][y+n-1]; contadorDivideYVenceras++;
  		matriz[x+i][y+n-1]=matriz[x+n-1][y+n-1-i]; contadorDivideYVenceras++;
  		matriz[x+n-1][y+n-1-i]=matriz[x+n-1-i][y]; contadorDivideYVenceras++;
  		matriz[x+n-1-i][y]=temp; contadorDivideYVenceras++;
	}
	contadorDivideYVenceras++;
	contadorDivideYVenceras++;
 	divideYVenceras(matriz,x+1,y+1,n-2);
}

void rotarCopiaMatrizAux(char matriz[MAX_SIZE][MAX_SIZE],int n)
{
 	char matrizAux[MAX_SIZE][MAX_SIZE]; contadorDivideYVenceras++;
 	
 	contadorDivideYVenceras++;
 	contadorDivideYVenceras++;
 	for(int i=0;i<n;i++)
	{
		contadorDivideYVenceras++;
		
		contadorDivideYVenceras++;
		contadorDivideYVenceras++;
  		for(int j=0;j<n;j++)
		{
   			contadorDivideYVenceras++;
   			contadorDivideYVenceras++;
   			matrizAux[n-1-j][i]=matriz[i][j];
   			contadorDivideYVenceras++;
  		}
  		contadorDivideYVenceras++;
  		contadorDivideYVenceras++;
 	}
 	printf("\nMatriz auxiliar:\n"); contadorDivideYVenceras++;
 	imprimirMatriz(matrizAux,n); contadorDivideYVenceras++;
}
/*
void guardarResultadosEnCSV(const char*nombreArchivo,int tamanos[],int contadoresDYV[],int contadoresAux[],int numArchivos)
{
 	FILE*archivo=fopen(nombreArchivo,"w");
 	if(!archivo)
	{
  		printf("Error al crear el archivo CSV.\n");
  		exit(1);
	}
 	fprintf(archivo,"Tamaño,Divide y Vencerás,Matriz Auxiliar\n");
 		for(int i=0;i<*tamanos;i++)
		{
			fprintf(archivo,"%d,%d,%d\n",tamanos[i],contadoresDYV[i],contadoresAux[i]);
 		}
 		fclose(archivo);
}
*/
int main()
{
 	const char*archivos[]={"banner.txt"};
 	int numArchivos=sizeof(archivos)/sizeof(archivos[0]);
 	char matriz[MAX_SIZE][MAX_SIZE];
 	int tamano;

 	int tamanos[MAX_SIZE];
 	int contadoresDYV[MAX_SIZE];
 	int contadoresAux[MAX_SIZE];
 	for(int i=0;i<numArchivos;i++)
	{
  		printf("\nProcesando archivo:%s\n",archivos[i]);
  		contadorDivideYVenceras=0;
  		contadorMatrizAux=0;
  		cargarArchivo(archivos[i],matriz,&tamano);
  		printf("Matriz original:\n");
  		imprimirMatriz(matriz,tamano);
  		rotarCopiaMatrizAux(matriz,tamano);
  		divideYVenceras(matriz,0,0,tamano);
  		printf("\nMatriz metodo de divide y venceras:\n");
  		imprimirMatriz(matriz,tamano);
  		tamanos[i]=tamano;
  		contadoresDYV[i]=contadorDivideYVenceras;
  		contadoresAux[i]=contadorMatrizAux;
	}
//	guardarResultadosEnCSV("resultados.csv",tamanos,contadoresDYV,contadoresAux,numArchivos);
	FILE *ap = fopen("DivyVen.csv","w");
	if(ap==NULL){
		printf("Error al abrir el archivo"); 
	}
	for(int i=2; i<MAX_SIZE; i*=2)
	{
		fprintf(ap,"%d,%d \n",tamano,contadorDivideYVenceras);
		fflush(ap);	
	}
	fclose(ap);
	
	
	
	
	
	return 0;
}
