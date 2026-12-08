#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "vehiculo.h"

#define USUARIO_VALIDO "admin"
#define CLAVE_VALIDA "1234"
#define MAX_INTENTOS_LOGIN 3

//Login
int iniciar_sesion(char *usuario_activo);

//Menu y validaciones de opciones
void mostrar_menu_principal(const char *usuario_activo);
int leer_entero_valido(const char *mensaje, int min, int max);

#endif
