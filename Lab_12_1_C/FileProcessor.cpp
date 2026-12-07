// ==================== МОДУЛЬ: FileProcessor.cpp ====================
#define _CRT_SECURE_NO_WARNINGS
#include "FileProcessor.h"
#include <stdio.h>
#include <iostream>

using namespace std;

// Створення бінарного файлу та запис у нього введених користувачем дійсних чисел
void CreateBIN(const char* fname)
{
    FILE* f; // вказівник на блок управління файлом
    if ((f = fopen(fname, "wb")) == NULL)
    {
        cerr << "Pomylka: ne vdalosya stvoryty fayl \"" << fname << "\"!" << endl;
        return;
    }

    int n; // кількість дійсних чисел для запису у файл
    cout << "Vvedit kilkist diysnykh chysel: ";
    while (!(cin >> n) || n <= 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cerr << "Pomylka vvodu! Vvedit dodatne tsile chyslo: ";
    }

    double x; // поточне дійсне число
    for (int i = 0; i < n; i++)
    {
        cout << "x[" << i + 1 << "] = ";
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cerr << "Pomylka vvodu! Vvedit diysne chyslo: ";
        }
        fwrite(&x, sizeof(double), 1, f); // покомпонентний запис у бінарний файл
    }

    fclose(f); // закриваємо файл та скидаємо буфер на диск
    cout << endl;
}

// Переписування у файл gname компонент файлу fname, які не можуть бути значеннями sqrt(x)
int ProcessBIN(const char* fname, const char* gname)
{
    FILE* f; // вказівник на блок управління вхідним файлом
    if ((f = fopen(fname, "rb")) == NULL)
    {
        return -1; // помилка відкриття вхідного файлу
    }

    FILE* g; // вказівник на блок управління результуючим файлом
    if ((g = fopen(gname, "wb")) == NULL)
    {
        fclose(f);
        return -1; // помилка створення результуючого файлу
    }

    double x;      // поточна зчитана компонента бінарного файлу
    int count = 0; // лічильник переписаних компонент

    // Послідовне покомпонентне зчитування дійсних чисел до досягнення кінця файлу
    while (fread(&x, sizeof(double), 1, f) == 1)
    {
        // Область значень функції y = sqrt(x) є проміжок [0; +inf),
        // отже, її значеннями не можуть бути від'ємні дійсні числа (x < 0)
        if (x < 0.0)
        {
            fwrite(&x, sizeof(double), 1, g); // запис компоненти у результуючий файл
            count++;
        }
    }

    fclose(f); // закриваємо вхідний файл
    fclose(g); // закриваємо результуючий файл
    return count;
}

// Послідовне зчитування та виведення вмісту бінарного файлу дійсних чисел на екран
void PrintBIN(const char* fname)
{
    FILE* f; // вказівник на блок управління файлом
    if ((f = fopen(fname, "rb")) == NULL)
    {
        cerr << "Pomylka: ne vdalosya vidkryty fayl \"" << fname << "\"!" << endl;
        return;
    }

    cout << "Vmist binarnoho faylu \"" << fname << "\":" << endl;
    cout << "----------------------------------------" << endl;

    double x;      // поточне зчитане дійсне число
    int index = 0; // порядковий номер компоненти у файлі
    while (fread(&x, sizeof(double), 1, f) == 1)
    {
        index++;
        cout << index << ") " << x << endl;
    }

    if (index == 0)
    {
        cout << "(fayl porozhniy)" << endl;
    }

    cout << "----------------------------------------\n" << endl;
    fclose(f); // закриваємо файл
}

