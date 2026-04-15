//---------------------------------------------------------------------------

#pragma hdrstop

#include "POLINOMIO_VECTOR.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------

Polinomio::Polinomio()
{
	nt = 0;
}

bool Polinomio::EsCero()
{
	return (nt == 0);
}

int Polinomio::Grado()
{
	if (nt > 0) {
		int maxG = VE[0];

		for (int i = 1; i < nt; i++) {
			if (VE[i] > maxG) maxG = VE[i];
		}

		return maxG;
	}
	else
		throw Exception("No existe ningún término en el polinomio.");
}

int Polinomio::coeficiente(int exp)
{
	if (exp <= Grado()) {
		for (int i = 0; i < nt; i++) {
			if (VE[i] == exp)
				return VC[i];
		}
		throw Exception("El termino no existe");
	}
	else
		throw Exception("El termino no coincide con el grado del polinomio.");
}

void Polinomio::AsignarCoeficiente(int coef, int exp)
{
	int lug = -1;
	for (int i = 0; i < nt; i++) {
		if (VE[i] == exp) lug = i;
	}

	if (lug != -1) {
		VC[lug] = coef;
		if (VC[lug] == 0) {
			for (int i = lug; i < nt-1; i++) {
				VE[i] = VE[i+1];
				VC[i] = VC[i+1];
			}
			nt--;
		}
	}
	else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::poner_termino(int coef, int exp)
{
	if (coef != 0) {
		int lug = -1;
		for (int i = 0; i < nt; i++) {
			if (VE[i] == exp) lug = i;
		}

		if (lug != -1) {
			VC[lug] += coef;

			if (VC[lug] == 0) {
				for (int i = lug; i < nt-1; i++) {
					VE[i] = VE[i+1];
					VC[i] = VC[i+1];
				}
				nt--;
			}
		}
		else {
			nt++;
			VC[nt-1] = coef;
			VE[nt-1] = exp;
		}
	}
}

int Polinomio::numero_terminos()
{
	return nt;
}

int Polinomio::exponente(int nroTer)
{
	if (nroTer >= 1 && nroTer <= nt) {
		return VE[nroTer-1];
	}
	else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::mostrar(int posX, int posY, int& antSize)
{
	TC->Font->Size = 16;
	TC->Font->Color = clBlack;

	int alto = TC->TextHeight("0");

	TC->Brush->Color = clClear;
	TC->FillRect(Rect(posX, posY, posX + antSize, posY + alto));

	AnsiString pol = "P(X) = ";
	if (!EsCero()) {
		int exp = exponente(1);
		int coef = coeficiente(exp);

		pol += IntToStr(coef) + "X^" + IntToStr(exp);

		for (int i = 2; i <= numero_terminos(); i++) {
			exp = exponente(i);
			coef = coeficiente(exp);

			if (coef > 0)
				pol += " + "+IntToStr(coef)+"X^"+IntToStr(exp);
			else
				pol += " - "+IntToStr(-coef)+"X^"+IntToStr(exp);
		}
	} else
		pol += "0";

	TC->TextOut(posX, posY, pol);
	antSize = TC->TextWidth(pol);
}

void Polinomio::suma(Polinomio& P1, Polinomio& P2)
{
	// Poner polinomio en 0 (limpiar el polinomio actual)
	while (!EsCero()) {
		poner_termino(-coeficiente(exponente(1)), exponente(1));
	}

	for (int i = 1; i <= P1.numero_terminos(); ++i) {
		int ex = P1.exponente(i);
		int co = P1.coeficiente(ex);
		poner_termino(co, ex);
	}

	for (int i = 1; i <= P2.numero_terminos(); ++i) {
		int ex = P2.exponente(i);
		int co = P2.coeficiente(ex);
		poner_termino(co, ex);
	}
}

void Polinomio::resta(Polinomio& P1, Polinomio& P2)
{
	// Poner polinomio en 0 (limpiar el polinomio actual)
	while (!EsCero()) {
		poner_termino(-coeficiente(exponente(1)), exponente(1));
	}

	for (int i = 1; i <= P1.numero_terminos(); ++i) {
		int ex = P1.exponente(i);
		int co = P1.coeficiente(ex);
		poner_termino(co, ex);
	}

	for (int i = 1; i <= P2.numero_terminos(); ++i) {
		int ex = P2.exponente(i);
		int co = P2.coeficiente(ex) * -1;
		poner_termino(co, ex);
	}
}

void Polinomio::multiplicacion(Polinomio& P1, Polinomio& P2)
{
	// Poner polinomio en 0 (limpiar el polinomio actual)
	while (!EsCero()) {
		poner_termino(-coeficiente(exponente(1)), exponente(1));
	}

	for (int i = 1; i <= P1.numero_terminos(); ++i) {
		int ex1 = P1.exponente(i);
		int co1 = P1.coeficiente(ex1);

		for (int j = 1; j <= P2.numero_terminos(); ++j) {
			int ex2 = P2.exponente(j);
			int co2 = P2.coeficiente(ex2);

			int nuevoCoef = co1 * co2;
			int nuevoEx = ex1 + ex2;

			poner_termino(nuevoCoef, nuevoEx);
		}
	}
}
