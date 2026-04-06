//---------------------------------------------------------------------------

#pragma hdrstop

#include "ListaPuntero.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Lista::Lista()
{
	longitud = 0;
	ptrElementos = nullptr;
}

Nodo* Lista::fin()
{
	Nodo* dirFin = ptrElementos;
	if (dirFin != nullptr) {
		while (dirFin->sig != nullptr)
			dirFin = dirFin->sig;
	}
	return dirFin;
}

Nodo* Lista::primero()
{
	return ptrElementos;
}

Nodo* Lista::siguiente(Nodo* dir)
{
	if (dir == nullptr)
		return nullptr;

	return dir->sig;
}

Nodo* Lista::anterior(Nodo* dir)
{
	if (dir == ptrElementos || dir == nullptr)
		return nullptr;

	Nodo* ant = ptrElementos;
	while (ant->sig != dir)
		ant = ant->sig;

	return ant;
}

bool Lista::vacia()
{
	return (longitud == 0);
}

ElemL Lista::recupera(Nodo* dir)
{
	if (vacia())
		throw runtime_error("Lista Vacia");
	else
		return dir->elemento;
}

int Lista::LONGITUD()
{
	return longitud;
}

void Lista::inserta(Nodo* dir, ElemL elem)
{
	Nodo* x = new Nodo();
	if (x != nullptr) {
		x->elemento = elem;
		x->sig = dir;

		Nodo* ant = anterior(dir);
		if (ant == nullptr)
			ptrElementos = x;
		else
			ant->sig = x;

		longitud++;
	} else
		throw runtime_error("No existe espacio en memoria");
}

void Lista::inserta_primero(ElemL elem)
{
	Nodo* x = new Nodo;
	if (x != nullptr) {
		x->elemento = elem;
		x->sig = ptrElementos;
		ptrElementos = x;
		longitud++;
	} else
		throw runtime_error("No existe espacio en memoria");
}

void Lista::inserta_ultimo(ElemL elem)
{
	Nodo* x = new Nodo;
	if (x != nullptr) {
		x->elemento = elem;
		x->sig = nullptr;

		if (longitud != 0)
			fin()->sig = x;
		else
			ptrElementos = x;

		longitud++;
	} else
		throw runtime_error("No existe espacio en memoria");
}

void Lista::suprime(Nodo* dir)
{
	if (longitud == 0)
		throw runtime_error("Lista Vacia");

	if (dir == ptrElementos) {
		ptrElementos = ptrElementos->sig;
		delete dir;
	} else {
		Nodo* ant = anterior(dir);
		ant->sig = siguiente(dir);
		delete dir;
	}
	longitud--;
}

void Lista::modifica(Nodo* dir, ElemL elem)
{
	if (vacia())
		throw runtime_error("Lista Vacia");

	dir->elemento = elem;
}

Nodo* Lista::localiza(ElemL elem)
{
	Nodo* dir = primero();
	while (dir != nullptr) {
		if (recupera(dir) == elem)
			return dir;

		dir = dir->sig;
	}

	return nullptr;
}

void Lista::eliminaDato(ElemL elem)
{
	Nodo* x = localiza(elem);
	while (x != nullptr) {
		suprime(x);
		x = localiza(elem);
	}
}

void Lista::anula()
{
	while (!vacia())
		suprime(fin());
}

void Lista::mostrar()
{
	cout << "Lista <";

	Nodo* dir = ptrElementos;
	while (dir != NULL) {
		cout << dir->elemento;
		dir = dir->sig;
		if (dir != NULL) {
			cout << ", ";
		}
	}

	cout << ">" << endl;
}
