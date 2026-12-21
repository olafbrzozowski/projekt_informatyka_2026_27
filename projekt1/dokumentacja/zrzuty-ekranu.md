# Zrzuty ekranu

W tym dokumencie umieszczone są zrzuty ekranu pokazujące najważniejsze elementy i akcje w grze.

## Menu główne

Menu głowne podzielone jest na 4 wiersze, z któych każdy pełni swoją funkcję:
 - [Nowa gra](zrzuty-ekranu.md#nowa-gra)

 ![Nowa gra](obrazy/menu.png)

 - [Ostatnie wyniki](zrzuty-ekranu.md#ostatnie-wyniki)

 ![Ostatnie wyniki](obrazy/ostatnie_wyniki.png)

 - [Wczytaj ostatni zapis gry](zrzuty-ekranu.md#wczytaj-ostatni-zapis-gry)

 ![Wczytaj ostatni zapis gry](obrazy/wczytaj_ostatni.png)

 - [Wyjscie](zrzuty-ekranu.md#wyjscie)
 
 ![Wyjscie](obrazy/wyjscie.png)

## Nowa gra

tworzy nową grę startującą od początkowych ustalonych wartości obiektów.
![Nowa gra](obrazy/nowa_gra.png)

## Ostatnie wyniki

Odpala widok ostatnich 5 wyników zapisanych w pliku `results.txt`. Format wyświetlanych wyników:

`[L/W] - [liczba zniszczonych klocków] - [PRZEGRANA/WYGRANA]`

![Ostatnie wyniki](obrazy/wyniki.png)

Po kliknięciu Enter lub Escape można wrócić do widoku [Menu głownego](zrzuty-ekranu.md#menu-główne)

Format pliku `results.txt`:
![Results](obrazy/results.png)

## Wczytaj ostatni zapis gry

Wybór tej opcji pozwala na załadowanie stanu gry z pliku `gamestate.txt`

Format pliku `gamestate.txt`, gdzie pierwsza linijka to pozycja `X` i `Y` paletka, druga linijka to pozycja `X` i `Y` piłki oraz prędkość w osi `OX` i `OY`, trzecia linijka to liczba klocków, reszta linii to pozycje poszczególnych klocków oraz ich `hp`.
![Gamestate](obrazy/gamestate.png)

## Wyjscie

Wybór tej opcji powoduje wyjście z okna gry.

## Rozgrywka
 Przykładowy zrzut ekranu podczas rozgrywki

 ![Gra](obrazy/zniszczony_klocek.png)

Na tym zrzucie keranu widać możliwość noszczenia większej ilości klocków, po kolorze można rozpoznać ilość `hp` danego klocka, niebieski - 3, żółty - 2, czerwony - 1.

 ![Zniszcozne klocki](obrazy/zniszczone_klocki.png)

 Po wgraniu lub przegraniu pokazuje się [ekran z wynikiem](zrzuty-ekranu.md#ostatnie-wyniki) oraz 4 poprzednimi wynikami 

## Terminal

W terminalu wyświetlane są komunikaty akcji dziejących się w grze. Przykładowe komunikaty:

![Komunikaty](obrazy/komunikaty_terminal.png)

Dodatkowo możliwa jest opcja wypisania w terminalu aktualnego stanu gry przez kliknięcie przycisku `P` podczas rozgrywki.

![Stan gry](obrazy/stan_gry_P.png)

 ----
 _Olaf Brzozowski WEiA ARiSS sem.3 208806 projekt 1_