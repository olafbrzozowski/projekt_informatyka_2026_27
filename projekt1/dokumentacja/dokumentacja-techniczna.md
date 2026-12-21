# Dokumentacja techniczna

## 1. Architektura wykonania

`main()` tworzy jeden obiekt `Game` i wywołuje `run()`. Obiekt `Game` pełni rolę koordynatora: posiada okno, menu, paletkę, piłkę, wektor klocków i wynik. Przy obsłudze zapisu tworzy tymczasowy obiekt `Gamestate`, któremu przekazuje obiekty rozgrywki.

### Inicjalizacja

Kolejność tworzenia elementów `Game` wynika z ich kolejności deklaracji w klasie:

1. tworzone jest okno SFML 640 × 480;
2. tworzony jest zegar, paletka i piłka;
3. inicjalizowane są wektory i wynik;
4. tworzony jest obiekt menu — jego konstruktor wczytuje Arial z `C:/Windows/Fonts/arial.ttf` i przygotowuje cztery napisy;
5. `m_screen` otrzymuje wartość `Menu`;
6. ciało konstruktora ustawia limit 60 klatek/s, tworzy klocki i odczytuje `results.txt`.

Jeśli czcionki nie można otworzyć, konstruktor `Menu` zgłasza wyjątek. W takiej sytuacji obiekt `Game` nie zostaje utworzony i pętla gry nie rozpoczyna pracy.

## 2. Pętla główna, zdarzenia i renderowanie

`Game::run()` wykonuje poniższy cykl, dopóki okno jest otwarte:

```text
inicjalizacja
dopóki okno jest otwarte:
    processEvents()
    dt = m_deltaClock.restart()
    update(dt)
    render()
```

`processEvents()` pobiera zdarzenia SFML, takie jak zamknięcie okna i `KeyPressed`. Obsługa klawiszy w menu jest zdarzeniowa. Podczas gry A/D i strzałki są sprawdzane przez odczyt bieżącego stanu klawiatury.

`render()` rysuje elementy odpowiednie dla `m_screen`:

- `Menu` — napisy menu;
- `Playing` — paletkę, piłkę i klocki;
- `Results` — tekst z wynikami.

Na końcu `m_window.display()` pokazuje narysowaną klatkę. Rysowanie nie zmienia położenia obiektów ani wyniku.

### Częstotliwość i jednostki ruchu

Okno ma limit 60 klatek na sekundę. Zegar wylicza `dt`, ale `Game::update(dt)` go nie wykorzystuje. Ruch jest określony jako liczba pikseli na aktualizację, a nie piksele na sekundę:

- piłka na starcie: `vx = 4`, `vy = 3` piksele na aktualizację;

Przy stabilnych 60 klatkach/s daje to orientacyjnie 480 pikseli/s paletki przy ciągłym ruchu. Zmiana limitu klatek zmienia więc także szybkość gry.

## 3. Maszyna stanów ekranu

`m_screen` przyjmuje jedną z trzech wartości. Zdarzenie Enter w menu uruchamia akcję odpowiadającą indeksowi zaznaczenia.

| Stan początkowy | Zdarzenie | Działanie | Stan końcowy |
|---|---|---|---|
| `Menu` | Enter, pozycja 0 | Resetuje planszę, pozycje i wynik | `Playing` |
| `Menu` | Enter, pozycja 1 | Wczytuje historię wyników | `Results` |
| `Menu` | Enter, pozycja 2 | Próbuje wczytać `gamestate.txt` | `Playing`, jeśli plik się otworzył; inaczej `Menu` |
| `Menu` | Enter, pozycja 3 | Zamyka okno | koniec |
| `Playing` | Escape | Zapisuje przegraną | `Results` |
| `Playing` | Wszystkie klocki zostają zniszczone | Zapisuje wynik jako wygraną | `Results` |
| `Playing` | Piłka wypada dołem | Zapisuje wynik jako przegraną | `Results` |
| `Playing` | Zamknięcie okna | Zapisuje przegraną i zamyka program | koniec |
| `Results` | Enter lub Escape | Wraca do menu | `Menu` |

```mermaid
flowchart TD
    Start([Start]) --> Menu[Menu glowne]

    Menu -->|Nowa gra| Reset[Reset planszy i wyniku]
    Reset --> Gra[Gra]
    Menu -->|Ostatnie wyniki| Wyniki[Ekran wynikow]
    Menu -->|Wczytaj zapis| Wczytanie{Czy gamestate.txt istnieje?}
    Wczytanie -->|Tak| Gra
    Wczytanie -->|Nie| Menu
    Menu -->|Wyjscie| Koniec([Koniec])

    Gra -->|Wszystkie klocki zniszczone| Wygrana[Zapis wyniku W]
    Gra -->|Pilka wypadla lub Escape| Przegrana[Zapis wyniku L]
    Wygrana --> Wyniki
    Przegrana --> Wyniki
    Gra -->|Zamkniecie okna: zapis L| Koniec

    Wyniki -->|Enter lub Escape| Menu
```

## 4. Algorytm aktualizacji jednej klatki

`update(dt)` aktualizuje obiekty wyłącznie w stanie `Playing`. Poniższy pseudokod odzwierciedla kolejność w kodzie:

```text
update(dt):
    jeżeli m_screen != Playing:
        zakończ

    jeżeli A lub strzałka w lewo jest wciśnięta:
        m_paletka.moveLeft()
    jeżeli D lub strzałka w prawo jest wciśnięta:
        m_paletka.moveRight()

    jeżeli P jest wciśnięte:
        przechwyć stan i wypisz go w konsoli

    jeżeli O jest wciśnięte:
        czekaj na zwolnienie O
        przechwyć stan i zapisz gamestate.txt

    ogranicz pozycję paletki do okna
    przesuń piłkę o (vx, vy)
    sprawdź ściany

    dla każdego klocka:
        jeżeli wykryto kolizję:
            jeżeli klocek został zniszczony:
                zwiększ wynik o 1
            przerwij sprawdzanie klocków

    sprawdź kolizję z paletką

    jeżeli wszystkie klocki są zniszczone:
        zapisz wynik jako wygraną
        ustaw m_screen = Results
        zakończ aktualizację

    jeżeli y_piłki - promień > wysokość_okna:
        zapisz wynik jako przegraną
        ustaw m_screen = Results
```

Kolejność wpływa na zachowanie gry: piłka najpierw się przesuwa, potem sprawdzane są ściany, klocki i paletka, a na końcu warunek utraty piłki. Pętla klocków kończy się przy pierwszym trafieniu, zatem na jedną aktualizację przypada najwyżej jedno trafienie klocka.

Obsługa O zawiera aktywne oczekiwanie na zwolnienie klawisza. W tym czasie główna pętla stoi: nie ma aktualizacji, renderowania ani obsługi innych zdarzeń. P jest sprawdzane w każdej aktualizacji, więc przy dłuższym przytrzymaniu może wielokrotnie wypisywać dane.

## 5. Ruch obiektów i ograniczenia planszy

### Paletka

Paletka jest prostokątem o środku `(x, y)`, szerokości 100 i wysokości 20. Metody ruchu przesuwają ją poziomo o 8 pikseli. `clampToBounds()` ogranicza współrzędną środka:

```text
x = min(max(x, szerokość_paletki / 2),
        szerokość_okna - szerokość_paletki / 2)
```

Dzięki temu krawędź paletki nie wychodzi poza okno. Ograniczanie odbywa się po odczycie klawiszy, przed ruchem piłki.

### Piłka i ściany

Pozycja `(x, y)` opisuje środek piłki. W każdej aktualizacji:

```text
x = x + vx
y = y + vy
```

Jeśli lewa krawędź piłki przekroczy `x = 0`, program ustawia środek na `radius` i zmienia znak `vx`. Analogicznie prawa ściana ustawia środek na `width - radius`. Górna ściana ustawia `y = radius` i odwraca `vy`. Dolna krawędź nie odbija piłki.

## 6. Algorytmy kolizji

### Piłka–paletka

Kod porównuje przedziały X i Y piłki z przedziałami prostokąta paletki. Piłka jest traktowana jak kwadrat o bokach obejmujących jej średnicę (`x ± radius`, `y ± radius`), a nie jak dokładny okrąg. Kolizja jest obsługiwana tylko przy `vy > 0`, czyli przy ruchu w dół.

Po trafieniu:

1. `vy` otrzymuje wartość `-abs(vy)`, więc piłka leci w górę;
2. współrzędna Y jest korygowana tak, by piłka znalazła się nad paletką;
3. metoda zwraca `true`.

Kąt odbicia nie zależy od miejsca trafienia w paletkę — zmieniana jest tylko pionowa składowa prędkości.

### Piłka–klocek

`collideStone()` pomija klocki oznaczone jako zniszczone. Dla pozostałych porównuje zakres piłki z prostokątem klocka. Przy braku nakładania zwraca `false`.

Przy kolizji algorytm oblicza najmniejsze nakładanie na każdej osi:

```text
overlapX = min(prawa_piłki - lewa_klocka,
               prawa_klocka - lewa_piłki)

overlapY = min(dół_piłki - góra_klocka,
               dół_klocka - góra_piłki)
```

- Gdy `overlapX < overlapY`, kolizja jest uznawana za boczną: piłka jest odsuwana na lewo albo prawo i odwracane jest `vx`.
- W przeciwnym razie jest traktowana jako kolizja od góry lub dołu: piłka jest odsuwana w pionie i odwracane jest `vy`.

Po odsunięciu piłki wywoływane jest `stone.trafienie()`.

Sprawdzanie klocków jest liniowe względem ich liczby: w najgorszym przypadku każda aktualizacja sprawdza 42 klocki, czyli złożoność czasowa wynosi `O(n)` dla `n` elementów w `m_bloki`.

## 7. Tworzenie klocków, HP i punktacja

`setupBlocks()` najpierw czyści wektor, a następnie tworzy 7 wierszy po 6 klocków. Wysokość klocka wynosi 25 pikseli, a odstęp 2 piksele. Szerokość jest obliczana ze wzoru:

```text
blockWidth = (640 - (6 - 1) * 2) / 6 = 105 pikseli
```

Wiersze mają kolejno:

| Wiersze (liczone od 1) | HP klocka | Kolor |
|---|---:|---|
| 1 | 3 | niebieski |
| 2–3 | 2 | żółty |
| 4–7 | 1 | czerwony |

Każde trafienie zmniejsza HP o 1. Po osiągnięciu 0 klocek otrzymuje flagę zniszczenia i jego `draw()` przestaje rysować prostokąt. Klocek nadal pozostaje w wektorze podczas bieżącej rozgrywki, ale nie jest już renderowany ani ponownie trafiany. Wynik wzrasta dopiero przy przejściu klocka do stanu zniszczonego, nie przy każdym trafieniu.

## 8. Historia wyników

`results.txt` to osobny plik od zapisu rozgrywki. Każdy wiersz zawiera liczbę zniszczonych klocków i literę: `W` oznacza wygraną, a `L` przegraną.

Przykładowy format:

```text
11 L
8 W
15 L
```

Wiersze są zapisane od najstarszego do najnowszego. Liczby w przykładzie są poglądowe; gra nie zapisuje nagłówka. Przy wyświetlaniu lista jest odwracana, więc najnowszy wynik pojawia się na górze.

1. Przy starcie `loadResults()` odczytuje wynik i literę statusu do `m_results`. Brak pliku oznacza pustą listę, a nie błąd uruchomienia gry.
2. Po zakończeniu rundy `saveResult()` dopisuje `m_score` oraz status wygranej lub przegranej do kopii listy.
3. Jeżeli lista ma ponad 5 wpisów, usuwane są najstarsze.
4. `writeResults()` otwiera plik z `std::ios::trunc` i zapisuje całą listę od nowa.
5. `renderResults()` wyświetla status ostatniej rundy oraz wpisy historii w odwrotnej kolejności, czyli od najnowszego.

Po zapisaniu plik zawiera maksymalnie pięć wyników. Przy odczycie `loadResults()` również ogranicza dłuższy plik do pięciu najnowszych wpisów i zapisuje skróconą listę. `writeResults()` sprawdza, czy plik się otworzył oraz czy zapis zakończył się poprawnie. Brak pliku przy pierwszym uruchomieniu jest dozwolony; zostanie on utworzony przy zapisie pierwszego wyniku. Runda kończy się wygraną po zniszczeniu wszystkich klocków albo przegraną po wypadnięciu piłki, naciśnięciu Escape w trakcie gry lub zamknięciu okna.

## 9. Format i cykl życia zapisu stanu

`gamestate.txt` zapisuje stan aktualnej planszy. Nie jest to ten sam mechanizm co `results.txt`.

### Format pliku

Plik jest tekstowy, a liczby rozdzielone są spacjami. Każdy rekord znajduje się w osobnym wierszu:

| Wiersz | Zawartość |
|---|---|
| 1 | `paddleX paddleY` |
| 2 | `ballX ballY velocityX velocityY` |
| 3 | liczba rekordów klocków |
| kolejne | `blockX blockY width height hp` — po jednym rekordzie na klocek |

Współrzędne, prędkości i rozmiary są liczbami zmiennoprzecinkowymi; liczba rekordów i `hp` są liczbami całkowitymi. Podział na wiersze ułatwia czytanie rekordów.

Schematyczny przykład (właściwy plik musi zawierać dokładnie tyle rekordów klocków, ile podano w trzecim wierszu):

```text
518 440
560 323 -4 -3
36
0 0 105 25 3
107 0 105 25 3
...
```

`savetofile()` otwiera plik do zapisu, co zastępuje jego poprzednią zawartość.

Podczas zapisu `capture()` kopiuje pozycje paletki i piłki, prędkość piłki oraz pozycję, rozmiar i HP wszystkich obiektów w wektorze klocków. Oznacza to, że zapis może zawierać również klocki z HP równym 0.

### Odtwarzanie

Po wybraniu opcji wczytywania:

1. `loadFromFile()` próbuje otworzyć plik; gdy otwarcie się nie powiedzie, zwraca `false`, a ekran pozostaje w menu.
2. Odczytane są pozycje paletki i piłki, prędkość piłki oraz rekordy klocków.
3. `applyToGamestate()` ustawia paletkę i piłkę oraz czyści dotychczasowy wektor klocków.
4. Tworzone są wyłącznie klocki, dla których `hp > 0`.
5. `Game` wylicza wynik jako `42 - liczba_odtworzonych_klocków` i przechodzi do `Playing`.

`results.txt` i `gamestate.txt` to zwykłe pliki tekstowe otwierane względem bieżącego folderu roboczego. Powinny być dostępne w folderze, z którego uruchomiono grę. Brak `gamestate.txt` nie blokuje nowej gry, ale opcja wczytywania pozostanie w menu.

### Sekwencja zapisu i odczytu

```mermaid
sequenceDiagram
    actor Gracz
    participant Game
    participant Plik as gamestate.txt

    Gracz->>Game: naciska O
    Game->>Plik: zapisuje pozycje i klocki

    Gracz->>Game: wybiera Wczytaj zapis
    Game->>Plik: odczytuje zapisany stan
    Plik-->>Game: pozycje i klocki
    Game-->>Gracz: wznawia grę
```

## 10. Ograniczenia

- `gamestate.txt` i `results.txt` są otwierane względem **bieżącego folderu roboczego procesu**, pliki muszą być dostępne w tym folderze.
- Ścieżka do czcionki jest bezwzględna i specyficzna dla Windows. Brak pliku Arial powoduje wyjątek podczas tworzenia menu.
- `loadFromFile()` sprawdza otwarcie pliku, ale nie sprawdza wyniku każdego odczytu ani zakresu liczby klocków. Uszkodzony lub niepełny zapis może więc doprowadzić do nieprawidłowych danych.
- `savetofile()` nie sprawdza, czy plik otworzył się poprawnie ani czy wszystkie dane zostały zapisane, mimo że wypisuje komunikat o zapisie.
- Wykrywanie kolizji jest dyskretne — pozycja jest przesuwana, a dopiero później sprawdzane jest nakładanie. Przy dużej prędkości lub zmianie częstotliwości aktualizacji może to wpływać na dokładność.
- Pliki DLL powinny znajdować się obok EXE albo być dostępne przez `PATH`. Pliki tekstowe muszą być dostępne w bieżącym folderze roboczym.

## 11. Indeks plików i klas

Ta sekcja jest katalogiem projektu: wskazuje, gdzie znajduje się kod i jakie dane przechowują główne klasy. Szczegóły algorytmów ich działania opisują wcześniejsze sekcje.

### Pliki źródłowe

| Pliki | Zawartość |
|---|---|
| `main.cpp` | Punkt wejścia. Tworzy `Game` i uruchamia `run()`. |
| `Game.h`, `Game.cpp` | Koordynator gry: okno, stany ekranów, zdarzenia, aktualizacja, renderowanie, klocki i wyniki. |
| `menu.h`, `menu.cpp` | Menu, czcionka, teksty i zaznaczenie opcji. |
| `Paletka.h`, `Paletka.cpp` | Położenie, rozmiar, prędkość i kształt paletki. |
| `Pilka.h`, `Pilka.cpp` | Położenie, prędkość, promień i kształt piłki oraz metody kolizji. |
| `stone.h`, `Stone.cpp` | Klasa klocka `Stone` i rekord zapisu `BlockData`. |
| `Gamestate.h`, `Gamestate.cpp` | Przechwytywanie, zapis, odczyt i odtwarzanie stanu rozgrywki. |

### Klasy i przechowywane dane

| Klasa | Główne pola | Najważniejsze operacje |
|---|---|---|
| `Game` | `m_window`, `m_deltaClock`, `m_paletka`, `m_pilka`, `m_bloki`, `m_results`, `m_score`, `m_lastResult`, `m_hasLastResult`, `m_menu`, `m_screen`. Stałe: `WIDTH`, `HEIGHT`, `BLOCK_COLUMNS`, `BLOCK_ROWS`, `MAX_SAVED_RESULTS`. | `run()`, `processEvents()`, `update(dt)`, `render()`, `setupBlocks()`, `resetGame()`, `loadResults()`, `finishGame()`, `saveResult()`, `writeResults()`, `renderResults()`. |
| `Menu` | `sf::Font font`, `vector<sf::Text> menu`, indeks `selectedItem`; stała `MAX_LICZBA_POZIOMOW = 4`. | Konstruktor ładuje czcionkę i tworzy opcje; `przesunG()` / `przesunD()` zmieniają zaznaczenie; `draw()` rysuje menu; gettery udostępniają wybór i czcionkę. |
| `Paletka` | Środek `x`, `y`, `szerokosc`, `wysokosc`, `predkosc` ,`sf::RectangleShape shape`. | Ruch w lewo/prawo, ograniczenie do okna, ustawianie pozycji, gettery i rysowanie. |
| `Pilka` | Środek `x`, `y`, prędkość `vx`, `vy`, `radius` , `sf::CircleShape shape`. | Ruch, odbicia od osi X/Y, kolizje ze ścianami, paletką i klockiem, ustawianie pozycji/prędkości, gettery i rysowanie. |
| `Stone` | `m_punktyZycia`, `m_jestZniszczony`, tablica kolorów; klasa dziedziczy po `sf::RectangleShape`. | Trafienie i zmiana HP, aktualizacja koloru, sprawdzenie zniszczenia, odczyt HP i rysowanie. |
| `BlockData` | `x`, `y`, `rozmiarX`, `rozmiarY`, `hp`. | Prosta struktura danych do odtworzenia jednego klocka. |
| `Gamestate` | Pozycja paletki, pozycja i prędkość piłki, `vector<BlockData> blocks`. | `capture()`, `savetofile()`, `loadFromFile()`, `applyToGamestate()`, diagnostyczne `print()`. |

`Game::Screen` jest prywatnym typem wyliczeniowym z wartościami `Menu`, `Playing` i `Results`. `Game` posiada obiekty paletki, piłki i menu oraz przechowuje klocki w wektorze. `Gamestate` przechowuje kopię potrzebnych wartości, a nie cały obiekt `Game`.

### Pliki uruchomieniowe i dane

| Plik | Rola |
|---|---|
| `app.exe` | Skompilowana wersja gry dla 64-bitowego Windows. |
| `sfml-graphics-3.dll`, `sfml-system-3.dll`, `sfml-window-3.dll` | Biblioteki SFML wymagane przez program. |
| `libgcc_s_seh-1.dll`, `libstdc++-6.dll`, `libwinpthread-1.dll` | Biblioteki środowiska uruchomieniowego MinGW używane przez EXE. |
| `gamestate.txt` | Dane ostatniego stanu rozgrywki; szczegółowy format znajduje się w sekcji 9. |
| `results.txt` | Wyniki zakończonych rund; szczegółowy format znajduje się w sekcji 8. |

### Dodatkowo

- [Zrzuty ekranu](zrzuty-ekranu.md)

 ----
 _Olaf Brzozowski WEiA ARiSS sem.3 208806 projekt 1_