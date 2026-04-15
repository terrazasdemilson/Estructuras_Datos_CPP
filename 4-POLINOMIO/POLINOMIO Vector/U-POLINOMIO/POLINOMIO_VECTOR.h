//---------------------------------------------------------------------------

#ifndef POLINOMIO_VECTORH
#define POLINOMIO_VECTORH
//---------------------------------------------------------------------------
#include <string>
#include <vcl.h>

extern TCanvas* TC;
extern TColor clClear;

using namespace std;

const int MAX = 100;

class Polinomio {

	private:
		int VC[MAX];
		int VE[MAX];
		int nt;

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

		void suma(Polinomio &P1, Polinomio &P2);
		void resta(Polinomio &P1, Polinomio &P2);
		void multiplicacion(Polinomio &P1, Polinomio &P2);

		float Evaluar(float x);
};

#endif
