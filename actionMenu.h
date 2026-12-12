/**
 * @file actionMenu.h
 * @brief Modul obslugujacy interaktywne menu w konsoli oraz podstawowe operacje na kursorze (Windows API).
 */

#pragma once

 /**
  * @brief Ustawia pozycje kursora w oknie konsoli na podane wspolrzedne.
  *
  * @param x Wspolrzedna pozioma (numer kolumny, liczac od 0 od lewej krawedzi).
  * @param y Wspolrzedna pionowa (numer wiersza, liczac od 0 od gornej krawedzi).
  */
void SetCursor(int x, int y);

/**
 * @brief Zmienia widocznosc kursora tekstowego w konsoli.
 *
 * @param visible Wartosc logiczna: true - kursor widoczny, false - kursor ukryty.
 */
void SetCursorVisibility(bool visible);

/**
 * @brief Czysci okreslony obszar w konsoli poprzez nadpisanie wierszy spacjami.
 *
 * @param startY Indeks pierwszego wiersza do wyczyszczenia (wlacznie).
 * @param stopY Indeks ostatniego wiersza do wyczyszczenia (wlacznie).
 */
void ClearArena(int startY, int stopY);

/**
 * @brief Wyswietla interaktywne menu wyboru w konsoli i obsluguje nawigacje strzalkami.
 *
 * Funkcja ukrywa kursor, rysuje naglowek oraz liste opcji, a nastepnie oczekuje
 * na wybor uzytkownika za pomoca klawiszy strzalek (gora/dol) i zatwierdzenie klawiszem ENTER.
 * Aktywna opcja jest wyrozniana kolorem czerwonym oraz strzalka "->".
 *
 * @param text Tekst naglowka wyswietlany bezposrednio nad lista opcji.
 * @param option Tablica wskaznikow na lancuchy znakow (const char*) reprezentujace poszczegolne opcje menu.
 * @param N Liczba dostepnych opcji w tablicy.
 * @param topMargin Liczba wierszy odstepu od gornej krawedzi konsoli, od ktorej rozpoczyna sie rysowanie menu.
 * @return int Indeks wybranej opcji (liczony od 0 do N-1).
 */
int ChooseAction(const char* text, const char* option[], const int N, const int topMargin);