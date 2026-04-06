//---------------------------------------------------------------------------

#pragma hdrstop

#include "UnitCSMemoria.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

//---------------------- METODOS AUXILIARES -------------------------------
int CSMemoria::numero_ids(string cadena)
{
	int ids = 1, pos = cadena.find(',');

	if (cadena == "") {
		return 0;
	}

	while (pos >= 0){
		ids++;
		cadena.erase(0,pos+1);
		pos = cadena.find(',');
	}

	return ids;
}

string CSMemoria::obtener_id(string cad, int num_id)
{
	int pos = cad.find(',');

	if (pos < 0) {
		return cad;
	}

	int n = 1;
	while (n != num_id) {
		cad = cad.substr(pos+1);
		n++;
		pos = cad.find(',');
	}

	return cad.substr(0,pos);
}

void CSMemoria::eliminar_flecha(string &cadena)
{
	// Verificar si la cadena comienza con "->"
	if (cadena.substr(0, 2) == "->") {
		cadena.erase(0, 2);  // Elimina los primeros dos caracteres "->"

		if (cadena.empty())
			throw runtime_error("ID no especificado después de '->'");
	}
	else
		throw runtime_error("Símbolo '->' no encontrado al inicio de la cadena");
}

//--------------------------------------------------------------------------
//----------------------- METODOS PRINCIPALES ------------------------------
//--------------------------------------------------------------------------

CSMemoria::CSMemoria()
{
	for (int i = 0; i < MAX; i++) {
		MEM[i].link = i + 1;
		MEM[i].dato = 0;
		MEM[i].id = "";
	}
	MEM[MAX - 1].link = NULO;
	libre = 0;
}

int CSMemoria::new_espacio(string cadena)
{
	int cant = numero_ids(cadena);
	if (cant == 0)
		throw runtime_error("Ingrese IDs validos.");

    if (cant > espacio_disponible())
		throw runtime_error("No hay espacio suficiente.");

	int dir_ocupa = libre;
	int d = libre;
	for (int i = 1; i < cant; i++) {
		MEM[d].id = obtener_id(cadena, i);
		d = MEM[d].link;
	}
	libre = MEM[d].link;
	MEM[d].link = NULO;
	MEM[d].id = obtener_id(cadena, cant);

	return dir_ocupa;
}

void CSMemoria::delete_espacio(int dir)
{
	if (!dir_libre(dir)) {
		int x = dir;
		while (MEM[x].link != NULO)
			x = MEM [x].link;

		MEM[x].link = libre;
		libre = dir;
	}
	else
		throw runtime_error("Esa direccion ya está libre");
}

int CSMemoria::espacio_disponible()
{
	int x = libre;
	int c = 0;    // CONTADOR
	while (x != NULO){
		c++;
		x = MEM[x].link;
	}
	return c;
}

int CSMemoria::espacio_ocupado()
{
	int c = MAX;
	c = c - espacio_disponible();
	return c;
}

void CSMemoria::poner_dato(int dir, string cadena_id, Dato valor)
{
	int z = dir;
	eliminar_flecha(cadena_id);
	while (z != NULO) {
		if (MEM[z].id == cadena_id)
			   MEM[z].dato = valor;

		z = MEM[z].link;
	}
}

Dato CSMemoria::obtener_dato(int dir, string cadena_id)
{
	int z = dir;
	eliminar_flecha(cadena_id);
	while (z != NULO){
		if (MEM[z].id == cadena_id)
			return MEM[z].dato;

		z = MEM[z].link;
	}
	throw runtime_error("Direccion o ID incorrecto.");
}

bool CSMemoria::dir_libre(int dir)
{
	int x = libre;
	bool c = false;    // BANDERA
	while ((x != NULO) && (c == false)){
		if (x == dir) c = true;

		x = MEM[x].link;
	}
	return c;
}

void linea(int n)
{
    for (int i = 0; i < n; i++) cout << '-';
    cout << endl;
}

void CSMemoria::mostrar(int pri, int ult)
{
    if (ult >= MAX)
        ult = MAX - 1;

    int cn = ult - pri + 1;

    // Anchos de columnas (puedes ajustarlos)
    const int W_DIR    = 5;
    const int W_DATO   = 10;
    const int W_ID     = 14;
    const int W_LINK   = 6;
    const int W_ESTADO = 8;

    int totalWidth = W_DIR + W_DATO + W_ID + W_LINK + W_ESTADO + 6;

    linea(totalWidth);
    cout << left
         << setw(W_DIR)    << "DIR"    << "|"
         << setw(W_DATO)   << "DATO"   << "|"
         << setw(W_ID)     << "ID"     << "|"
         << setw(W_LINK)   << "LINK"   << endl;
    linea(totalWidth);

    for (int i = 0; i < cn; i++) {
        int dir_actual = pri + i;

        Dato dato = MEM[dir_actual].dato;
        string id = MEM[dir_actual].id;
        int link = MEM[dir_actual].link;

        // Truco: limitar tamaño del ID
        if (id.length() > W_ID - 1)
            id = id.substr(0, W_ID - 2) + ".";

        cout << left
             << setw(W_DIR)    << dir_actual << "|"
             << setw(W_DATO)   << dato       << "|"
             << setw(W_ID)     << id         << "|"
             << setw(W_LINK)   << link       << endl;
    }

    linea(totalWidth);
    cout << "LIBRE = " << libre << endl;
    linea(totalWidth);
}


