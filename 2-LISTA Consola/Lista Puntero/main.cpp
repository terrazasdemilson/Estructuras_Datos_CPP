
#include "ListaPuntero.h"

int main() {

	Lista *L = new Lista();

	L->inserta_primero(20);
	L->inserta_primero(50);
	L->inserta_ultimo(80);
	L->inserta(L->fin(), 70);

    L->mostrar();

	cin.get();
	return 0;
}
