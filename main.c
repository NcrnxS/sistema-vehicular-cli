#include <stdio.h>
#include "vehiculo.h"
#include "interfaz.h"
#include "persistencia.h"

#define YEAR_ACTUAL 2026

int main(void){
    char operador_activo[25];
    Vehiculo lista_vehiculos[MAX_VEHICULOS];
    int total_vehiculos = 0;
    int opcion=0;

    if (!iniciar_sesion(operador_activo)){
        return 0;
    }

    do {
        mostrar_menu_principal(operador_activo);
        opcion = leer_entero_valido("Seleccione una opcion: ", 1, 6);

        limpiar_pantalla();
        switch (opcion) {
            case 1: {
                Vehiculo nuevo=capturar_datos_vehiculas();
                int resultado=registrar_vehiculo(lista_vehiculos, &total_vehiculos, nuevo);

                if (resultado == 1) {
                    printf("\n[OK] Vehiculo %s registrado correctamente.\n\n", nuevo.placa);
                } else if (resultado == -1) {
                    printf("\n[ERROR] Ya existe un vehiculo con la placa %s.\n\n", nuevo.placa);
                } else if (resultado == -2) {
                    printf("\n[ERROR] Ya existe un vehiculo registrado con la cedula %s.\n\n", nuevo.cedula);
                } else {
                    printf("\n[ERROR] Capacidad maxima de vehiculos alcanzada.\n\n");
                }
                break;
            }
            case 2:
                if (total_vehiculos == 0) {
                    printf("\n[AVISO] No hay vehiculos registrados todavia.\n\n");
                    break;
                }

                char placa_buscar[10];
                leer_cadena_valida("\nIngrese la placa del vehiculo (ej. PBA-1234): ", placa_buscar, 3);
                int idx = buscar_indice_placa(lista_vehiculos, total_vehiculos, placa_buscar);
                
                if (idx == -1) {
                    printf("\n[ERROR] Vehiculo con placa %s no encontrado.\n\n", placa_buscar);
                } else {
                    int nuevas_rev[TOTAL_REVISIONES];
                    capturar_revisiones_tecnicas(nuevas_rev);
                    actualizar_revisiones_vehiculo(&lista_vehiculos[idx], nuevas_rev);
                    printf("\n[OK] Revisiones actualizadas para la placa %s.\n\n", lista_vehiculos[idx].placa);
                }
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
