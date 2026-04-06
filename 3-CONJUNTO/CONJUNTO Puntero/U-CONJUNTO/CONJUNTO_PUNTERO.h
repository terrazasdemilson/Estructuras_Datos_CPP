//---------------------------------------------------------------------------

#ifndef CONJUNTO_PUNTEROH
#define CONJUNTO_PUNTEROH
//---------------------------------------------------------------------------
#include <Vcl.Graphics.hpp>
#include <System.SysUtils.hpp>

extern TCanvas *TC;
extern TColor clClear;

struct NodoC {
	int dato;
	NodoC* sig;
};

class Conjunto {
	private:
		int cant;
		NodoC* ptr_conj;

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
