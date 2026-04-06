//---------------------------------------------------------------------------

#pragma hdrstop

#include "ListaVector.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Lista::Lista()
{
	longitud = 0;
}

int Lista::fin()
{
	return longitud - 1;
}

int Lista::primero()
{
	return 0 - (longitud == 0);
}

int Lista::siguiente(int dir)
{
	dir++;
	if (dir == longitud || dir == 0)
		return NULOV;

	return dir;
}

int Lista::anterior(int dir)
{
	if (dir == NULOV)
		return NULOV;

	return dir - 1;
}

bool Lista::vacia()
{
	return (longitud == 0);
}

ElemL Lista::recupera(int dir)
{
	if (vacia())
		throw runtime_error("Lista Vacia");

	if (!(dir >= 0 && dir < longitud))
		throw runtime_error("ERROR: Direccion Fuera De Rango");

	return elementos[dir];
}

int Lista::LONGITUD()
{
	return longitud;
}

void Lista::inserta(int dir, ElemL elem)
{
	if (longitud == MAXV)
		throw runtime_error("Lista Llena");

	if (!(dir >= NULOV && dir < longitud))
		throw runtime_error("ERROR: Direccion fuera de rango");

	if (dir == NULOV)
		dir++;

	for (int i = longitud; i >= (dir + 1); i--)
		elementos[i] = elementos[i-1];

	elementos[dir] = elem;
	longitud++;
}

void Lista::inserta_primero(ElemL elem)
{
	if (longitud == MAXV)
		throw runtime_error("Lista Llena");

	for (int i = longitud; i >= 1; i--)
		elementos[i] = elementos[i-1];

	elementos[0] = elem;
	longitud++;
}

void Lista::inserta_ultimo(ElemL elem)
{
	if (longitud == MAXV)
		throw runtime_error("Lista Llena");

	elementos[longitud] = elem;
	longitud++;
}

void Lista::suprime(int dir)
{
	if (vacia())
		throw runtime_error("Lista Vacia");

	if (!(dir >= 0 && dir < longitud))
		throw runtime_error("ERROR: Direccion Fuera De Rango");

	longitud--;
	for (int i = dir; i < longitud; i++)
		elementos[i] = elementos[i+1];
}

void Lista::modifica(int dir, ElemL elem)
{
	if (longitud == 0)
		throw runtime_error("Lista Vacia");

	if (!(dir >= 0 && dir < longitud))
		throw runtime_error("ERROR: Direccion Fuera De Rango");

	elementos[dir] = elem;
}

int Lista::localiza(ElemL elem)
{
	int dir = primero();
	while (dir != NULOV) {
			if (recupera(dir) == elem)
				return dir;

			dir = siguiente(dir);
	}
	return NULOV;
}

void Lista::eliminaDato(ElemL elem)
{
	if (!vacia()) {
		int x = localiza(elem);
		while (x != NULOV) {
			suprime(x);
			x = localiza(elem);
		}
	}
	else
		throw runtime_error("Lista Vacia");
}

void Lista::anula()
{
	longitud = 0;
}

void Lista::mostrar()
{
	cout << "Lista <";
	for (int i = 0; i < longitud; i++) {
		cout << elementos[i];
		if (i != longitud - 1) {
			cout << ", ";
		}
	}
	cout << ">" << endl;
}

