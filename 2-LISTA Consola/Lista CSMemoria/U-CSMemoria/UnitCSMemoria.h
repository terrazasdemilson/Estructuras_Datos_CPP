//---------------------------------------------------------------------------

#ifndef UnitCSMemoriaH
#define UnitCSMemoriaH
//---------------------------------------------------------------------------
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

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

	public:
		CSMemoria();
		int new_espacio(string cadena);
		void delete_espacio(int dir);
		int espacio_disponible();
		int espacio_ocupado();
		void poner_dato(int dir, string cadena_id, Dato valor);
		Dato obtener_dato(int dir, string cadena_id);
		bool dir_libre(int dir);
		void mostrar(int pri, int ult);
};

//----------------------------
extern CSMemoria* M;	// Puntero a Memoria Global
						// para que cada proyecto trabaje con una misma memoria
//----------------------------

#endif
