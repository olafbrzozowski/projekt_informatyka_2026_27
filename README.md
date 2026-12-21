# projekt_informatyka_2026_27

Repozytorium zawiera projekty z laboratorium informatyki, semestr 3, rok akademicki 2026/2027.

Autor:
 Olaf Brzozowski WEiA ARiSS sem.3 208806

## Projekt 1 — Arkanoid

Projekt 1 to gra typu Arkanoid napisana w C++ z wykorzystaniem biblioteki SFML 3. Gracz porusza paletką, odbija piłkę i niszczy klocki. Gra zawiera menu, zapis stanu rozgrywki oraz listę ostatnich wyników.

### Uruchomienie gotowej gry w Windows

1. Pobierz repozytorium przyciskiem **Code → Download ZIP** i rozpakuj archiwum.
2. Otwórz folder `projekt1`.
3. Uruchom `app.exe`.

Nie przenoś samego pliku EXE: obok niego muszą pozostać pliki DLL z folderu `projekt1`. Gra korzysta też z plików `gamestate.txt` i `results.txt`. `gamestate.txt` zawiera przykładowy stan do wczytania; `results.txt` przechowuje wyniki i może zostać utworzony przez grę.

Gra jest przygotowana dla 64-bitowego Windows. Czcionka jest wczytywana z systemowej ścieżki `C:/Windows/Fonts/arial.ttf`.

### Sterowanie

- **Menu:** strzałki góra/dół, Enter.
- **Gra:** A/D lub strzałki lewo/prawo.
- **Escape podczas gry:** kończy rundę jako przegraną i pokazuje wyniki; na ekranie wyników wraca do menu.
- **Zamknięcie okna podczas gry:** zapisuje przegraną.
- **O:** zapis stanu gry do `gamestate.txt` (zwolnij klawisz, aby zakończyć zapis).
- **P:** wypisanie informacji o stanie gry w konsoli.

### Kompilacja ze źródeł

Do kompilacji potrzebne są kompilator MinGW-w64 GCC oraz biblioteka SFML 3.1.0 zbudowana dla zgodnego MinGW.
### Dokumentacja

- [Zrzuty ekranu](projekt1/dokumentacja/zrzuty-ekranu.md)
- [Dokumentacja gry: struktura, klasy, algorytmy i formaty danych](projekt1/dokumentacja/dokumentacja-techniczna.md)

 ----
 _Olaf Brzozowski WEiA ARiSS sem.3 208806 projekt 1_