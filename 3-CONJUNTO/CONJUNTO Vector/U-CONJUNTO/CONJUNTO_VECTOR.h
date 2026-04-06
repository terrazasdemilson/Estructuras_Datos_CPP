//---------------------------------------------------------------------------

#ifndef CONJUNTO_VECTORH
#define CONJUNTO_VECTORH
//---------------------------------------------------------------------------
#include <Vcl.Graphics.hpp>
#include <System.SysUtils.hpp>

extern TCanvas *TC;
extern TColor clClear;

const int MAXC = 100;

class Conjunto {
	private:
		int V[MAXC];
		int cant;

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
