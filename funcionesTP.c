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


char* normalizar(char* s)
{
    char* inicio = s;

    *s = A_MAYUSCULA(*s);
    s++;
    while (*s)
    {
        *s = A_MINUSCULA(*s);
        s++;
    }

    return inicio;
}


void convertirComaAPunto(char* cadena)
{
    while (*cadena != '\0')
    {
        if(*cadena == ',')
            *cadena = '.';

        cadena++;
    }

}


void mostrarRegiones()
{
    puts("////Seleccion de region////");
    puts("0 = Nacional");
    puts("1 = GBA");
    puts("2 = Pampeana");
    puts("3 = Cuyo");
    puts("4 = Noroeste");
    puts("5 = Noreste");
    puts("6 = Patagonia");
    puts("/////////////////////////");
}

void obtenerNombre(int region, char *nombreRegion)
{
    switch(region)
    {
        case 0:
            strcpy(nombreRegion, "Nacional");
            break;
        case 1:
            strcpy(nombreRegion, "GBA");
            break;
        case 2:
            strcpy(nombreRegion, "Pampeana");
            break;
        case 3:
            strcpy(nombreRegion, "Cuyo");
            break;
        case 4:
            strcpy(nombreRegion, "Noroeste");
            break;
        case 5:
            strcpy(nombreRegion, "Noreste");
            break;
        case 6:
            strcpy(nombreRegion, "Patagonia");
            break;
    }
}

int validarRegion()
{
    int region;
    int error = 0;
    do
    {
        if(error)
            puts("region invalida");
        printf("Ingrese nro de la region (0 a 6)\n");
        scanf("%d",&region);
        error = 1;

    }while(region>6 || region <0);

    return region;
}

float validarMonto(char* texto)
{
    double dato;

    puts(texto);
    scanf("%lf", &dato);
    while (dato<0)
    {
        puts("\nDATO INVALIDO\n");
        puts(texto);
        scanf("%lf", &dato);
    }
    
    return dato;
}

bool fechaMenor(Fecha desde, Fecha hasta)
{
    if(desde.anio < hasta.anio)   
        return true;
    else 
    {
        if(desde.anio == hasta.anio && desde.mes < hasta.mes)
        {  
            return true;
        }
        else 
            return false;
    }

}

bool fechasIguales(Fecha desde, Fecha hasta)
{
    return (desde.anio == hasta.anio && desde.mes == hasta.mes) ? true : false;
}

bool esFechaValida(int m, int a)
{
    return (a>1600 && a<2025 && m>=1 && m<= 12);
}

Fecha crearFecha(int m, int a)
{
    Fecha f={m,a};
    return f;
}

Fecha ingresarFecha(char* texto)
{
    int m,a;

    puts(texto);
    scanf("%d%d",&m,&a);
    while(!esFechaValida(m,a))
    {
        puts("Error fecha invalida. Ingrese nuevamente (m/a) ");
        scanf("%d%d",&m,&a);
    }

    return crearFecha(m,a);
}

void ajustarMonto(seriesIPC *datos, char* regiones[10], int cantReg)
{
    Fecha periodoDesde, periodoHasta;
    float monto;
    double indiceDesde = 0, indiceHasta = 0;
    int opcionRegion;


    /*MONTO*/
    monto = validarMonto("Ingrese el monto en pesos: ");

    /*REGION*/
    mostrarRegiones();
    opcionRegion = validarRegion();
    obtenerNombre(opcionRegion,*regiones);

    
    /*PERIODOS*/
    periodoDesde = ingresarFecha("Ingrese el periodo desde (MMAAAA): ");
    periodoHasta = ingresarFecha("Ingrese el periodo hasta (MMAAAA): ");
    while(!fechaMenor(periodoDesde,periodoHasta))
    {
        puts("Periodo mal ingresado(desde < hasta)");
        periodoDesde = ingresarFecha("Ingrese el periodo desde (MMAAAA): ");
        periodoHasta = ingresarFecha("Ingrese el periodo hasta (MMAAAA): ");
    }

    double montoAjustado = monto *(indiceHasta /indiceDesde);
    double variacion = (indiceHasta / indiceDesde - 1)*100;

    buscarIndice(opcionRegion,periodoDesde,periodoHasta,datos,cantReg,&indiceHasta,&indiceDesde);

    printf("//RESULTADO//\n");
    printf("Monto inicial: $%.2f\n", monto);
    printf("Monto ajustado: $%.2f\n", montoAjustado);
    printf("Variacion porcentual: %.2f%%\n", variacion);

}

int pedirDatos(char *texto)
{
    int n;
    puts(texto);
    scanf("%d", &n);

    return n;
}

void buscarIndice( int regionBuscada, Fecha periodoDesde, Fecha periodoHasta, seriesIPC *datos, int totalRegistros, double* indiceHasta, double* indiceDesde)
{
    int i;

   for (i = 0; i < totalRegistros; i++) 
   {
        if (strcmp(datos->desc, "Nivel general") == 0 &&
            *(datos->region) == regionBuscada)
            {

            if (!fechasIguales(datos->periodo,periodoDesde))
                *indiceDesde = datos->indiceICC;
            else if (!fechasIguales(datos->periodo,periodoHasta))
                *indiceHasta = datos->indiceICC;
        }
    }
}
