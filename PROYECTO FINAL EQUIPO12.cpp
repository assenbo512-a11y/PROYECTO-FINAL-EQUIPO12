/* NUEVO PROGRAMA: CALCULADORA DE PROPIEDADES ELÉCTRICAS
   - Muestra el procedimiento paso a paso
   - Guarda resultados importantes en un archivo de texto
   - Dibuja una gráfica ASCII del resultado
   - Contiene: secuencial, condicionales, ciclos, arreglos,
     funciones, cadenas, estructuras, uniones y manejo de archivos
   Nota: No finaliza hasta que el usuario diga "ok" (se controlará externamente).
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTES 20
#define MAX_PROCEDIMIENTO 2000

// ----------------------
// ESTRUCTURAS Y UNIONES
// ----------------------

typedef struct {
    char tipo[64];                    // nombre del calculo
    double valores[MAX_COMPONENTES];  // valores ingresados
    int cantidad;                     // cantidad de valores
    double resultado;                 // resultado del calculo
    char procedimiento[MAX_PROCEDIMIENTO]; // texto con los pasos
} RegistroCalculo;

union ValorTemporal {
    int entero;
    float flotante;
    double doble;
};

// ----------------------
// PROTOTIPOS
// ----------------------
void menuPrincipal();
void calcularResistenciaSerie();
void calcularResistenciaParalelo();
void calcularCapacitanciaSerie();
void calcularCapacitanciaParalelo();
void calcularVoltajeOhm();
void guardarRegistro(const RegistroCalculo *r);
void mostrarGraficaASCII(double valor);
void limpiarBufferEntrada();

// ----------------------
// FUNCION PRINCIPAL
// ----------------------
int main(void) {
    printf("Bienvenido a la Calculadora de Propiedades Electricas (Nuevo)
");
    printf("Usa las opciones para calcular y ver procedimientos, resultados y guardar registros.

");

    menuPrincipal();

    return 0;
}

// ----------------------
// MENU
// ----------------------
void menuPrincipal() {
    int opcion = -1;

    while (opcion != 0) {
        printf("========================================
");
        printf("  MENU - Calculadora de Propiedades
");
        printf("========================================
");
        printf("1) Resistencia en serie
");
        printf("2) Resistencia en paralelo
");
        printf("3) Capacitancia en serie
");
        printf("4) Capacitancia en paralelo
");
        printf("5) Voltaje (Ley de Ohm)
");
        printf("0) Salir
");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida. Intente de nuevo.
");
            limpiarBufferEntrada();
            opcion = -1;
            continue;
        }

        switch (opcion) {
            case 1: calcularResistenciaSerie(); break;
            case 2: calcularResistenciaParalelo(); break;
            case 3: calcularCapacitanciaSerie(); break;
            case 4: calcularCapacitanciaParalelo(); break;
            case 5: calcularVoltajeOhm(); break;
            case 0: printf("Saliendo del programa.
"); break;
            default: printf("Opcion no valida.
"); break;
        }

        // Después de cada operación, preguntar si quiere continuar o terminar (control opcional)
        // En este flujo dejamos que el usuario regrese al menú.
        printf("
");
    }
}

// ----------------------
// UTILIDADES
// ----------------------
void limpiarBufferEntrada() {
    int c;
    while ((c = getchar()) != '
' && c != EOF) { }
}

// Guarda el registro en un archivo de texto (append)
void guardarRegistro(const RegistroCalculo *r) {
    FILE *f = fopen("resultado_calculo.txt", "a");
    if (!f) {
        printf("Error: no se pudo abrir el archivo para guardar.
");
        return;
    }

    fprintf(f, "----------------------------------------
");
    fprintf(f, "Tipo: %s
", r->tipo);
    fprintf(f, "Cantidad: %d
", r->cantidad);
    fprintf(f, "Resultado: %.6f
", r->resultado);
    fprintf(f, "Procedimiento:
%s
", r->procedimiento);
    fprintf(f, "----------------------------------------

");

    fclose(f);
    printf("Registro guardado en 'resultado_calculo.txt'
");
}

void mostrarGraficaASCII(double valor) {
    // Usa el valor absoluto y lo limita a 60 caracteres
    int barras = (int)fabs(valor);
    if (barras > 60) barras = 60;

    printf("Grafica ASCII (escala entera):
[");
    for (int i = 0; i < barras; ++i) putchar('#');
    for (int i = barras; i < 60; ++i) putchar(' ');
    printf("]  (%.6f)
", valor);
}

// ----------------------
// FUNCIONES DE CALCULO
// Cada función llena un RegistroCalculo con tipo, procedimiento, resultado y lo muestra al usuario
// ----------------------

void calcularResistenciaSerie() {
    RegistroCalculo r;
    strncpy(r.tipo, "Resistencia en serie", sizeof(r.tipo));
    r.tipo[sizeof(r.tipo)-1] = '
