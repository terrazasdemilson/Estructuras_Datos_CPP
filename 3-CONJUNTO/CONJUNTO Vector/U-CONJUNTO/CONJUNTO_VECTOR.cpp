//---------------------------------------------------------------------------

#pragma hdrstop

#include "CONJUNTO_VECTOR.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Conjunto::Conjunto()
{
	cant = 0;
	for (int i = 0; i < MAXC; i++) {
		V[i] = 0;
	}
}

bool Conjunto::vacio()
{
	return (cant == 0);
}

bool Conjunto::pertenece(int e)
{
	return (V[e] == 1);
}

void Conjunto::inserta(int e)
{
	if (!pertenece(e)) {
		V[e] = 1;
		cant++;
	}
}

int Conjunto::cardinal()
{
	return cant;
}

int Conjunto::ordinal(int e)
{
	int resp = 1;
	for (int i = 0; i < MAXC; i++) {
		if (V[i] == 1) {
			if (i == e)
				return resp;

			resp++;
		}
	}
	throw Exception("El Elemento no pertenece al Conjunto");
}

void Conjunto::suprime(int e)
{
	if (V[e] == 1) {
		V[e] = 0;
		cant--;
	}
}

int Conjunto::muestrea()
{
	if (cant > 0) {
		int lugar = rand() % cant + 1; // numero al azar >=1 y <= cant
		int resp = 0;
		while (lugar != 0) {
			if (V[resp] == 1)
				lugar--;

			resp++;
		}
		return resp - 1;
	} else
		throw Exception("ERROR: CONJUNTO VACIO");
}

void Conjunto::mostrar(int posX, int posY, AnsiString s)
{
	// Ajustes del Lienzo (Canvas)
	TC->Font->Size = 14;
    TC->Font->Style = TFontStyles() << fsBold;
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
    TC->Font->Style = TFontStyles();
}
