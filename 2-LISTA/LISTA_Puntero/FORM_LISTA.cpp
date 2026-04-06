//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FORM_LISTA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
//---------------------------- OBJETOS GLOBALES ----------------------------
TForm1 *Form1;
TCanvas *TC;
TColor clClear;

Lista *L;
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
	L = new Lista;
	Button1->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
	float elem = StrToFloat(Edit1->Text);
	L->inserta( L->primero() , elem );
	Edit1->Text = "";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
	float elem = StrToFloat(Edit2->Text);
	L->inserta( L->fin() , elem );
	Edit2->Text = "";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button4Click(TObject *Sender)
{
	L->mostrar();
}
//---------------------------------------------------------------------------

