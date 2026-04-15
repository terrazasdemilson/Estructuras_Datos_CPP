//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FormCSMemoria.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

//--------------------- OBJETOS GLOBALES -----------------------------------
TForm1 *Form1;
TCanvas *TC = nullptr;
TColor clClear;

CSMemoria* M = nullptr;  // Puntero a una instancia de CSMemoria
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
	M = new CSMemoria();	// Crear la instancia de CSMemoria
							// Puntero M se queda con la direccion en la que
							// fue creado el objeto CSMemoria

	Button1->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)
{
	int dir = StrToInt(Edit2->Text);
	M->delete_espacio(dir);
	Edit2->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)
{
	AnsiString cad = Edit1->Text;
	M->new_espacio(cad.c_str());

	Edit1->Text = "";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button4Click(TObject *Sender)
{
	int pri_dir = StrToInt(Edit3->Text);
	int ult_dir = StrToInt(Edit4->Text);

	if (pri_dir < 0)
		pri_dir = 0;

	if (ult_dir >= MAX)
		ult_dir = MAX - 1;

	M->mostrar(pri_dir, ult_dir);
	// Tambien puedes agregar la coordenada donde se dibujará
	// Ej: M->mostrar(pri_dir, ult_dir, 200, 400);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
	int dir = StrToInt(Edit5->Text);
	AnsiString id = Edit6->Text;
	int valor = StrToInt(Edit7->Text);

	M->poner_dato(dir, id.c_str(), valor);
}
//---------------------------------------------------------------------------
