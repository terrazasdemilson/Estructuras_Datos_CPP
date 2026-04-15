//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FORM_POLINOMIO.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
TCanvas* TC;
TColor clClear;

CSMemoria* M;

Polinomio* P;

//---------------------------------------------------------------------------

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
	P = new Polinomio();
	Button4->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
	int coef = StrToInt(Edit3->Text);
	int exp = StrToInt(Edit4->Text);

	P->poner_termino(coef, exp);

	Edit3->Text = "";
	Edit4->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button6Click(TObject *Sender)
{
	static int size = 0;
	P->mostrar(1000, 20, size);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button7Click(TObject *Sender)
{
	M->mostrar(0, 25);
	// puedes agregar la coordenada desde donde mostrar la memoria
	// solo agregando dos numeros como parametros.
	// ej.:
	// M->mostrar(0, 25, 500, 10);
	//                    X    Y
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button8Click(TObject *Sender)
{
	Derivar(*P);
}
//---------------------------------------------------------------------------






