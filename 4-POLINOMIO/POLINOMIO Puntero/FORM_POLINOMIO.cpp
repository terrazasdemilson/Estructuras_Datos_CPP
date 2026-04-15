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

Polinomio* P;
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	TC = Form1->Canvas;
    clClear = Form1->Color;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
	P = new Polinomio();
	Button1->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)
{
	int coef = StrToInt(Edit1->Text);
	int exp = StrToInt(Edit2->Text);

	P->poner_termino(coef, exp);

	Edit1->Text = "";
	Edit2->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)
{
	static int size = 0;
	P->mostrar(300, 20, size);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button4Click(TObject *Sender)
{
    Derivar(*P);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button5Click(TObject *Sender)
{
	float a = StrToFloat(Edit1->Text);
	float b = StrToFloat(Edit2->Text);

    ShowMessage(FloatToStr(Area(*P, a, b)));
}
//---------------------------------------------------------------------------

