#include <string.h>
#include "vehiculo.h"

int buscar_indice_placa(const Vehiculo lista[], int total, const char *placa_buscada){
    for (int i=0; i<total;i++){
        if (strcmp(lista[i].placa, placa_buscada)==0){
            return i;
        }
    }
    return -1;
};

int registrar_vehiculo(Vehiculo lista[], int *total, Vehiculo nuevo){
    if (*total>=MAX_VEHICULOS){
        return 0; //Capacidad maxima alcanzada
    }

    if (buscar_indice_placa(lista, *total, nuevo.placa) !=-1){
        return -1; //Placa duplicada
    }

    for (int i=0;i<TOTAL_REVISIONES; i++){
        nuevo.revisiones[i]=0;
    }
    nuevo.total_pagado=0.0f;
    nuevo.estado_matricula=0;

    lista[*total]=nuevo;
    (*total)++;
    return 1;
};

void actualizar_revisiones_vehiculo(Vehiculo *v, const int nuevas_revisiones[]){
    for (int i=0; i<TOTAL_REVISIONES;i++){
        v->revisiones[i]=nuevas_revisiones[i];
    }
};
