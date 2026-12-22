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
Paletka.h, Paletka.cpp -co  tuj jest
Pilka.h, Pilka.cpp
Stone.h, Stone.cpp
Pocisk.h, Pocisk.cpp
Game.h, Game.cpp
GameSave.h - umożliwia zapis i wczytanie gry
Menu.h
main.cpp - program realizujący 
run.bat - plik kompilujący pliki cpp
zapis.txt - plik tekstowy z zapisanymi wartościami, umożliwiający wznowienie gry
paletka.png, tekstury.png - pliki graficzne zawierające tekstury





# Uruchamianie gry
Krok 1: Kompilacja wszystkich plików cpp poprzez uruchomienie run.bat
Krok 2: Uruchomienie pliku sfml-app.exe


## Przykładowe działanie gry

Widok menu

<img width="799" height="633" alt="image" src="https://github.com/user-attachments/assets/27918c3d-26ce-482f-ab7c-44976070693f" />

Widok okna rozgrywki 

<img width="797" height="630" alt="image" src="https://github.com/user-attachments/assets/617c9cb5-2e06-41c6-92d7-6115e9f2d557" />

Widok okna po rozgrywce 

<img width="800" height="634" alt="image" src="https://github.com/user-attachments/assets/c9ec79f2-ad4e-4847-b0f8-df58565f2514" />

Widok terminala

<img width="1459" height="461" alt="image" src="https://github.com/user-attachments/assets/e147c706-32c6-495f-8e47-641577486bd6" />

