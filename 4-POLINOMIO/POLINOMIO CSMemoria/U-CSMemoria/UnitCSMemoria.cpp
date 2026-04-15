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
			throw Exception("ID no especificado después de '->'");
	}
	else
		throw Exception("Símbolo '->' no encontrado al inicio de la cadena");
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
		throw Exception("Ingrese IDs validos.");

    if (cant > espacio_disponible())
		throw Exception("No hay espacio suficiente.");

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
		throw Exception("Esa direccion ya está libre");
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
	throw Exception("Direccion o ID incorrecto.");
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

//------------------ METODOS AUXILIARES (PARA MOSTRAR) ----------------------

void CSMemoria::limpiarArea(int x, int y, int w, int h)
{
	TC->Brush->Color = clClear;
	TC->FillRect(Rect(x, y, x + w + 2, y + h));
}

void CSMemoria::dibujarCabecera(int x, int y, int w, int h, int mid)
{
	SetTextAlign(TC->Handle, TA_CENTER);
	// Opcional: Negrita para títulos
	TC->Font->Style = TFontStyles() << fsBold;
	string headers[] = {"DIR", "DATO", "ID", "LINK"};
	for(int i = 0; i < 4; i++) {
		TC->TextOut(x + (w * i) + mid, y, headers[i].c_str());
	}
	// Quitar negrita
	TC->Font->Style = TFontStyles();
}

void CSMemoria::dibujarFilaMemoria(int index, int x, int y, int w, int h, int mid)
{
	TColor rojo   = TColor(0x6060FF); // Rojo
	TColor naranja  = TColor(0x60A0FF); // Naranja
	TColor amarillo   = TColor(0x80FFFF); // Amarillo
	// Colores por columna
	TColor colores[] = {clClear, amarillo, naranja, rojo};
	// Dibujar fondos y datos por columna
	for (int j = 0; j < 4; j++) {
		TC->Brush->Color = colores[j];
		TC->Brush->Style = bsSolid;
		TC->Rectangle(x + (w * j), y, x + (w * (j + 1)) + 1, y + h + 1);
		TC->Brush->Style = bsClear;
		AnsiString texto;
        switch(j) {
			case 0: texto = IntToStr(index); break;
            case 1: texto = FloatToStr(MEM[index].dato); break;
			case 2: texto = MEM[index].id.c_str(); break;
			case 3: texto = IntToStr(MEM[index].link); break;
		}
		TC->TextOut(x + (w * j) + mid, y, texto);
	}
}

void CSMemoria::mostrar(int pri, int ult, int posX, int posY)
{
    // Validar el rango solicitado para evitar desbordamientos
    if (ult >= MAX) ult = MAX - 1;
    if (pri < 0) pri = 0;

	// 1. Configuración de dimensiones
	TC->Font->Size = 10;
	TC->Font->Style = TFontStyles();
    TC->Font->Color = clBlack;
    int charW = TC->TextWidth("0");
    int w = charW * 10;
    int h = TC->TextHeight("0");
    int mid = w / 2;
    int separacionTablas = (w * 4) + 50;

    // Limpiar el área de trabajo
    limpiarArea(posX, posY - h - 5, (w * 4) * 2 + 60, h * (MAX + 5));

    // 2. Mapear qué direcciones están en la lista de LIBRES
    bool esLibre[MAX];
    for (int i = 0; i < MAX; i++) esLibre[i] = false;

    int auxLibre = libre;
    int cantLibresTotales = 0;
    while (auxLibre != NULO) {
        esLibre[auxLibre] = true;
        cantLibresTotales++;
        auxLibre = MEM[auxLibre].link;
    }

	// --- RENDERIZADO DE TABLA LIBRE ---
	AnsiString MNA = "MEMORIA ";
	MNA += getenv("INICIALES");
	TC->Font->Style = TFontStyles() << fsBold;
	TC->TextOut(posX + w, posY - h - 5, MNA + " LIBRE");
	dibujarCabecera(posX, posY, w, h, mid);

    int filaL = 0;
    for (int i = pri; i <= ult; i++) { // Filtro por rango pri - ult
        if (esLibre[i]) {
            dibujarFilaMemoria(i, posX, posY + h * (filaL + 1), w, h, mid);
            filaL++;
        }
    }

	// --- UBICACIÓN DE "LIBRE = X" ---
    TC->Brush->Style = bsClear;
    TC->Font->Style = TFontStyles();
	AnsiString L = "LIBRE = " + IntToStr(libre);

    // posX + w es el límite entre la primera (DIR) y segunda (DATO) columna
    TC->TextOut(posX + w, posY + h * (filaL + 2), L);

    // --- RENDERIZADO DE TABLA OCUPADA ---
    // Solo aparece si hay direcciones que NO están en la lista de libres
    if (cantLibresTotales < MAX) {
        int posX_Ocupada = posX + separacionTablas;

        TC->Font->Style = TFontStyles() << fsBold;
        TC->TextOut(posX_Ocupada + (w * 2), posY - h - 5, MNA + " OCUPADA");
        dibujarCabecera(posX_Ocupada, posY, w, h, mid);

        int filaO = 0;
        for (int i = pri; i <= ult; i++) { // Filtro por rango pri - ult
            if (!esLibre[i]) {
                dibujarFilaMemoria(i, posX_Ocupada, posY + h * (filaO + 1), w, h, mid);
                filaO++;
            }
        }
	}

	// Volver alineado de texto a la normalidad
	SetTextAlign(TC->Handle, TA_LEFT);
}


/*
void CSMemoria::mostrar(int pri, int ult, int posX, int posY)
{
	if (ult >= MAX) ult = MAX - 1;
	int numCeldas = ult - pri + 1;

	// 1. Configuración de dimensiones y pincel
	int charW = TC->TextWidth("0");
	int w = charW * 10; // Ancho de columna
	int h = TC->TextHeight("0");
	int mid = w / 2;

	// 2. Limpieza del área (Refactorizado en sub-proceso lógico)
	limpiarArea(posX, posY, w * 4, h * (numCeldas + 4));

	// 3. Dibujar Encabezados
	dibujarCabecera(posX, posY, w, h, mid);

	// 4. Dibujar Cuerpo (Iteración de la memoria)
	for (int i = 0; i < numCeldas; i++) {
		int indiceActual = pri + i;
		int currentY = posY + h * (i + 1);

		dibujarFilaMemoria(indiceActual, posX, currentY, w, h, mid);
	}

	// 5. Dibujar Estado Global (LIBRE)
	TC->Brush->Style = bsClear;
	AnsiString L = "LIBRE = " + IntToStr(libre);
	SetTextAlign(TC->Handle, TA_CENTER);
	TC->TextOut(posX + mid, posY + h * (numCeldas + 2), L);
	SetTextAlign(TC->Handle, TA_LEFT);
}
*/

