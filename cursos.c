#include <stdio.h>
#include <stdbool.h>
#include "cursos.h"

/* Limpia el buffer de entrada tras un scanf fallido */
void limpiarBuffer(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Pide al usuario los datos de cada curso */
void ingresarCursos(curso_t cursos[], int *n) {
    int i;
    int cantidad;
    int leido;

    printf("=== INGRESO DE CURSOS ===\n");
    printf("Cuantos cursos desea registrar (1-%d)? ", N_CURSOS);
    leido = scanf("%d", &cantidad);

    while (leido != 1 || cantidad < 1 || cantidad > N_CURSOS) {
        limpiarBuffer();
        printf("Cantidad invalida. Ingrese un valor entre 1 y %d: ", N_CURSOS);
        leido = scanf("%d", &cantidad);
    }

    *n = cantidad;

    for (i = 0; i < *n; i++) {
        printf("\n--- Curso %d ---\n", i + 1);

        printf("Nombre del curso: ");
        scanf(" %49[^\n]", cursos[i].nombre);

        printf("Creditos (1.0 - 6.0): ");
        leido = scanf("%f", &cursos[i].creditos);
        while (leido != 1 || cursos[i].creditos < 1.0f || cursos[i].creditos > 6.0f) {
            limpiarBuffer();
            printf("Creditos invalidos. Ingrese un valor entre 1.0 y 6.0: ");
            leido = scanf("%f", &cursos[i].creditos);
        }

        printf("Nota (0.0 - 20.0): ");
        leido = scanf("%f", &cursos[i].nota);
        while (leido != 1 || cursos[i].nota < 0.0f || cursos[i].nota > 20.0f) {
            limpiarBuffer();
            printf("Nota invalida. Ingrese un valor entre 0.0 y 20.0: ");
            leido = scanf("%f", &cursos[i].nota);
        }

        cursos[i].estado = false;
    }
}

/* Calcula el estado de cada curso (aprobado o desaprobado) */
void calcularEstados(curso_t cursos[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        if (cursos[i].nota >= APROBADO) {
            cursos[i].estado = true;
        } else {
            cursos[i].estado = false;
        }
    }
}

/* Calcula el promedio aritmetico de las notas */
float promedioAritmetico(curso_t cursos[], int n) {
    int i;
    float suma = 0.0f;

    for (i = 0; i < n; i++) {
        suma = suma + cursos[i].nota;
    }

    return suma / n;
}

/* Calcula el promedio ponderado segun los creditos */
float promedioPonderado(curso_t cursos[], int n) {
    int i;
    float sumaNotas = 0.0f;
    float sumaCreditos = 0.0f;

    for (i = 0; i < n; i++) {
        sumaNotas = sumaNotas + (cursos[i].nota * cursos[i].creditos);
        sumaCreditos = sumaCreditos + cursos[i].creditos;
    }

    return sumaNotas / sumaCreditos;
}

/* Devuelve el indice de la mayor nota (en empate, el primero) */
int indiceNotaMax(curso_t cursos[], int n) {
    int i;
    int indice = 0;

    for (i = 1; i < n; i++) {
        if (cursos[i].nota > cursos[indice].nota) {
            indice = i;
        }
    }

    return indice;
}

/* Devuelve el indice de la menor nota (en empate, el primero) */
int indiceNotaMin(curso_t cursos[], int n) {
    int i;
    int indice = 0;

    for (i = 1; i < n; i++) {
        if (cursos[i].nota < cursos[indice].nota) {
            indice = i;
        }
    }

    return indice;
}

/* Cuenta cuantos cursos estan aprobados */
int contarAprobados(curso_t cursos[], int n) {
    int i;
    int contador = 0;

    for (i = 0; i < n; i++) {
        if (cursos[i].estado == true) {
            contador = contador + 1;
        }
    }

    return contador;
}

/* Cuenta cuantos cursos estan desaprobados */
int contarDesaprobados(curso_t cursos[], int n) {
    int i;
    int contador = 0;

    for (i = 0; i < n; i++) {
        if (cursos[i].estado == false) {
            contador = contador + 1;
        }
    }

    return contador;
}

/* Calcula el aporte ponderado de un curso (nota x creditos) */
float aportePonderado(curso_t curso) {
    return curso.nota * curso.creditos;
}

/* Suma los creditos de todos los cursos */
float totalCreditos(curso_t cursos[], int n) {
    int i;
    float suma = 0.0f;

    for (i = 0; i < n; i++) {
        suma = suma + cursos[i].creditos;
    }

    return suma;
}

/* Imprime el reporte tabulado con todos los resultados */
void mostrarReporte(curso_t cursos[], int n) {
    int i;
    int iMax;
    int iMin;

    iMax = indiceNotaMax(cursos, n);
    iMin = indiceNotaMin(cursos, n);

    printf("\n");
    printf("================================================================================\n");
    printf("                      REPORTE ACADEMICO SEMESTRAL\n");
    printf("================================================================================\n");
    printf("%-4s %-20s %-10s %-8s %-14s %-12s\n",
           "Nro", "Curso", "Creditos", "Nota", "Estado", "Aporte");
    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-4d %-20s %-10.1f %-8.2f %-14s %-12.2f\n",
               i + 1,
               cursos[i].nombre,
               cursos[i].creditos,
               cursos[i].nota,
               cursos[i].estado ? "Aprobado" : "Desaprobado",
               aportePonderado(cursos[i]));
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("RESUMEN\n");
    printf("Total de creditos       : %.1f\n", totalCreditos(cursos, n));
    printf("Promedio aritmetico     : %.2f\n", promedioAritmetico(cursos, n));
    printf("Cursos aprobados        : %d\n", contarAprobados(cursos, n));
    printf("Cursos desaprobados     : %d\n", contarDesaprobados(cursos, n));
    printf("Promedio ponderado      : %.2f\n", promedioPonderado(cursos, n));
    printf("================================================================================\n");
    printf("Mayor nota : %s (%.2f)\n", cursos[iMax].nombre, cursos[iMax].nota);
    printf("Menor nota : %s (%.2f)\n", cursos[iMin].nombre, cursos[iMin].nota);
    printf("================================================================================\n");
}
