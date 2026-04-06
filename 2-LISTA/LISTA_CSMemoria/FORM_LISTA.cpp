//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FORM_LISTA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
//-------------------------- OBJETOS GLOBALES ------------------------------
TForm1 *Form1;
TCanvas *TC;
TColor clClear;

CSMemoria *M; // Puntero a una instancia de CSMemoria
Lista *L; // Puntero a una instancia de Lista
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	WindowState = wsMaximized;
	TC = Form1->Canvas;
	clClear = Form1->Color;

    // Botones Ocultos
	Button9->Visible = false;
	Button10->Visible = false;
	Button11->Visible = false;
	Button12->Visible = false;
    Button13->Visible = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
	M = new CSMemoria();
	Button1->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)
{
	AnsiString cad = Edit1->Text;
	M->new_espacio(cad.c_str());
	Edit1->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)
{
	int dir = StrToInt(Edit2->Text);
	M->delete_espacio(dir);
	Edit2->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button4Click(TObject *Sender)
{
	L = new Lista();
	Button4->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
	int e = StrToInt(Edit3->Text);
	L->inserta( L->primero() , e );
	Edit3->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button6Click(TObject *Sender)
{
	int e = StrToInt(Edit4->Text);
	L->inserta( L->fin() , e );
	//L->inserta_ultimo(e);
	Edit4->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button7Click(TObject *Sender)
{
	int pri_dir = StrToInt(Edit5->Text);
	int ult_dir = StrToInt(Edit6->Text);

	if (pri_dir < 0)
		pri_dir = 0;

	if (ult_dir >= MAX)
		ult_dir = MAX - 1;

	M->mostrar(pri_dir, ult_dir);
	// Tambien puedes agregar la coordenada donde se dibujará
	// Ej: M->mostrar(pri_dir, ult_dir, 200, 400);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button8Click(TObject *Sender)
{
	L->mostrar();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button9Click(TObject *Sender)
{
	M = new CSMemoria;
	int x = M->new_espacio("hoy");
	int y = M->new_espacio("prac,exa");
	M->poner_dato(x, "->hoy", 100);
	M->delete_espacio(x);
	L = new Lista;
	L->inserta(L->primero(), 500);
	L->inserta(L->primero(), 200);
	L->inserta(L->siguiente(L->primero()), 300);
	M->mostrar(0, 20);
	L->mostrar();

	y++;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button10Click(TObject *Sender)
{
    L->ordenar();
}
//---------------------------------------------------------------------------
	/*
void ordenarListaDescendente(Lista &L) {
    int n = L.LONGITUD(); //
    if (n < 2) return;

    for (int i = 1; i <= n - 1; i++) {
        int dirActual = L.primero(); //
        for (int j = 1; j <= n - i; j++) {
            int dirSiguiente = L.siguiente(dirActual); //

            ElemL datoActual = L.recupera(dirActual); //
            ElemL datoSiguiente = L.recupera(dirSiguiente); //

            // Comparación para orden descendente
            if (datoActual < datoSiguiente) {
                // Intercambio de valores en los nodos
                L.modifica(dirActual, datoSiguiente); //
				L.modifica(dirSiguiente, datoActual); //
            }
            dirActual = dirSiguiente;
        }
    }
}

void __fastcall TForm1::Button11Click(TObject *Sender)
{
    // Supongamos que 'lis' es tu instancia global de la clase Lista
	if (!L->vacia()) { //
        ordenarListaDescendente(*L);
        // Refrescar la pantalla
        // Limpiamos el canvas antes de volver a dibujar (opcional según tu lógica de mostrar)
		L->mostrar(700, 10); //
        M->mostrar(0, 20);      // Mostrar estado de memoria actualizado
    } else {
        ShowMessage("La lista está vacía");
    }
}
*/
//---------------------------------------------------------------------------

void __fastcall TForm1::Button12Click(TObject *Sender)
{
	L->anula();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button13Click(TObject *Sender)
{
	L->eliminarPares();
}
//---------------------------------------------------------------------------

