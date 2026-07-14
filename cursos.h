#ifndef CURSOS_H
#define CURSOS_H

#include <stdbool.h>

#define N_CURSOS 10
#define NOMBRE_MAX 50
#define APROBADO 12.0f

/* Estructura de un curso */
typedef struct {
    char nombre[NOMBRE_MAX];
    float creditos;
    float nota;
    bool estado;
} curso_t;

/* Prototipos de funciones */
void ingresarCursos(curso_t cursos[], int *n);
void calcularEstados(curso_t cursos[], int n);
float promedioAritmetico(curso_t cursos[], int n);
float promedioPonderado(curso_t cursos[], int n);
int indiceNotaMax(curso_t cursos[], int n);
int indiceNotaMin(curso_t cursos[], int n);
int contarAprobados(curso_t cursos[], int n);
int contarDesaprobados(curso_t cursos[], int n);
float aportePonderado(curso_t curso);
float totalCreditos(curso_t cursos[], int n);
void mostrarReporte(curso_t cursos[], int n);

#endif
