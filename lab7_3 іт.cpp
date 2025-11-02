// Lab_07_2_12.cpp
// Кемпа Анастасія
// Лабораторна робота №7.2.1 (ітераційний спосіб)
// Варіант 12
// Завдання:
// 1) Ущільнити цілу матрицю, видаляючи рядки та стовпці, заповнені нулями.
// 2) Знайти номер першого рядка, що містить хоча б один додатний елемент.

#include <iostream>
#include <iomanip>
using namespace std;

// Function declarations
void Input(int** a, const int rowCount, const int colCount);
void Print(int** a, const int rowCount, const int colCount);
void CompressMatrix(int**& a, int& rowCount, int& colCount);
bool IsZeroRow(int* row, const int colCount);
bool IsZeroCol(int** a, const int rowCount, const int col);
int FindFirstPositiveRow(int** a, const int rowCount, const int colCount);

int main()
{
    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    cout << "Enter elements of the matrix:" << endl;
    Input(a, rowCount, colCount);

    cout << "\nInitial matrix:" << endl;
    Print(a, rowCount, colCount);

    CompressMatrix(a, rowCount, colCount);

    cout << "\nMatrix after compression:" << endl;
    if (rowCount == 0 || colCount == 0)
        cout << "All rows or columns have been deleted (matrix is empty)." << endl;
    else
        Print(a, rowCount, colCount);

    int posRow = FindFirstPositiveRow(a, rowCount, colCount);
    if (posRow != -1)
        cout << "The number of the first row with a positive element: " << posRow << endl;
    else
        cout << "There are no rows with positive elements." << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// Function definitions
void Input(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
}

void Print(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
}

bool IsZeroRow(int* row, const int colCount)
{
    for (int j = 0; j < colCount; j++)
        if (row[j] != 0)
            return false;
    return true;
}

bool IsZeroCol(int** a, const int rowCount, const int col)
{
    for (int i = 0; i < rowCount; i++)
        if (a[i][col] != 0)
            return false;
    return true;
}

void CompressMatrix(int**& a, int& rowCount, int& colCount)
{
    bool* keepRow = new bool[rowCount];
    for (int i = 0; i < rowCount; i++)
        keepRow[i] = !IsZeroRow(a[i], colCount);

    bool* keepCol = new bool[colCount];
    for (int j = 0; j < colCount; j++)
        keepCol[j] = !IsZeroCol(a, rowCount, j);

    int newRowCount = 0, newColCount = 0;
    for (int i = 0; i < rowCount; i++)
        if (keepRow[i]) newRowCount++;
    for (int j = 0; j < colCount; j++)
        if (keepCol[j]) newColCount++;

    if (newRowCount == 0 || newColCount == 0)
    {
        for (int i = 0; i < rowCount; i++)
            delete[] a[i];
        delete[] a;
        a = nullptr;
        rowCount = colCount = 0;
        delete[] keepRow;
        delete[] keepCol;
        return;
    }

    int** newA = new int* [newRowCount];
    for (int i = 0; i < newRowCount; i++)
        newA[i] = new int[newColCount];

    int r = 0;
    for (int i = 0; i < rowCount; i++)
        if (keepRow[i])
        {
            int c = 0;
            for (int j = 0; j < colCount; j++)
                if (keepCol[j])
                    newA[r][c++] = a[i][j];
            r++;
        }

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    a = newA;
    rowCount = newRowCount;
    colCount = newColCount;

    delete[] keepRow;
    delete[] keepCol;
}

int FindFirstPositiveRow(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            if (a[i][j] > 0)
                return i;
    return -1;
}
