#include "../funcionesTP.h"

int decoDigito(char n)
{
    switch(n)
    {
        case '7': return 0;
        case '4': return 1;
        case '9': return 2;
        case '8': return 3;
        case '0': return 4;
        case '6': return 5;
        case '1': return 6;
        case '3': return 7;
        case '2': return 8;
    }
    return ERROR;/*si no es un nro de 0 a 8*/
}

void decoFecha(const char *codificada, Fecha *f)
{
    char newFecha[7];
    char *decodificada = newFecha;
    int n;
    while(*codificada && decodificada - newFecha < 6)
    {
        n = decoDigito(*codificada);
        *decodificada = n + '0'; /*esto para que quede como char*/
        codificada++;
        decodificada++;
    }
    *decodificada = '\0';
    sscanf(newFecha, "%4d%2d", &f->anio, &f->mes);

}

void nombreMes(Fecha f, char *cad)
{
    char *meses[] = {
        "Enero", "Febrero", "Marzo", "Abril", "Mayo", "Junio",
        "Julio", "Agosto", "Septiembre", "Octubre", "Noviembre", "Diciembre"
    };
    char *mes;

    if(f.mes >= 1 && f.mes <= 12)
        mes = *(meses + (f.mes - 1));
    else
        puts("Mes invalido");

    sprintf(cad, "%s - %d", mes, f.anio);

}
