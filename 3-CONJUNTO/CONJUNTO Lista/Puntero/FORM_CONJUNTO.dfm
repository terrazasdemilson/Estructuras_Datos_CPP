object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 509
  ClientWidth = 624
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  PixelsPerInch = 96
  TextHeight = 15
  object Button1: TButton
    Left = 0
    Top = 8
    Width = 120
    Height = 25
    Caption = 'Crear Conjunto A'
    TabOrder = 0
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 0
    Top = 48
    Width = 120
    Height = 25
    Caption = 'Crear Conjunto B'
    TabOrder = 1
    OnClick = Button2Click
  end
  object Button3: TButton
    Left = 0
    Top = 88
    Width = 120
    Height = 25
    Caption = 'Crear Conjunto C'
    TabOrder = 2
    OnClick = Button3Click
  end
  object Button4: TButton
    Left = 0
    Top = 128
    Width = 120
    Height = 25
    Caption = 'Poner Elemento'
    TabOrder = 3
    OnClick = Button4Click
  end
  object Button5: TButton
    Left = 0
    Top = 168
    Width = 120
    Height = 25
    Caption = 'Mostrar Conjunto'
    TabOrder = 4
    OnClick = Button5Click
  end
  object Button6: TButton
    Left = 0
    Top = 208
    Width = 120
    Height = 25
    Caption = 'Unir A,B en C'
    TabOrder = 5
    OnClick = Button6Click
  end
  object Button7: TButton
    Left = 0
    Top = 248
    Width = 120
    Height = 25
    Caption = 'Intersectar A,B en C'
    TabOrder = 6
    OnClick = Button7Click
  end
  object Edit1: TEdit
    Left = 136
    Top = 129
    Width = 80
    Height = 23
    TabOrder = 7
    TextHint = 'Conj...'
  end
  object Edit2: TEdit
    Left = 232
    Top = 129
    Width = 80
    Height = 23
    TabOrder = 8
    TextHint = 'elem...'
  end
  object Edit3: TEdit
    Left = 136
    Top = 169
    Width = 80
    Height = 23
    TabOrder = 9
    TextHint = 'Conj...'
  end
  object Button8: TButton
    Left = 0
    Top = 288
    Width = 120
    Height = 25
    Caption = 'Complemento Inter'
    TabOrder = 10
    OnClick = Button8Click
  end
end
