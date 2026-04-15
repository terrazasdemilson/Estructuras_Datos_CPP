//---------------------------------------------------------------------------

#ifndef ALGORITMOS_con_POLINOMIOH
#define ALGORITMOS_con_POLINOMIOH
//---------------------------------------------------------------------------

#include "POLINOMIO_PUNTERO.h"

//---------------------------------------------------------------------------

// ALGORITMOS USANDO LA UNIDAD (CLASE) POLINOMIO

const int EjeX = 1000, EjeY = 300;
const int scale = 30;
const int cm = 8;

void Derivar(Polinomio &Pol);
void Derivar2(Polinomio &Pol, Polinomio &P1);
void Mostrar_Integral(Polinomio &Pol);
AnsiString Truncar_Cad(float num, int cifras);
void EjeCartesiano();
void Graficar_Polinomio(Polinomio &Pol);
float AbsolutoF(float e);
float Biseccion(Polinomio &P1, float a, float b);
void Interseccion(Polinomio &P1, Polinomio &P2);

float Area(Polinomio P, float a, float b);

#endif
