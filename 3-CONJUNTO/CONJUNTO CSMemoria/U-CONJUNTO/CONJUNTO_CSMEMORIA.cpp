//---------------------------------------------------------------------------

#pragma hdrstop

#include "CONJUNTO_CSMEMORIA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Conjunto::Conjunto()
{
	cant = 0;
	ptrConj = NULO;
}

bool Conjunto::vacio()
{
	return (cant == 0);
}

bool Conjunto::pertenece(int e)
{
	int pc = ptrConj;
	while (pc != NULO) {
		if (M->obtener_dato(pc,"->dato") == e) {
			return true;
		}
		pc = M->obtener_dato(pc,"->sig");
	}

	return false;
}

void Conjunto::inserta(int e)
{
	if (!pertenece(e)) {
		int dir = M->new_espacio("dato,sig");
		if (dir != NULO) {
			M->poner_dato(dir,"->dato", e);
			M->poner_dato(dir,"->sig", ptrConj);
			ptrConj = dir;
			cant++;
		}
		else
			throw exception("ERROR: NO EXISTE ESPACIO EN MEMORIA");
	}
}

int Conjunto::cardinal()
{
	return cant;
}

int Conjunto::ordinal(int e)
{
	int resp = 1;
	int pc = ptrConj;
	while (pc != NULO) {
		if (M->obtener_dato(pc,"->dato") == e) {
			return resp;
		}
		resp++;
		pc = M->obtener_dato(pc,"->sig");
	}
	throw exception("El elemento no pertenece al Conjunto");
}

void Conjunto::suprime(int e)
{
	if (ptrConj == NULO)
		throw Exception("Conjunto Vacio");

	int pc = ptrConj;
	if (M->obtener_dato(pc,"->dato") == e) {
		ptrConj = M->obtener_dato(pc,"->sig");
		M->delete_espacio(pc);
		cant--;
	} else {
		int ant = pc;
		pc = M->obtener_dato(pc,"->sig");
		while (pc != NULO) {
			if (M->obtener_dato(pc,"->dato") == e) {
				M->poner_dato(ant,"->sig",M->obtener_dato(pc,"->sig"));
				M->delete_espacio(pc);
				cant--;
				pc = NULO;
			} else {
				ant = pc;
				pc = M->obtener_dato(pc,"->sig");
			}
		}
	}

}

int Conjunto::muestrea()
{
	if (cant > 0) {
		int lugar = rand() % cant + 1; // numero al azar >=1 y <= cant
		int pc = ptrConj;
		while (lugar != 1) {
			lugar--;
			pc = M->obtener_dato(pc,"->sig");
		}
		return M->obtener_dato(pc,"->dato");
	}
	else
		throw exception("ERROR: CONJUNTO VACIO");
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

