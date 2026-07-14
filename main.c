#include <stdio.h>
#include "cursos.h"

/* Programa principal: ingreso, calculo de estados y reporte */
int main(void) {
    curso_t cursos[N_CURSOS];
    int n;

    printf("========================================\n");
    printf("  SISTEMA DE REGISTRO ACADEMICO\n");
    printf("  Universidad Tecnologica del Peru\n");
    printf("========================================\n\n");

    ingresarCursos(cursos, &n);
    calcularEstados(cursos, n);
    mostrarReporte(cursos, n);

    return 0;
}
