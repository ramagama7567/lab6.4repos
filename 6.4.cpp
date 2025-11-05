// Ксенжик Сергій
// Лабораторна робота №6.4 (рекурсивний спосіб)
// Варіант 11


#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>
using namespace std;


void Create(double* a, int i, const int n, const double Low, const double High)
{
    if (i < n)
    {
        a[i] = Low + rand() * (High - Low) / RAND_MAX;
        Create(a, i + 1, n, Low, High);
    }
}


void Print(const double* a, int i, const int n)
{
    if (i < n)
    {
        cout << setw(8) << fixed << setprecision(2) << a[i];
        Print(a, i + 1, n);
    }
    else
        cout << endl;
}

int FindMinAbsIndex(const double* a, int i)
{
    if (i == 0)
        return 0;
    int min_i = FindMinAbsIndex(a, i - 1);
    return (fabs(a[i]) < fabs(a[min_i])) ? i : min_i;
}


int FindFirstNegativeIndex(const double* a, int i, const int n)
{
    if (i >= n)
        return -1;
    if (a[i] < 0)
        return i;
    return FindFirstNegativeIndex(a, i + 1, n);
}


double SumAfterNegative(const double* a, int i, const int n, bool afterNeg)
{
    if (i >= n)
        return 0;

    if (!afterNeg)
    {
        if (a[i] < 0)
            return SumAfterNegative(a, i + 1, n, true);
        else
            return SumAfterNegative(a, i + 1, n, false);
    }
    else
        return fabs(a[i]) + SumAfterNegative(a, i + 1, n, true);
}

void Compress(double* a, int i, int& newSize, const int n, double Low, double High)
{
    if (i < n)
    {
        if (a[i] < Low || a[i] > High)
        {
            a[newSize++] = a[i];
        }
        Compress(a, i + 1, newSize, n, Low, High);
    }
}


void FillZeros(double* a, int i, const int n, int start)
{
    if (i < n)
    {
        if (i >= start)
            a[i] = 0;
        FillZeros(a, i + 1, n, start);
    }
}


int main()
{
    srand((unsigned)time(NULL));

    int n;
    double aRange, bRange;
    cout << " n: ";
    cin >> n;
    cout << " [a; b]: ";
    cin >> aRange >> bRange;

    double* arr = new double[n];

    const double Low = -25.0;
    const double High = 25.0;

    cout << "Start:" << endl;
    Create(arr, 0, n, Low, High);
    Print(arr, 0, n);

  
    int minAbsIndex = FindMinAbsIndex(arr, n - 1);
    cout << "min = "
        << fixed << setprecision(2) << arr[minAbsIndex]
        << " (i " << minAbsIndex << ")" << endl;

    
    double sum = SumAfterNegative(arr, 0, n, false);
    cout << "2. S= "
        << fixed << setprecision(2) << sum << endl;

    
    int newSize = 0;
    Compress(arr, 0, newSize, n, aRange, bRange);
    FillZeros(arr, 0, n, newSize);

    cout << "P ([" << aRange << "; " << bRange << "]):" << endl;
    Print(arr, 0, n);

    delete[] arr;
    return 0;
}
