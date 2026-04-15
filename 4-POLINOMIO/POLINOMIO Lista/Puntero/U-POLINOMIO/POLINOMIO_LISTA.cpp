//---------------------------------------------------------------------------

#pragma hdrstop

#include "POLINOMIO_LISTA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
Direccion Polinomio::buscarExponente(int exp)
{
	Direccion dir = Pol.siguiente(Pol.primero());
	if (!Pol.vacia()) {
		while (dir != Pol.siguiente(Pol.fin())) {
			if (Pol.recupera(dir) == exp) {
				return dir;
			}
			else
				dir = Pol.siguiente(Pol.siguiente(dir));
		}
	}
	return Pol.siguiente(Pol.fin());
}

Direccion Polinomio::buscarTerminoN(int i)
{
	if (!Pol.vacia()) {
		Direccion dir = Pol.primero();
		int numt = 1;

		while (numt != i) {
			numt++;
			dir = Pol.siguiente(Pol.siguiente(dir));
		}

		return dir;
	}
	else
		throw Exception("No existen términos.");
}

//---------------------------------------------------------------------------
Polinomio::Polinomio()
{
}

bool Polinomio::EsCero()
{
	return Pol.vacia();
}

int Polinomio::Grado()
{
	if (!Pol.vacia()) {
		Direccion dir = Pol.siguiente(Pol.primero());
		int maxG = Pol.recupera(dir);

		dir = Pol.siguiente(Pol.siguiente(dir));

		while (dir != Pol.siguiente(Pol.fin())) {
			if (Pol.recupera(dir) > maxG) {
				maxG = Pol.recupera(dir);
			}
			dir = Pol.siguiente(Pol.siguiente(dir));
		}

		return maxG;
	}
	else
		throw Exception("No existe ningún término en el polinomio.");
}

int Polinomio::coeficiente(int exp)
{
	Direccion dir = buscarExponente(exp);

	if (dir != Pol.siguiente(Pol.fin())) {
		return Pol.recupera(Pol.anterior(dir));
	}
	else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::AsignarCoeficiente(int coef, int exp)
{
	Direccion dir = buscarExponente(exp);

	if (dir != Pol.siguiente(Pol.fin())) {
		Direccion dirCoef = Pol.anterior(dir);
		Pol.modifica(dirCoef , coef);

		if (coef == 0) {
			Pol.suprime(dir);
			Pol.suprime(dirCoef);
		}
	}
	else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::poner_termino(int coef, int exp)
{
	if (coef != 0) {
		Direccion dirExp = buscarExponente(exp);

		if (dirExp != Pol.siguiente(Pol.fin())) {
			Direccion dirCoef = Pol.anterior(dirExp);
			Pol.modifica(dirCoef, Pol.recupera(dirCoef) + coef);
			if (Pol.recupera(dirCoef) == 0) {
				Pol.suprime(dirExp);
				Pol.suprime(dirCoef);
			}
		}
		else {
			Pol.inserta_ultimo(coef);
			Pol.inserta_ultimo(exp);
		}
	}
}

int Polinomio::numero_terminos()
{
	return Pol.LONGITUD()/2;
}

int Polinomio::exponente(int nroTer)
{
	Direccion dir = buscarTerminoN(nroTer);

	if (dir != Pol.siguiente(Pol.fin())) {
		return Pol.recupera(Pol.siguiente(dir));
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
	// Limpiar();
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
	// Limpiar();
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
	// Limpiar();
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
