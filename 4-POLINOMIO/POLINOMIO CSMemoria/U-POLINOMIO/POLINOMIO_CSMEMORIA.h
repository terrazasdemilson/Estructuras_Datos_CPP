//---------------------------------------------------------------------------

#ifndef POLINOMIO_CSMEMORIAH
#define POLINOMIO_CSMEMORIAH
//---------------------------------------------------------------------------

#include "UnitCSMemoria.h"

class Polinomio {

	private:
	//Atributos
		int ptrPoli;
		int nt;

	//Métodos
		int BuscarExponente(int exp);
		int BuscarTerminoN(int i);

	public:
		Polinomio();
		bool EsCero();
		int Grado();
		int coeficiente(int exp);
		void AsignarCoeficiente(int coef, int exp);
		void poner_termino(int coef, int exp);
		int numero_terminos();
		int exponente(int nroTer);

		void mostrar(int posX, int posY, int& antSize);

		void suma(Polinomio P1, Polinomio P2);
		void resta(Polinomio P1, Polinomio P2);
		void multiplicacion(Polinomio P1, Polinomio P2);

		float Evaluar(float x);
};

#endif
