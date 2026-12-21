#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "interfaz.h"

void limpiar_pantalla(void) {
	fflush(stdout);
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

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
			limpiar_pantalla();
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
        scanf("%*[^\n]%*c");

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

//Entrada de datos
float leer_flotante_valido(const char *mensaje, float min){
    float valor;
    int resultado;

    while (1) {
        printf("%s", mensaje);
        resultado = scanf(" %f", &valor);
        scanf("%*[^\n]%*c");

        if (resultado != 1) {
            printf("[ERROR] Entrada invalida. Debe ingresar un valor numero.\n");
        } else if (valor < min || valor < min) {
            printf("[ERROR] El valor no puede ser menor a %.2f.\n", min);
        } else {
            return valor;
        }
    }
};

void leer_cadena_valida(const char *mensaje, char *destino, int tipo){
    int es_valida;
    int len;
    int leido;

    while (1){
        printf("%s", mensaje);

        if (tipo == 2) {
            leido = scanf(" %14[^\n]", destino);
        } else if (tipo == 3) {
            leido = scanf(" %9[^\n]", destino); 
        } else {
            leido = scanf(" %[^\n]", destino);
        }
        scanf("%*[^\n]%*c");

        if (leido!=1){
            printf("[ERROR]: Este campo no puede quedar vacio.\n");
            continue;
        }

        es_valida=1;
        len=strlen(destino);

        if (tipo==2){ //Cedula
            if (len!=10){
                printf("[ERROR]: La cedula solo debe tener exactamente 10 digitos.\n");
                es_valida=0;
            } else {
                for (int i=0; i<10;i++){
                    if (destino[i]<'0' || destino[i]>'9'){
                        printf("[ERROR] La cedula solo debe contener numeros.\n");
                        es_valida=0;
                        break;
                    }
                }
            }
        } else if (tipo == 3) { //placa
            if (len != 7 && len != 8) {
                printf("[ERROR] La placa debe tener formato ABC-1234 o ABC-123.\n");
                es_valida = 0;
            } else {
                for (int i = 0; i < 3; i++) {
                    if (destino[i] < 'A' || destino[i] > 'Z') {
                        es_valida = 0;
                    }
                }
                if (destino[3] != '-') {
                    es_valida = 0;
                }
                for (int i = 4; i < len; i++) {
                    if (destino[i] < '0' || destino[i] > '9') {
                        es_valida = 0;
                    }
                }
                if (es_valida == 0) {
                    printf("[ERROR] Formato invalido. Use mayusculas, guion y numeros (ej. PBA-1234).\n");
                }
            }
        }

        if (es_valida == 1) {
            return;
        }
    }

};

Vehiculo capturar_datos_vehiculas(void){
    Vehiculo v;

    printf("==========================================\n");
    printf(" REGISTRO DE NUEVO VEHICULO");
    printf("==========================================\n");

    leer_cadena_valida("Placa (Ej: PBA-3405): ", v.placa, 3);
    leer_cadena_valida("Cedula del propietario (10 digitos) ", v.cedula, 2);
    v.year_fabricacion= leer_entero_valido("Año de fabricacion (1950-2026): ", 1950, 2026);
    v.tipo_vehiculo = leer_entero_valido("Tipo (1: Liviano, 2: Pesado, 3: Moto): ", 1, 3);
    v.avaluo = leer_flotante_valido("Avaluo comercial ($): ", 1.0f);
    v.licencia_vigente = leer_entero_valido("Licencia vigente? (1: Si, 0: No): ", 0, 1);
    v.multas_pendientes = leer_flotante_valido("Multas pendientes previas ($): ", 0.0f);

    return v;
};

void capturar_revisiones_tecnicas(int revisiones[]) {
    printf("\n--- REGISTRO DE REVISIONES TECNICAS (3 ANUALES) ---\n");
    for (int i = 0; i < TOTAL_REVISIONES; i++) {
        printf("Revision #%d ", i + 1);
        revisiones[i] = leer_entero_valido("(1: Aprobada, 0: Reprobada): ", 0, 1);
    }
}