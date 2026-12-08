#include <stdio.h>
#include <string.h>
#include "interfaz.h"



int iniciar_sesion(char *usuario_activo){
    char usuario_ingresado[25];
    char clave_ingresada[25];
    int intentos=0;

    printf("==========================================\n");
    printf("   SISTEMA DE MATRICULACION VEHICULAR     \n");
    printf("            INICIO DE SESION              \n");
    printf("==========================================\n");
    
    while (intentos < MAX_INTENTOS_LOGIN) {
        printf("\nUsuario: ");
        scanf("%24s", usuario_ingresado);
        scanf("%*[^\n]");

        printf("Contrasena: ");
        scanf("%24s", clave_ingresada);
        scanf("%*[^\n]");

        if (strcmp(usuario_ingresado, USUARIO_VALIDO) == 0 &&
            strcmp(clave_ingresada, CLAVE_VALIDA) == 0) {
            strcpy(usuario_activo, usuario_ingresado);
            printf("\n[OK] Acceso concedido. Bienvenido, %s.\n\n", usuario_activo);
            return 1;
        }

        intentos++;
        printf("[ERROR] Credenciales incorrectas. Intentos restantes: %d\n", MAX_INTENTOS_LOGIN - intentos);
    }

    printf("\n[BLOQUEO] Maximo de intentos alcanzado. Saliendo...\n");
    return 0;
}

int leer_entero_valido(const char *mensaje, int min, int max) {
    int valor;
    int resultado_scanf;

    while (1) {
        printf("%s", mensaje);
        resultado_scanf = scanf("%d", &valor);
        scanf("%*[^\n]");

        if (resultado_scanf != 1) {
            printf("[ERROR] Entrada invalida. Debe ingresar un numero entero.\n");
        } else if (valor < min || valor > max) {
            printf("[ERROR] El valor debe estar entre %d y %d.\n", min, max);
        } else {
            return valor;
        }
    }
}

void mostrar_menu_principal(const char *usuario_activo) {
    printf("==========================================\n");
    printf(" MENU PRINCIPAL (Operador: %s)\n", usuario_activo);
    printf("==========================================\n");
    printf("1. Registrar vehiculo\n");
    printf("2. Registrar revisiones tecnicas (3 anuales)\n");
    printf("3. Calcular matricula y generar comprobante\n");
    printf("4. Buscar vehiculo por placa\n");
    printf("5. Listar vehiculos matriculados\n");
    printf("6. Salir\n");
}
