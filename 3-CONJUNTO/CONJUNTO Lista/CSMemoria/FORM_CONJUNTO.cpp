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

CSMemoria* M;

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

	// para ocultar los botones y edits
/*
	Edit1->Visible = false;
	Edit2->Visible = false;
	Edit3->Visible = false;
	Edit4->Visible = false;
	Edit5->Visible = false;

	Button1->Visible = false;
	Button2->Visible = false;
	Button3->Visible = false;
	Button4->Visible = false;
	Button5->Visible = false;
	Button6->Visible = false;
	Button7->Visible = false;
	Button8->Visible = false;
	Button9->Visible = false;
	Button10->Visible = false;
	Button11->Visible = false;
*/
	Button12->Visible = false;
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
	A = new Conjunto();
	Button4->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
	B = new Conjunto();
	Button5->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button6Click(TObject *Sender)
{
	C = new Conjunto();
	Button6->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button7Click(TObject *Sender)
{
	AnsiString conj = UpperCase(Edit3->Text);
	int elem = StrToInt(Edit4->Text);

	if (conj == "A") A->inserta(elem);
	if (conj == "B") B->inserta(elem);
	if (conj == "C") C->inserta(elem);

	Edit4->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button8Click(TObject *Sender)
{
	AnsiString conj = UpperCase(Edit5->Text);
	const int posX = 700, posY = 20;

	if (conj == "A") A->mostrar(posX, posY, conj);
	if (conj == "B") B->mostrar(posX, posY, conj);
	if (conj == "C") C->mostrar(posX, posY, conj);

	Edit5->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button9Click(TObject *Sender)
{
	M->mostrar(0, 25);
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

void __fastcall TForm1::Button10Click(TObject *Sender)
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

void __fastcall TForm1::Button11Click(TObject *Sender)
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

void __fastcall TForm1::Button12Click(TObject *Sender)
{
	complementoInter(*A, *B, *C);
}
//---------------------------------------------------------------------------

