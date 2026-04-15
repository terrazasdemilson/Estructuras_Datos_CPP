object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBtnFace
  CustomTitleBar.CaptionAlignment = taCenter
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  PixelsPerInch = 96
  TextHeight = 15
  object Edit1: TEdit
    Left = 144
    Top = 49
    Width = 70
    Height = 23
    TabOrder = 0
    TextHint = 'coef...'
  end
  object Edit2: TEdit
    Left = 220
    Top = 49
    Width = 70
    Height = 23
    TabOrder = 1
    TextHint = 'exp...'
  end
  object Button1: TButton
    Left = 8
    Top = 8
    Width = 120
    Height = 25
    Caption = 'Crear Polinomio'
    TabOrder = 2
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 8
    Top = 48
    Width = 120
    Height = 25
    Caption = 'Poner Termino'
    TabOrder = 3
    OnClick = Button2Click
  end
  object Button3: TButton
    Left = 8
    Top = 90
    Width = 120
    Height = 25
    Caption = 'Mostrar Polinomio'
    TabOrder = 4
    OnClick = Button3Click
  end
  object Button4: TButton
    Left = 8
    Top = 129
    Width = 120
    Height = 25
    Caption = 'Derivar'
    TabOrder = 5
    OnClick = Button4Click
  end
  object Button5: TButton
    Left = 24
    Top = 184
    Width = 75
    Height = 25
    Caption = 'Button5'
    TabOrder = 6
    OnClick = Button5Click
  end
end
