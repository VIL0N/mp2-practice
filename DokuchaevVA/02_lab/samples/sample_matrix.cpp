// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
//---------------------------------------------------------------------------

void main()
{
    TDynamicMatrix<int> a(5), b(5), c(5), k(5), d(5);
    int i, j;
    int arr[5]{1, 2, 3, 4, 5};
    TDynamicVector<int> v(arr, 5), f(arr, 5);

  setlocale(LC_ALL, "Russian");
  cout << "Тестирование класса работы с матрицами"
    << endl;
  for (i = 0; i < 5; i++)
    for (j = 0; j < 5-i; j++ )
    {
      a[i][j] =  i+1;
      b[i][j] = j+1;
    }
  c = a + b;
  k = a * b;
  d = a * 5;
  f = a * v;
  cout << "Matrix a = " << endl << a << endl;
  cout << "Matrix b = " << endl << b << endl;
  cout << "Matrix c = a + b" << endl << c << endl;
  cout << "Matrix k = a * b" << endl << k << endl;
  cout << "Matrix d = a * 5" << endl << d << endl;
  cout << "vector f = a * v" << endl << f << endl;



}
//---------------------------------------------------------------------------
