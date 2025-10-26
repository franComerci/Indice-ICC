#ifndef FUNCIONESTP_H_INCLUDED
#define FUNCIONESTP_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ERROR -1
#define MAX_REGION 10
#define MAX 10
#define ES_MAYUSCULA(c) (c>64 && c<=90)
#define ES_MINUSCULA(c) (c>96 && c<=122)
    #define A_MAYUSCULA(c) (ES_MINUSCULA(c) ? c-32 : c)
    #define A_MINUSCULA(c) (ES_MAYUSCULA(c) ? c+32 : c)


typedef struct{
int mes;
int anio;
}Fecha;

typedef struct{
char code[21];
char desc[31];
char clasificador[31];
double indiceICC;
double varMensualIPC;
double varAnualIPC;
char region[10];
Fecha periodo;
}seriesIPC;

int decoDigito(char n);
void decoFecha(const char *codificada, Fecha *f);
void nombreMes(Fecha f, char *cad);
char* normalizar(char* s);//agregada
void convertirComaAPunto(char* cadena);//punto
int validarRegion();
float validarMonto(char*);
Fecha ingresarFecha();
bool esFechaValida(int,int,int);
Fecha crearFecha(int,int,int);
void ajustarMonto(seriesIPC *datos, char* regiones[10], int cantReg);
void buscarIndice( int regionBuscada, Fecha periodoDesde, Fecha periodoHasta, seriesIPC *datos, int totalRegistros, double* indiceHasta, double* indiceDesde);




#endif