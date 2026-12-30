#include <iostream>

// Stale musza byc zadeklarowane przed funkcjami, bo liczba kolumn
// jest czescia typu parametru.
const int WIERSZE = 3;
const int KOLUMNY = 4;

int sumaWiersza(int macierz[][KOLUMNY], int row)
{
    int suma = 0;

    for (int col = 0; col < KOLUMNY; col++)
    {
        suma += macierz[row][col];
    }

    return suma;
}

void wypiszMacierz(int macierz[][KOLUMNY])
{
    for (int row = 0; row < WIERSZE; row++)
    {
        for (int col = 0; col < KOLUMNY; col++)
        {
            std::cout << macierz[row][col] << " ";
        }

        std::cout << std::endl;
    }
}

int main()
{
    int macierz[WIERSZE][KOLUMNY] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };

    wypiszMacierz(macierz);

    for (int row = 0; row < WIERSZE; row++)
    {
        std::cout << "Suma wiersza " << row << ": " << sumaWiersza(macierz, row) << std::endl;
    }

    return 0;
}
