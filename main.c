#include <stdio.h>
#include <stdlib.h>
#include"../funcionesTP.h"
int main()
{
    char codificada[30] = "974149";
    Fecha f;
    decoFecha(codificada, &f);

    printf("orig: %s\n", codificada);
    printf("decodificada: %04d%02d\n", f.anio, f.mes);
    nombreMes(f, codificada);
    printf("%s\n", codificada);

    return 0;
}
