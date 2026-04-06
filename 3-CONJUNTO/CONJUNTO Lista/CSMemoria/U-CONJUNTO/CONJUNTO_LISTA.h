//---------------------------------------------------------------------------

#ifndef CONJUNTO_LISTAH
#define CONJUNTO_LISTAH
//---------------------------------------------------------------------------

#include "ListaCSMemoria.h"

class Conjunto {
	private:
		Lista* Elem;

	public:
		Conjunto();
		bool vacio();
		bool pertenece(int e);
		void inserta(int e);
		int cardinal();
		int ordinal(int e); //Busca el lugar que ocupa el elemento E en el Conjunto
		void suprime(int e);
		int muestrea();

		void mostrar(int posX, int posY, AnsiString s);
};

#endif
