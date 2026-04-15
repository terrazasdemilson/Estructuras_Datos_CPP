//---------------------------------------------------------------------------

#pragma hdrstop

#include "POLINOMIO_PUNTERO.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
NodoP* Polinomio::buscarExponente(int exp)
{
	NodoP* Dir = ptrPoli;

	while (Dir != nullptr) {
		if (Dir->exp == exp) {
			return Dir;
		}
		Dir = Dir->sig;
	}

	return nullptr;
}

NodoP* Polinomio::buscarTerminoN(int I)
{
    NodoP* Dir = ptrPoli;
    int numt = 1;

    while (Dir != nullptr) {
        if (numt == I) {
            return Dir;
        }
        Dir = Dir->sig;
        numt++;
    }

    return nullptr;
}

//---------------------------------------------------------------------------

Polinomio::Polinomio()
{
	nt = 0;
	ptrPoli = nullptr;
}

bool Polinomio::EsCero()
{
	return (nt == 0);
}

int Polinomio::Grado() {
	if (ptrPoli == nullptr) {
		throw Exception("No existe ningún término en el polinomio.");
	}

	int MaxG = ptrPoli->exp;
	NodoP* Dir = ptrPoli->sig;

	while (Dir != nullptr) {
		if (Dir->exp > MaxG) {
			MaxG = Dir->exp;
		}
		Dir = Dir->sig;
	}

	return MaxG;
}

int Polinomio::coeficiente(int exp)
{
	NodoP* dir = buscarExponente(exp);

	if (dir != nullptr) {
		return dir->coef;
	}
	else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::AsignarCoeficiente(int coef, int exp)
{
	NodoP* dir = buscarExponente(exp);

	if (dir != nullptr) {
		dir->coef = coef;

		if (coef == 0) {
			// Lógica para eliminar el nodo `Dir`
			if (dir == ptrPoli) {
				ptrPoli = ptrPoli->sig;
			}
			else {
				NodoP* x = ptrPoli;
				while (x->sig != dir)
					x = x->sig;

				x->sig = dir->sig;
			}
			delete(dir);
			nt--;
		}
	}
	else
		throw Exception("No existe ese término en el polinomio.");
}

void Polinomio::poner_termino(int coef, int exp)
{
	if (coef != 0) {
		NodoP* existe = buscarExponente(exp);

		if (existe == nullptr) {
			NodoP* aux = new NodoP;

			if (aux != nullptr) {
				aux->coef = coef;
				aux->exp = exp;
				aux->sig = ptrPoli;
				ptrPoli = aux;
                int num = nt;
				nt++;
                num = nt;
			}
            else
				throw Exception("Error: no hay espacio en memoria.");
		}
        else {
			int nuevoCoef = existe->coef + coef;
			existe->coef = nuevoCoef;

			if (nuevoCoef == 0) {
				// Lógica para eliminar el nodo si `Nuevocoef` es 0
				if (existe == ptrPoli) {
					ptrPoli = ptrPoli->sig;
				}
				else {
					NodoP* x = ptrPoli;
					while (x->sig != existe)
						x = x->sig;

					x->sig = existe->sig;
				}

				delete existe;
				nt--;
			}
		}
	}
}

int Polinomio::numero_terminos()
{
	return nt;
}

int Polinomio::exponente(int NroTer)
{
	NodoP* dir = buscarTerminoN(NroTer);

	if (dir != nullptr) {
		return dir->exp;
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

void Polinomio::suma(Polinomio &P1, Polinomio &P2)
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

void Polinomio::resta(Polinomio &P1, Polinomio &P2)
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

void Polinomio::multiplicacion(Polinomio &P1, Polinomio &P2)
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

			int nuevocoef = co1 * co2;
			int nuevoEx = ex1 + ex2;

			poner_termino(nuevocoef, nuevoEx);
		}
	}
}

float Polinomio::Evaluar(float x)
{
	float r = 0;
	for (int i = 1; i <= numero_terminos(); i++) {
		int ex = exponente(i);
		int co = coeficiente(ex);
        r += co * pow(x,ex);
	}
	return r;
}
