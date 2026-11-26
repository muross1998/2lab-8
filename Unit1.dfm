object Form1: TForm1
  Left = 250
  Top = 150
  Width = 560
  Height = 420
  Caption = 'LR8'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 24
    Top = 16
    Width = 65
    Height = 13
    Caption = 'Matrix A'
  end
  object Label2: TLabel
    Left = 288
    Top = 16
    Width = 65
    Height = 13
    Caption = 'Matrix B'
  end
  object Label3: TLabel
    Left = 24
    Top = 168
    Width = 45
    Height = 13
    Caption = 'Alpha'
  end
  object Label4: TLabel
    Left = 288
    Top = 224
    Width = 45
    Height = 13
    Caption = 'Result'
  end
  object Memo1: TMemo
    Left = 24
    Top = 36
    Width = 233
    Height = 113
    TabOrder = 0
  end
  object Memo2: TMemo
    Left = 288
    Top = 36
    Width = 233
    Height = 113
    TabOrder = 1
  end
  object Edit1: TEdit
    Left = 24
    Top = 188
    Width = 121
    Height = 21
    TabOrder = 2
  end
  object Panel1: TPanel
    Left = 24
    Top = 224
    Width = 233
    Height = 137
    TabOrder = 3
    object RadioButton1: TRadioButton
      Left = 16
      Top = 16
      Width = 200
      Height = 17
      Caption = 'Add'
      Checked = True
      TabOrder = 0
      TabStop = True
    end
    object RadioButton2: TRadioButton
      Left = 16
      Top = 44
      Width = 200
      Height = 17
      Caption = 'Scalar'
      TabOrder = 1
    end
    object RadioButton3: TRadioButton
      Left = 16
      Top = 72
      Width = 200
      Height = 17
      Caption = 'Multiply'
      TabOrder = 2
    end
    object RadioButton4: TRadioButton
      Left = 16
      Top = 100
      Width = 200
      Height = 17
      Caption = 'Transpose'
      TabOrder = 3
    end
  end
  object Button1: TButton
    Left = 288
    Top = 176
    Width = 233
    Height = 33
    Caption = 'Calculate'
    TabOrder = 4
    OnClick = Button1Click
  end
  object Memo3: TMemo
    Left = 288
    Top = 244
    Width = 233
    Height = 117
    ReadOnly = True
    TabOrder = 5
  end
end
