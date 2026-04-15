//---------------------------------------------------------------------------

#ifndef POLINOMIO_LISTAH
#define POLINOMIO_LISTAH
//---------------------------------------------------------------------------
#include "ListaCSMemoria.h"

class Polinomio {

	private:
		//Atributos
			Lista Pol;

		//Métodos
			Direccion buscarExponente(int exp);
			Direccion buscarTerminoN(int i);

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


/*       Copiar Y Pegar en el CPP del FORM

void Polinomio::Mostrar()
{
	int posX = 300;
	int posY = 20;
	TCanvas *Canvas = Form1->Canvas;
	Canvas->Font->Size = 16;
	Canvas->Font->Color = clBlack;
	int ancho = Canvas->TextWidth("P(X) = ");
	int alto = Canvas->TextHeight("0");
	Canvas->Pen->Style = psClear;
	Canvas->Brush->Color = Form1->Color;
	Canvas->Rectangle(posX, posY, Form1->Width, posY + alto);

	Canvas->Pen->Style = psSolid;

	if (!EsCero()) {
		int Coef = Coeficiente(Exponente(1));
		int Exp = Exponente(1);
		AnsiString Pol = "P(X) = " + IntToStr(Coef) + "X^" + IntToStr(Exp);

		for (int i = 2; i <= Numero_Terminos(); i++) {
			Coef = Coeficiente(Exponente(i));
			Exp = Exponente(i);

			if (Coef > 0) {
				Pol = Pol + " + "+IntToStr(Coef)+"X^"+IntToStr(Exp);
			}
			else {
				Pol = Pol + " - "+IntToStr(-Coef)+"X^"+IntToStr(Exp);
			}

		}

		Canvas->TextOut(posX, posY, Pol);
	}

	else {
		Canvas->TextOut(posX, posY, "P(X) = 0");
	}
}

*/

#endif
