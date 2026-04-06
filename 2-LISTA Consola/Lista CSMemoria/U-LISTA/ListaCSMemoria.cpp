//---------------------------------------------------------------------------
#pragma hdrstop

#include "ListaCSMemoria.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Lista::Lista()
{
	longitud = 0;
	ptrElementos = NULO;
}

int Lista::fin()
{
	int dirFin = ptrElementos;
	if (dirFin != NULO) {
		while (M->obtener_dato(dirFin,"->sig") != NULO)
			dirFin = M->obtener_dato(dirFin,"->sig");
	}
	return dirFin;
}

int Lista::primero()
{
	return ptrElementos;
}

int Lista::siguiente(int dir)
{
	if (dir == NULO)
		return NULO;
	return M->obtener_dato(dir,"->sig");
}

int Lista::anterior(int dir)
{
	if (dir == primero() || dir == NULO)
		return NULO;
	int ant = ptrElementos;
	while (M->obtener_dato(ant,"->sig") != dir)
		ant = M->obtener_dato(ant,"->sig");
	return ant;
}

bool Lista::vacia()
{
	return (longitud == 0);
}

ElemL Lista::recupera(int dir)
{
	if (vacia())
		throw runtime_error("Lista vacia");
	return M->obtener_dato(dir,"->elemento");
}

int Lista::LONGITUD()
{
	return longitud;
}

void Lista::inserta(int dir, ElemL elem)
{
	int x = M->new_espacio("elemento,sig");
	if (x != NULO) {
		M->poner_dato(x,"->elemento", elem);
		M->poner_dato(x,"->sig",dir);
		int ant = anterior(dir);
		if (ant == NULO)
			ptrElementos = x;
		else
			M->poner_dato(ant,"->sig",x);
		longitud++;
	} else
		throw runtime_error("No existe espacio en Memoria");
}

void Lista::inserta_primero(ElemL elem)
{
	int x = M->new_espacio("elemento,sig");
	if (x != NULO) {
		M->poner_dato(x,"->elemento",elem);
		M->poner_dato(x,"->sig",ptrElementos);
		longitud++;
		ptrElementos = x;
	} else
		throw runtime_error("No existe espacio en Memoria");
}

void Lista::inserta_ultimo(ElemL elem)
{
	int x = M->new_espacio("elemento,sig");
	if (x != NULO) {
		M->poner_dato(x,"->elemento",elem);
		M->poner_dato(x,"->sig",NULO);
		if (longitud != 0)
			M->poner_dato(fin(),"->sig",x);
		else
			ptrElementos = x;
		longitud++;
	} else
		throw runtime_error("No existe espacio en Memoria");
}

void Lista::suprime(int dir)
{
	if (longitud == 0)
		throw runtime_error("Lista Vacia");
	if (dir == ptrElementos) {
		ptrElementos = M->obtener_dato(ptrElementos,"->sig");
		M->delete_espacio(dir);
	} else {
		int ant = anterior(dir);
		M->poner_dato(ant,"->sig",siguiente(dir));
		M->delete_espacio(dir);
	}
	longitud--;
}

void Lista::modifica(int dir, ElemL elem)
{
	if (longitud == 0)
		throw runtime_error("Lista Vacia");
	M->poner_dato(dir,"->elemento",elem);
}

int Lista::localiza(ElemL elem)
{
	int dir = primero();
	while (dir != NULO) {
		ElemL e = recupera(dir);
		if (e == elem)
			return  dir;
		dir = siguiente(dir);
	}
	return NULO;
}

void Lista::eliminaDato(ElemL elem)
{
	if (!vacia()) {
		int dir = localiza(elem);
		while (dir != NULO) {
			suprime(dir);
			dir = localiza(elem);
		}
	}
	else
		throw runtime_error("Lista vacia");
}

void Lista::anula()
{
	while (!vacia())
		suprime(fin());
}

void Lista::mostrar()
{
	cout << "Lista <";

	int dir = ptrElementos;
	while (dir != NULO) {
		cout << M->obtener_dato(dir,"->elemento");
		dir = M->obtener_dato(dir,"->sig");
		if (dir != NULO) {
			cout << ", ";
		}
	}

	cout << ">" << endl;
}

void Lista::ordenar()
{
    if (longitud < 2) return; // Nada que ordenar

    // Usaremos un método burbuja adaptado a punteros
    bool huboCambio;
    do {
        huboCambio = false;
        int ant = NULO;            // anterior
        int act = ptrElementos;    // actual

        while (act != NULO && siguiente(act) != NULO) {
            int sig = siguiente(act);

            ElemL e1 = recupera(act);
            ElemL e2 = recupera(sig);

            if (e1 > e2) {
                // --- Intercambiar nodos act y sig ---
                if (ant == NULO) {
                    // el intercambio es en la cabeza
                    ptrElementos = sig;
                } else {
                    M->poner_dato(ant, "->sig", sig);
                }

                M->poner_dato(act, "->sig", siguiente(sig));
                M->poner_dato(sig, "->sig", act);

                // ahora 'sig' quedó antes que 'act'
                huboCambio = true;

                // avanzar punteros
                ant = sig;
            } else {
                // avanzar normalmente
                ant = act;
                act = sig;
            }
        }
    } while (huboCambio);
}


void Lista::eliminarPares()
{
    if (vacia()) return;

    int dir = primero();
    while (dir != NULO) {
        ElemL elemento = recupera(dir);

		// Nota: Como ElemL (Dato) es float, usamos un cast a int para el operador %
        if ((int)elemento % 2 == 0) {
            int aEliminar = dir;
            dir = siguiente(dir); // Avanzamos antes de eliminar
            suprime(aEliminar);   // Eliminamos el nodo
        } else {
            dir = siguiente(dir); // Avanzamos normalmente
        }
    }
}
