//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FORM_CONJUNTO.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
TCanvas *TC = nullptr;
TColor clClear;

Conjunto* A;
Conjunto* B;
Conjunto* C;
//---------------------------------------------------------------------------

__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	WindowState = wsMaximized;
	TC = Form1->Canvas;
	clClear = Form1->Color;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
	A = new Conjunto();
	Button1->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)
{
	B = new Conjunto();
	Button2->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)
{
	C = new Conjunto();
	Button3->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button4Click(TObject *Sender)
{
	AnsiString conj = UpperCase(Edit1->Text);
	int elem = StrToInt(Edit2->Text);
	if (conj == "A") A->inserta(elem);
	if (conj == "B") B->inserta(elem);
	if (conj == "C") C->inserta(elem);

	Edit2->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
	AnsiString conj = UpperCase(Edit3->Text);
	const int posX = 400, posY = 20;

	if (conj == "A") A->mostrar(posX, posY, "A");
	if (conj == "B") B->mostrar(posX, posY, "B");
	if (conj == "C") C->mostrar(posX, posY, "C");

	Edit3->Text = "";
}
//---------------------------------------------------------------------------
bool equivalente(Conjunto &A, Conjunto &B)
{
	return (A.cardinal() == B.cardinal());
}

void vaciarConj(Conjunto &V)
{
	int e;
	while (!V.vacio()) {
		e = V.muestrea();
		V.suprime(e);
	}
}
//--------------------------------------------------------------------------
void unionC(Conjunto &A, Conjunto &B, Conjunto &C)
{
	while (A.cardinal() != 0) {
		int elem = A.muestrea();
		C.inserta(elem);
		A.suprime(elem);
	}

	while (B.cardinal() != 0) {
		int elem = B.muestrea();
		C.inserta(elem);
		B.suprime(elem);
	}
}

void __fastcall TForm1::Button6Click(TObject *Sender)
{
	unionC(*A, *B, *C);
}
//---------------------------------------------------------------------------
void interseccionC(Conjunto &A, Conjunto &B, Conjunto &C)
{
	Conjunto aux;

	while (!A.vacio()) {
		int elem = A.muestrea();
		A.suprime(elem);
		if (B.pertenece(elem)) {
			B.suprime(elem);
			C.inserta(elem);
		}
	}

	while (!B.vacio()) {
		B.suprime(B.muestrea());
	}
}

void __fastcall TForm1::Button7Click(TObject *Sender)
{
	interseccionC(*A, *B, *C);
}
//---------------------------------------------------------------------------
void complementoInter(Conjunto &A, Conjunto &B, Conjunto &C)
{
	Conjunto aux;

	while (!A.vacio()) {
		int elem = A.muestrea();
		A.suprime(elem);
		if (!B.pertenece(elem)) {
			C.inserta(elem);
		}
		else
			aux.inserta(elem);
	}

	while (!B.vacio()) {
		int elem = B.muestrea();
		B.suprime(elem);
		if (!aux.pertenece(elem)) {
			C.inserta(elem);
		}
	}

	while (!aux.vacio())
		aux.suprime(aux.muestrea());
}

void complemento_interseccion(Conjunto A, Conjunto B, Conjunto &C)
{
	while (!A.vacio()) {
		int elem = A.muestrea();
		A.suprime(elem);
		if (!B.pertenece(elem)) {
			C.inserta(elem);
		}
		B.suprime(elem);
	}

	while (!B.vacio()) {
		int elem = B.muestrea();
		B.suprime(elem);
		C.inserta(elem);
	}
}

void __fastcall TForm1::Button8Click(TObject *Sender)
{
	complemento_interseccion(*A, *B, *C);
}
//---------------------------------------------------------------------------

