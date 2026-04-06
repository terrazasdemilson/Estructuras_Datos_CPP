//---------------------------------------------------------------------------

#pragma hdrstop

#include "CONJUNTO_PUNTERO.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Conjunto::Conjunto()
{
	cant = 0;
	ptr_conj = nullptr;
}

bool Conjunto::vacio()
{
	return (cant == 0);
}

bool Conjunto::pertenece(int e)
{
	NodoC* pc = ptr_conj;
	while (pc != nullptr) {
		if (pc->dato == e) {
			return true;
		}
		pc = pc->sig;
	}

	return false;
}

void Conjunto::inserta(int e)
{
	if (!pertenece(e)) {
		NodoC* dir = new NodoC;
		if (dir != nullptr) {
			dir->dato = e;
			dir->sig = ptr_conj;
			ptr_conj = dir;
			cant++;
		}
		else
			throw Exception("ERROR: NO EXISTE ESPACIO EN MEMORIA");
	}
}

int Conjunto::cardinal()
{
	return cant;
}

int Conjunto::ordinal(int e)
{
	int resp = 1;
	NodoC* pc = ptr_conj;
	while (pc != nullptr) {
		if (pc->dato == e) {
			return resp;
		}
		resp++;
		pc = pc->sig;
	}
	throw Exception("El Elemento no pertenece al Conjunto");
}

void Conjunto::suprime(int e)
{
	if (vacio())
		throw Exception("ERROR: Conjunto vacio");

	NodoC* pc = ptr_conj;
	NodoC* ant;
	while (pc != nullptr && pc->dato != e) {
		ant = pc;
		pc = pc->sig;
	}

	if (pc != nullptr) {
		if (pc == ptr_conj)
			ptr_conj = pc->sig;

		else
			ant->sig = pc->sig;

		delete pc;
		cant--;
	} else
		throw Exception("El Elemento no pertenece al Conjunto");
}

int Conjunto::muestrea()
{
	if (cant > 0) {
		int lugar = rand() % cant + 1; // numero al azar >=1 y <= cant
		NodoC* pc = ptr_conj;
		while (lugar != 1) {
			lugar--;
			pc = pc->sig;
		}
		return pc->dato;
	} else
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
