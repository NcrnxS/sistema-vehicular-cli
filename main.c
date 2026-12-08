#include <stdio.h>
#include "vehiculo.h"
#include "interfaz.h"
#include "persistencia.h"

#define YEAR_ACTUAL 2026

int main(void){
    char operador_activo[25];
    int opcion=0;

    if (!iniciar_sesion(operador_activo)){
        return 0;
    }

    do {
        mostrar_menu_principal(operador_activo);
        opcion = leer_entero_valido("Seleccione una opcion: ", 1, 6);

        switch (opcion) {
            case 1:
                // Registrar vehiculo
                break;
            case 2:
                // Registrar revisiones tecnicas
                break;
            case 3:
                // Calcular matricula y generar comprobante .txt
                break;
            case 4:
                // Buscar por placa
                break;
            case 5:
                // Listar vehiculos
                break;
            case 6:
                printf("Datos guardados. Saliendo del sistema...\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}
