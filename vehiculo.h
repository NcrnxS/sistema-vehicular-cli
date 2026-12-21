#ifndef VEHICULO_H
#define VEHICULO_H

#define MAX_VEHICULOS 100
#define TOTAL_REVISIONES 3

typedef struct {
	char placa[10];
	char cedula[10];
	int year_fabricacion;
	int tipo_vehiculo;
	float avaluo;
	int licencia_vigente;
	int revisiones[TOTAL_REVISIONES];
	float multas_pendientes;
	float total_pagado;
	int estado_matricula;
} Vehiculo;

int buscar_indice_placa(const Vehiculo lista[], int total, const char *placa_buscada);
int registrar_vehiculo(Vehiculo lista[], int *total, Vehiculo nuevo);
void actualizar_revisiones_vehiculo(Vehiculo *v, const int nuevas_revisiones[]);

#endif