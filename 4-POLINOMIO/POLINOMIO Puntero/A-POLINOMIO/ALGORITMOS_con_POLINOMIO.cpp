//---------------------------------------------------------------------------

#pragma hdrstop

#include "ALGORITMOS_con_POLINOMIO.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

//FUNCIONES CON POLINOMIO
void Derivar(Polinomio &Pol)
{
	Polinomio Aux;
	while (!Pol.EsCero()) {
		int exp = Pol.exponente(Pol.numero_terminos());
		int coef = Pol.coeficiente(exp);
		Pol.poner_termino(-coef, exp);
		Aux.poner_termino(coef*exp, exp-1);
	}
	Pol = Aux;
}

void Derivar2(Polinomio &Pol, Polinomio &P1)
{
	for (int i = Pol.numero_terminos(); i > 0; i--) {
		int exp = Pol.exponente(i);
		int coef = Pol.coeficiente(exp);
		P1.poner_termino(coef*exp, exp-1);
	}
}

void Mostrar_Integral(Polinomio &Pol)
{
	AnsiString s = "";
	for (int i = Pol.numero_terminos(); i > 0; i--) {
		int ex = Pol.exponente(i);
		int co = Pol.coeficiente(ex);
		s = s+'('+IntToStr(co)+"X^"+IntToStr(ex+1)+")/"+IntToStr(ex+1)+'+';
	}
	TC->TextOut(300, 100, s+'C');
}

AnsiString Truncar_Cad(float num, int cifras)
{
	AnsiString num_cad = FloatToStr(num), t = "";
	int pos = num_cad.Pos(',');
	if (pos > 0) {
		for (int i = 1; i <= pos+cifras; i++) {
			t += num_cad[i];
			if (i == num_cad.Length()) {
				break;
			}
		}
		num_cad = t;
	}
	return num_cad;
}

void EjeCartesiano()
{
	TC->Brush->Color = clWhite;
	TC->Font->Size = 10;
	TC->Font->Color = clBlack;
	TC->Pen->Color = clBlack;
	TC->Pen->Width = 1;

	//Limpiar cuadro de grafica
	TC->Rectangle(EjeX-(cm*scale+scale/2),EjeY-(cm*scale+scale/2),
					  EjeX+(cm*scale+scale/2),EjeY+(cm*scale+scale/2));
	TC->Pen->Style = psSolid;

	//Lineas
	TC->MoveTo(EjeX-(cm*scale+scale/2), EjeY);
	TC->LineTo(EjeX+(cm*scale+scale/2), EjeY);
	TC->MoveTo(EjeX, EjeY-(cm*scale+scale/2));
	TC->LineTo(EjeX, EjeY+(cm*scale+scale/2));

	//Numeros
	int ancho = TC->TextWidth("00");
	int alto = TC->TextHeight("0");
	for (int i = 1; i <= cm; i++) {
		TC->MoveTo(EjeX+i*scale, EjeY);
		TC->LineTo(EjeX+i*scale, EjeY-alto);
		TC->TextOut(EjeX+i*scale-5, EjeY-alto*2, IntToStr(i));
		TC->MoveTo(EjeX-i*scale, EjeY);
		TC->LineTo(EjeX-i*scale, EjeY+alto);
		TC->TextOut(EjeX-i*scale-5, EjeY+alto, IntToStr(-i));
	}
	TC->MoveTo(EjeX, EjeY-scale);
	TC->LineTo(EjeX+ancho, EjeY-scale);
	TC->MoveTo(EjeX, EjeY+scale);
	TC->LineTo(EjeX-ancho, EjeY+scale);
	for (int i = 2; i <= cm; i++) {
		TC->MoveTo(EjeX, EjeY-i*scale);
		TC->LineTo(EjeX+ancho, EjeY-i*scale);
		TC->TextOut(EjeX+ancho, EjeY-i*scale-10, IntToStr(i));
		TC->MoveTo(EjeX, EjeY+i*scale);
		TC->LineTo(EjeX-ancho, EjeY+i*scale);
		TC->TextOut(EjeX-ancho*2, EjeY+i*scale-10, IntToStr(-i));
	}
}

void Graficar_Polinomio(Polinomio &Pol)
{
	TC->Font->Size = 10;
	TC->Pen->Color = clRed;
	TC->Pen->Width = 2;

	float i, fx;

	TC->MoveTo(EjeX,EjeY);
	for (i = 0; i <= cm; i += 0.02) {
		fx = Pol.Evaluar(i);
		if ((fx <= cm) && (fx >= -cm))
			TC->LineTo(EjeX+i*scale, EjeY-fx*scale);
		else {
			if (fx > 0)
				TC->LineTo(EjeX+i*scale, EjeY-(cm*scale+scale/2));
			else
				TC->LineTo(EjeX+i*scale, EjeY+(cm*scale+scale/2));

			break;
		}
	}

	TC->MoveTo(EjeX,EjeY);
	for (i = 0; i <= cm; i += 0.02) {
		fx = Pol.Evaluar(-i);
		if ((fx <= cm) && (fx >= -cm))
			TC->LineTo(EjeX-i*scale, EjeY-fx*scale);
		else {
			if (fx > 0)
				TC->LineTo(EjeX-i*scale, EjeY-(cm*scale+scale/2));
			else
				TC->LineTo(EjeX-i*scale, EjeY+(cm*scale+scale/2));

			break;
		}
	}
}

float AbsolutoF(float e)
{
	if (e < 0) {
		e = -e;
	}

	return e;
}

float Biseccion(Polinomio &P1, float a, float b)
{
	// Tolerancia para el criterio de parada
	const float tolerancia = 0.001;

	float c = 0.0; // Punto medio

	while (AbsolutoF(b-a) > tolerancia) {
		c = (a + b) / 2; // Calcular el punto medio
		float h_c = P1.Evaluar(c);

		if (h_c == 0.0 || AbsolutoF(c) < tolerancia) {
			// Encontramos la raíz exacta
			break;
		}

		// Decidir en qué subintervalo continuar
		if (P1.Evaluar(a) * h_c < 0) {
			b = c; // La raíz está en [a, c]
		} else {
			a = c; // La raíz está en [c, b]
		}
	}

	return c; // Aproximación de la raíz
}

void Interseccion(Polinomio &P1, Polinomio &P2)
{
	TC->Brush->Color = clBlue;
	Polinomio R;
	AnsiString s;
	float a,b,c;
	R.resta(P1,P2);
	for (float i = -cm-0.5; i <= cm+0.5; i += 1) {
		a = R.Evaluar(i);
		b = R.Evaluar(i+1);
		c = -9001;
		if (a*b < 0) {
			c = Biseccion(R,i,i+1);
			s = "( "+ Truncar_Cad(c,2) + " ; " + Truncar_Cad(P1.Evaluar(c),2) + " )";
		}
		else if ((a == 0) || (b == 0)) {
			if (a == 0){
				s = "( "+ FloatToStr(i) + " ; " + FloatToStr(a) + " )";
				c = i;
			}
			else {
				s = "( "+ FloatToStr(i+1) + " ; " + FloatToStr(b) + " )";
				c = i+1;
			}
		}
		if (c != -9001) {
			float x = c, y = P1.Evaluar(c);
			x = EjeX + (x*scale);
			y = EjeY - (y*scale);
			TC->Ellipse(x-5, y-5, x+5,y+5);
			ShowMessage( s );
		}
	}

	while (!R.EsCero()) {
		int exp = R.exponente(1);
		R.poner_termino(-R.coeficiente(exp), exp);
	}
}

float Area(Polinomio P, float a, float b)
{
	float Ar = 0;
	while (a < b) {
		float y = P.Evaluar(a);
		if (y < 0) y = -y;
		Ar += y * 0.001;
		a += 0.001;
	}

	return Ar;
}

void coordenadaAlta(Polinomio P, float a, float b)
{
	float Ar = 0;
	while (a < b) {
		float y = P.Evaluar(a);
		if (y < 0) y = -y;
		Ar += y * 0.001;
		a += 0.001;
	}
}