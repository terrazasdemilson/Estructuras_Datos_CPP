//---------------------------------------------------------------------------

#ifndef UnitCSMemoriaH
#define UnitCSMemoriaH
//---------------------------------------------------------------------------
#include <string>
#include <stdlib.h>
#include <Vcl.h> // Para usar TCanvas, TColor y throw Exception()

using namespace std;

extern TCanvas *TC;	// Canvas global al que se le asignara Form->Canvas
extern TColor clClear; // Color para limpiar, se le asignara Form->Color

const int MAX = 32;
const int NULO = -1;

typedef float Dato;

struct NodoM {
	Dato dato;
	string id;
	int link;
};

class CSMemoria {
	private:
		NodoM MEM[MAX];
		int libre;

		// Metodos auxiliares para new_espacio(), poner_dato() y obtener_dato()
		int numero_ids(string cadena);
		string obtener_id(string cad, int num_id);
		void eliminar_flecha(string &cadena);

		// Metodos auxiliares para mostrar()
		void limpiarArea(int x, int y, int w, int h);
		void dibujarCabecera(int x, int y, int w, int h, int mid);
        void dibujarFilaMemoria(int index, int x, int y, int w, int h, int mid);

	public:
		CSMemoria();
		int new_espacio(string cadena);
		void delete_espacio(int dir);
		int espacio_disponible();
		int espacio_ocupado();
		void poner_dato(int dir, string cadena_id, Dato valor);
		Dato obtener_dato(int dir, string cadena_id);
		bool dir_libre(int dir);
		void mostrar(int pri, int ult, int posX = 300, int posY = 20);
										// define valores por defecto
										// se aplican si al llamar al metodo
										// no se introduce estos parametros
};

//----------------------------
extern CSMemoria* M;	// Puntero a Memoria Global
						// para que cada proyecto trabaje con una misma memoria
//----------------------------

#endif
