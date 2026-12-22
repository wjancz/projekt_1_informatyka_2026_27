# projekt_informatyka_2026_27
## Cel gry
Celem gry jest wyeliminowanie wszystkich bloków przez gracza, zdobywając jednocześnie najwięcej punktów. W tym celu ma do dyspozycji dwa narzędzia - piłkę oraz pociski. Piłka odbija zmieniając kierunek ruchu na przeciwny odbijając się od paletki, z kolei pociski są wystrzeliwane z odpowiednim odstępem czasowym od siebie. Za strącenie bloku piłką użytkownik zdobywa 10 punktów, a za użycie pocisków 5 punktów (za każdy strącony blok). Jednocześnie gracz nie może dopuścić aby piłka spadła poniżej poziomu planszy - wtedy gra się kończy. 

## Sterowanie
Sterowanie w grze odbywa się w następujący sposób:
 - ruch w lewo (klawisz A lub strzałka w lewo)
 - ruch w prawo (klawisz D lub strzałka w prawo)
 - strzał pociskami (spacja)
 - zapis gry (klawisz F5)
 - powrót do menu (klawisz ESCAPE)

Z kolei obsługa menu:
- opcja w górę (stzałka w górę)
- opcja w dół (strzałka w dół)
- wybierz opcję (klawisz Enter)
- wyjście z menu (opcja WYJDŹ)



## Pliki
- Paletka.h; Paletka.cpp - klasa paletki, deklaracja funkcji; definicje funkcji
- Pilka.h; Pilka.cpp - klasa piłka oraz funkcje
- Stone.h; Stone.cpp - klasa stone
- Pocisk.h; Pocisk.cpp - klasa pocisk
- Game.h; Game.cpp - logika gry
- GameSave.h - umożliwia zapis i wczytanie gry
- Menu.h - tworzy menu i je obsługuje
- main.cpp - obsługa głównej pętli programu
- run.bat - plik kompilujący i linkujący pliki cpp
- zapis.txt - plik tekstowy z zapisanymi wartościami, umożliwiający wznowienie gry
- paletka.png; tekstury.png - pliki graficzne zawierające tekstury



## Testowanie gry
Pozwala przetestować podstawową logikę zdarzeń w odizolowaniu od aplikacji

Krok 1: Kompilacja pliku testy.cpp oraz plików klas cpp

Krok 2: Uruchomienie testy.exe

## Uruchamianie gry
Krok 1: Kompilacja wszystkich plików cpp poprzez uruchomienie run.bat

Krok 2: Uruchomienie pliku sfml-app.exe


## Przykładowe działanie gry

### Widok menu

<img width="799" height="633" alt="image" src="https://github.com/user-attachments/assets/27918c3d-26ce-482f-ab7c-44976070693f" />

### Widok okna rozgrywki 

<img width="797" height="630" alt="image" src="https://github.com/user-attachments/assets/617c9cb5-2e06-41c6-92d7-6115e9f2d557" />

### Widok okna po rozgrywce 

<img width="800" height="634" alt="image" src="https://github.com/user-attachments/assets/c9ec79f2-ad4e-4847-b0f8-df58565f2514" />

### Widok terminala

<img width="1459" height="461" alt="image" src="https://github.com/user-attachments/assets/e147c706-32c6-495f-8e47-641577486bd6" />

### Testowanie 

<img width="1495" height="234" alt="image" src="https://github.com/user-attachments/assets/471de8bf-8c47-4b09-807f-6d6c42c425ee" />

### Po celowym zmienieniu warunku na nieprawdziwy (zmiana współrzędnej x na wartość większą)

<img width="1485" height="80" alt="image" src="https://github.com/user-attachments/assets/1b9c2c89-446a-4410-ad07-5d0882533a70" />


