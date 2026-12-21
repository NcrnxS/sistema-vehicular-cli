#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "vehiculo.h"

#define USUARIO_VALIDO "admin"
#define CLAVE_VALIDA "1234"
#define MAX_INTENTOS_LOGIN 3

//Pantalla
void limpiar_pantalla(void);

//Login
int iniciar_sesion(char *usuario_activo);

//Menu y validaciones de opciones
void mostrar_menu_principal(const char *usuario_activo);


//Entrada de datos
int leer_entero_valido(const char *mensaje, int min, int max);
float leer_flotante_valido(const char *mensaje, float min);
void leer_cadena_valida(const char *mensaje, char *destino, int tipo);

Vehiculo capturar_datos_vehiculas(void);
void capturar_revisiones_tecnicas( int revisiones[]);


#endif
