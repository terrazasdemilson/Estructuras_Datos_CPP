//---------------------------------------------------------------------------

#pragma hdrstop

#include "POLINOMIO_CSMEMORIA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
int Polinomio::BuscarExponente(int exp)
{
	int dir = ptrPoli;

	while (dir != NULO) {
		if (M->obtener_dato(dir,"->exp") == exp) {
			return dir;
		}
		dir = M->obtener_dato(dir,"->sig");
	}

	return NULO;
}

int Polinomio::BuscarTerminoN(int i)
{
	int dir = ptrPoli;
	int num = 1;

	while (dir != NULO) {
		if (num == i) {
			return dir;
		}
		dir = M->obtener_dato(dir,"->sig");
		num++;
	}

	return NULO;
}

//---------------------------------------------------------------------------

Polinomio::Polinomio()
{
	nt = 0;
	ptrPoli = NULO;
}

bool Polinomio::EsCero()
{
	return (nt == 0);
}

int Polinomio::Grado()
{
	if (ptrPoli == NULO)
		throw Exception("No existe ningún término en el polinomio.");

	int maxG = M->obtener_dato(ptrPoli,"->exp");
	int dir = M->obtener_dato(ptrPoli,"->sig");

	while (dir != NULO) {
		int exp = M->obtener_dato(dir,"->exp");
		if (exp > maxG) {
			maxG = exp;
		}
		dir = M->obtener_dato(dir,"->sig");
	}

	return maxG;
}

int Polinomio::coeficiente(int exp)
{
	int dir = BuscarExponente(exp);

	if (dir != NULO) {
		return M->obtener_dato(dir,"->coef");
	} else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::AsignarCoeficiente(int coef, int exp)
{
	int dir = BuscarExponente(exp);

	if (dir != NULO) {
		M->poner_dato(dir,"->coef", coef);

		if (coef == 0) {
			// Lógica para eliminar el nodo `dir`
			if (dir == ptrPoli) {
				ptrPoli = M->obtener_dato(ptrPoli,"->sig");
			} else {
				int x = ptrPoli;
				while (M->obtener_dato(x,"->sig") != dir)
					x = M->obtener_dato(x,"->sig");

				M->poner_dato(x,"->sig", M->obtener_dato(dir,"->sig"));
			}
			M->delete_espacio(dir);
			nt--;
		}
	} else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::poner_termino(int coef, int exp)
{
	if (coef != 0) {
		int existe = BuscarExponente(exp);

		if (existe == NULO) {
			int aux = M->new_espacio("coef,exp,sig");

			if (aux != NULO) {
				M->poner_dato(aux,"->coef", coef);
				M->poner_dato(aux,"->exp", exp);
				M->poner_dato(aux,"->sig", ptrPoli);
				ptrPoli = aux;
				nt++;
			} else
				throw Exception("Error: no hay espacio en memoria.");

		} else {
			int nuevoCoef = M->obtener_dato(existe,"->coef") + coef;
			M->poner_dato(existe,"->coef", nuevoCoef);

			if (nuevoCoef == 0) {
				// Lógica para eliminar el nodo si `nuevoCoef` es 0
				if (existe == ptrPoli)
					ptrPoli = M->obtener_dato(ptrPoli,"->sig");
				else {
					int x = ptrPoli;
					while (M->obtener_dato(x,"->sig") != existe)
						x = M->obtener_dato(x,"->sig");

					M->poner_dato(x,"->sig", M->obtener_dato(existe,"->sig"));
				}

				M->delete_espacio(existe);
				nt--;
			}
		}
	}
}

int Polinomio::numero_terminos()
{
	return nt;
}

int Polinomio::exponente(int nroTer)
{
	int dir = BuscarTerminoN(nroTer);

	if (dir != NULO) {
		return M->obtener_dato(dir,"->exp");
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

void Polinomio::suma(Polinomio P1, Polinomio P2)
{
	// Limpiar Polinomio actual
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

void Polinomio::resta(Polinomio P1, Polinomio P2)
{
	// Limpiar Polinomio actual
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

void Polinomio::multiplicacion(Polinomio P1, Polinomio P2)
{
	// Limpiar Polinomio actual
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
			int nuevoExp = ex1 + ex2;

			poner_termino(nuevoCoef, nuevoExp);
		}
	}
}

float Polinomio::Evaluar(float x)
{
	float r = 0;
	for (int i = 1; i <= numero_terminos(); i++) {
		int exp = exponente(i);
		int coef = coeficiente(exp);
		r = r + coef * pow(x, exp);
	}
	return r;
}
