
#include "ListaCSMemoria.h"

CSMemoria *M;

int main() {

    M = new CSMemoria();
    M->mostrar(0, 20);

	cin.get();
	return 0;
}
