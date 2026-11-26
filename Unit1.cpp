//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <vector>
#include <cstring>
#include <cstdlib>
#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

// --- Клас Матриця (варіант 9, табл. 14.1) ---
class Matrix
{
public:
    int m, n;
    std::vector<std::vector<double> > a;

    Matrix(int rows = 0, int cols = 0)
    {
        m = rows;
        n = cols;
        a.assign(m, std::vector<double>(n, 0.0));
    }

    // Зчитування матриці з компонента TMemo (елементи через пробіл)
    bool loadFromMemo(TMemo *memo)
    {
        std::vector<std::vector<double> > temp;
        for (int i = 0; i < memo->Lines->Count; i++)
        {
            AnsiString line = memo->Lines->Strings[i].Trim();
            if (line == "") continue;

            std::vector<double> row;
            char buf[512];
            strncpy(buf, line.c_str(), sizeof(buf) - 1);
            buf[sizeof(buf) - 1] = '\0';

            char *token = strtok(buf, " \t;");
            while (token != NULL)
            {
                row.push_back(atof(token));
                token = strtok(NULL, " \t;");
            }
            if (!row.empty())
                temp.push_back(row);
        }

        if (temp.empty()) return false;

        m = temp.size();
        n = temp[0].size();
        for (int i = 1; i < m; i++)
        {
            if ((int)temp[i].size() != n) return false;
        }

        a = temp;
        return true;
    }

    // Виведення матриці у компонент TMemo
    void printToMemo(TMemo *memo) const
    {
        memo->Lines->Clear();
        for (int i = 0; i < m; i++)
        {
            AnsiString rowStr = "";
            for (int j = 0; j < n; j++)
            {
                rowStr += FloatToStrF(a[i][j], ffFixed, 8, 2);
                if (j < n - 1) rowStr += "\t";
            }
            memo->Lines->Add(rowStr);
        }
    }

    // Додавання матриць m x n
    Matrix add(const Matrix &B) const
    {
        Matrix C(m, n);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                C.a[i][j] = a[i][j] + B.a[i][j];
        return C;
    }

    // Множення матриці на скаляр
    Matrix multiplyScalar(double alpha) const
    {
        Matrix C(m, n);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                C.a[i][j] = alpha * a[i][j];
        return C;
    }

    // Множення матриці (m x n) на матрицю (n x r)
    Matrix multiply(const Matrix &B) const
    {
        Matrix C(m, B.n);
        for (int i = 0; i < m; i++)
            for (int k = 0; k < B.n; k++)
                for (int j = 0; j < n; j++)
                    C.a[i][k] += a[i][j] * B.a[j][k];
        return C;
    }

    // Транспонування матриці (m x n) -> (n x m)
    Matrix transpose() const
    {
        Matrix C(n, m);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                C.a[j][i] = a[i][j];
        return C;
    }
};

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
    Caption = "ЛР8 - Операції над матрицями (Варіант 9)";

    Label1->Caption = "Матриця A (через пробіл):";
    Label2->Caption = "Матриця B (через пробіл):";
    Label3->Caption = "Скаляр alpha:";
    Label4->Caption = "Результат:";

    Button1->Caption = "Обчислити";
    Panel1->Caption = "";

    RadioButton1->Caption = "Додавання (A + B)";
    RadioButton2->Caption = "Множення на скаляр (alpha * A)";
    RadioButton3->Caption = "Множення матриць (A * B)";
    RadioButton4->Caption = "Транспонування (A^T)";
    RadioButton1->Checked = true;

    Edit1->Text = "2,5";

    Memo1->Lines->Clear();
    Memo1->Lines->Add("1 2 3");
    Memo1->Lines->Add("4 5 6");

    Memo2->Lines->Clear();
    Memo2->Lines->Add("6 5 4");
    Memo2->Lines->Add("3 2 1");

    Memo3->Lines->Clear();
    Memo3->ReadOnly = true;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
    Matrix A, B;

    if (!A.loadFromMemo(Memo1))
    {
        Application->MessageBox("Помилка формату матриці A!", "Помилка", MB_OK | MB_ICONERROR);
        return;
    }

    if (RadioButton1->Checked)
    {
        if (!B.loadFromMemo(Memo2) || A.m != B.m || A.n != B.n)
        {
            Application->MessageBox("Для додавання матриці A і B повинні мати однаковий розмір!", "Помилка", MB_OK | MB_ICONWARNING);
            return;
        }
        Matrix C = A.add(B);
        C.printToMemo(Memo3);
    }
    else if (RadioButton2->Checked)
    {
        double alpha = 0;
        try
        {
            alpha = StrToFloat(Edit1->Text);
        }
        catch (...)
        {
            Application->MessageBox("Введіть коректне число у поле скаляра!", "Помилка", MB_OK | MB_ICONWARNING);
            return;
        }
        Matrix C = A.multiplyScalar(alpha);
        C.printToMemo(Memo3);
    }
    else if (RadioButton3->Checked)
    {
        if (!B.loadFromMemo(Memo2) || A.n != B.m)
        {
            Application->MessageBox("Кількість стовпців A повинна дорівнювати кількості рядків B!", "Помилка", MB_OK | MB_ICONWARNING);
            return;
        }
        Matrix C = A.multiply(B);
        C.printToMemo(Memo3);
    }
    else if (RadioButton4->Checked)
    {
        Matrix C = A.transpose();
        C.printToMemo(Memo3);
    }
}
//---------------------------------------------------------------------------
