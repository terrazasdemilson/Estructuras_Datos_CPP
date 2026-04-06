//---------------------------------------------------------------------------

#pragma hdrstop

#include "CONJUNTO_LISTA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Conjunto::Conjunto()
{
	Elem = new Lista();
}

bool Conjunto::vacio()
{
	return Elem->vacia();
}

bool Conjunto::pertenece(int e)
{
	Direccion p = Elem->primero();
	while (p != Elem->siguiente(Elem->fin())) {
		if (Elem->recupera(p) == e) {
			return true;
		}
		p = Elem->siguiente(p);
	}

	return false;
}

void Conjunto::inserta(int e)
{
	if (!pertenece(e)) {
		Elem->inserta(Elem->primero(), e);
	}
}

int Conjunto::cardinal()
{
	return Elem->LONGITUD();
}

int Conjunto::ordinal(int e)
{
	int resp = 1;
	Direccion p = Elem->primero();
	while (p != Elem->siguiente(Elem->fin())) {
		if (Elem->recupera(p) == e) {
			return resp;
		}
		resp++;
		p = Elem->siguiente(p);
	}
	throw Exception("El Elemento no pertenece al Conjunto");
}

void Conjunto::suprime(int e)
{
	Direccion p = Elem->primero();
	while (p != Elem->siguiente(Elem->fin())) {
		if (Elem->recupera(p) == e) {
			Elem->suprime(p);
			p = Elem->fin();
		}
		p = Elem->siguiente(p);
	}
}

int Conjunto::muestrea()
{
	if (!Elem->vacia()) {
		int lugar = rand() % Elem->LONGITUD() + 1; // numero al azar >=1 y <= cant
		Direccion dir = Elem->primero();
		while (lugar != 1) {
			lugar--;
			dir = Elem->siguiente(dir);
		}
		return Elem->recupera(dir);
	}
	else
		throw Exception("ERROR: CONJUNTO VACIO");
}

void Conjunto::mostrar(int posX, int posY, AnsiString s)
{
	// Ajustes del Lienzo (Canvas)
	TC->Font->Size = 14;
	TC->Font->Color = clPurple;
	TC->Brush->Color = clClear;

    static int antSize = 0;

	// Borrar el anterior Conjunto dibujado
	TC->FillRect(Rect(posX, posY, posX + antSize, posY + TC->TextHeight(s)));

	// Almacenar Conjunto en una cadena
	s = s + " {";
	for (int i = 1; i <= cardinal(); i++) {
		int elem = muestrea();
		while (ordinal(elem) != i)
			elem = muestrea();

		s = s + " " + IntToStr(elem);
		if (i != cardinal()) s = s + " ,";
	}
	s = s + " }";

	// Dibujar el Conjunto
	TC->TextOut(posX, posY, s);

	// Obtener el ancho de dibujo del Conjunto
	antSize = TC->TextWidth(s);
}

