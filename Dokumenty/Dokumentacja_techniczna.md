# Opis

Gra Arkanoid to program napisany w języku c++ w oparciu o bibliotekę graficzną SFML 3.1.
Program ten został stworzony w opariu o zasady programowania obiektowego na potrzeby I projektu z przedmiotu Informatyka II w 3. semestrze na kierunku ARiSS.
Program składa się z 5 plików nagłówkowych klas, 5 plików .cpp klas oraz pliku main.cpp.

W programie występują następujące klasy:

## Klasa paletka

Klasa ta opisuje obiekt paletki w grze.
Klasa paletka składa się z 6 pól prywatnych: float x, float y, float szerokosc, float wysokosc, float predkosc, sf::RectangleShape shape oraz 10 metod publicznych:

- paletka(x, y, szerokosc, wysokosc, predkosc) - konstruktor,
- moveLeft() - ruszanie paletki w lewo,
- moveRight() - ruszanie paletki w prawo,
- clampToBounds(width) - detekcja i naprawa kolizji z granicami ekranu,
- draw(target) - rysowanie paletki,
- setPosition(n_x, n_y) - ustawianie pozycji paletki,
- getX() - getter dla koordynatu x,
- getY() - getter dla koordynatu y,
- getSzerokosc() - getter dla szerokości paletki,
- getWysokosc() - getter dla wysokości paletki.

## Klasa pilka

Klasa ta opisuje obiekt piłki w grze.
Klasa pilka składa się z 6 pól prywatnych: float x, float y, float vx, float vy, float radius, sf::CircleShape shape oraz 14 metod publicznych:

- pilka(x, y, vx, vy, radius) - konstruktor,
- move() - poruszanie piłką (zmiana pozycji o wektor prędkości),
- bounceX() - odbicie piłki w osi X (odwrócenie prędkości poziomej),
- bounceY() - odbicie piłki w osi Y (odwrócenie prędkości pionowej),
- collideWalls(width, height) - detekcja kolizji z lewą, prawą i górną krawędzią ekranu oraz odbicie piłki,
- collidePaddle(p) - detekcja kolizji z paletką i korekta pozycji piłki,
- getXp() - getter dla koordynatu x,
- getYp() - getter dla koordynatu y,
- getVxp() - getter dla składowej prędkości vx,
- getVyp() - getter dla składowej prędkości vy,
- getRadiusp() - getter dla promienia piłki,
- setPosition_pil(pn_x, pn_y) - ustawianie pozycji piłki (na potrzeby wczytywania stanu gry),
- setVelocity_pil(vn_x, vn_y) - ustawianie prędkości piłki (na potrzeby wczytywania stanu gry),
- draw(target) - rysowanie piłki

## Klasa Stone

Klasa ta opisuje obiekty bloczków w grze.
Klasa Stone (dziedzicząca po sf::RectangleShape) składa się z 4 pól prywatnych: int m_punktyZycia, bool m_jestZniszczony, sf::RectangleShape shape, `static const std::array<sf::Color, 4> m_colorLUT` oraz 6 metod publicznych:

- Stone(startPos, rozmiar, L) - konstruktor (ustawia pozycję, rozmiar, punkt odniesienia, grubość obramowania, punkty życia i kolor),
- trafienie() - obsługa trafienia bloku (zmniejsza punkty życia o 1, oznacza blok jako zniszczony przy wartości poniżej 1 i aktualizuje kolor),
- aktualizujKolor() - zmiana koloru wypełnienia bloku w zależności od liczby punktów życia na podstawie tablicy m_colorLUT,
- isDestroyed() - getter zwracający informację, czy blok został zniszczony,
- draw(target) - rysowanie bloku (tylko jeśli nie jest zniszczony),
- getHP() - getter dla aktualnej liczby punktów życia bloku.

## Klasa Game

Klasa Game zarządza główną logiką rozgrywki, ona odpowiada, za poruszanie się elementów, kolizje oraz logikę bloków. Składa się z 10 pól prywatnych: static constexpr float WIDTH, static constexpr float HEIGHT, static constexpr int ILOSC_KOLUMN, static constexpr int ILOSC_WIERSZY, static constexpr float ROZMIAR_BLOKU_Y, static constexpr float ROZMIAR_BLOKU_X, paletka m_paletka, pilka m_pilka, std::vector m_bloki, bool m_gameOver oraz 9 metod publicznych:

- Game() - konstruktor (ustawia paletkę, piłkę oraz generuje siatkę 7x6 bloków z różnym HP),
- update(dt) - aktualizacja logiki gry w każdej klatce (sterowanie paletką, ruch i kolizje piłki ze ścianami, paletką i blokami, sprawdzanie przegranej),
- render(target) - rysowanie paletki, piłki i bloków,
- isGameOver() - getter flagi końca gry,
- parametry() - tworzy obiekt gamestate z aktualnym stanem gry (do zapisu),
- getPaletka() - getter referencji do paletki (do wczytywania stanu gry),
- getPilka() - getter referencji do piłki (do wczytywania stanu gry),
- getBloki() - getter referencji do wektora bloków (do wczytywania stanu gry),
- getBlockSize() - getter wymiarów pojedynczego bloku.

## Klasa gamestate

Klasa gamestate odpowiada za przechowywanie, zapisywanie oraz wczytywanie stanu gry (wykorzystuje strukturę BlockData z polami float x, y oraz int hp).

Składa się z 4 pól prywatnych: sf::Vector2f paddlePosition, sf::Vector2f ballPosition, sf::Vector2f ballVelocity, std::vector blocks oraz 5 metod publicznych:

- gamestate(p, pi, st) - konstruktor (pobiera pozycję paletki, pozycję i prędkość piłki oraz pozycje i HP bloków),
- gamestate() - konstruktor domyślny,
- saveToFile(filename) - zapisuje stan gry do pliku tekstowego,
- loadFromFile(filename) - wczytuje stan gry z pliku tekstowego,
- apply(p, pi, st, blockSize) - ustawia wczytane parametry dla rzeczywistych obiektów gry (paletki, piłki i bloków)

## Schemat relacji między klasami

<img width="5113" height="8192" alt="SFML Brick Breaker Game Architecture-2026-12-21-143818" src="https://github.com/user-attachments/assets/e037ef3f-190a-4ab0-834b-9d90ee8b98e1" />

## main.cpp

Plik main.cpp zbiera w sobie klasy zewnętrzne poprzez klasę Game, do pliku main.cpp zaimportowana jest również klasa gamestate. W pliku main.cpp main zdefiniowane są stany programu GameState: Menu, Playing, Pause, Exiting. W main.cpp zdefiniowana jest również klasa Menu obsługującą ekran startowy z opcjami: Nowa gra, Wczytaj gre oraz Wyjscie. Funkcja main tworzy okno gry o wymiarach 800x600 pikseli z ograniczeniem do 120 klatek na sekundę, inicjalizuje obiekty Menu oraz Game i uruchamia główną pętlę programu.

W momencie, gdy currentState =

- GameState:::Playing - gra wywołuje metodę klasy Game "game.update()", co powoduje uruchomienie logiki gry i rozpoczęcie rozgrywki. Podczas, gdy ten stan jest aktywny, można zamienić stan na stan pauzy, poprzez wciśnięcie klawisza I. Można również zainicjować zapisanie stanu gry poprzez wciśnięcie klawisza P, co wywołuje metodę saveToFile().
- GameState:::Pause - podczas, gdy ten stan jest aktywny, poprzez wciśnięcie klawisza O, można wznowić rozgrywkę, przywracając stan gry do stanu Playing.
- GameState:::Menu - podczas, gdy ten stan jest aktywny możliwa jest nawigacja po menu głównym gry.
- GameState:::Exiting - po wybraniu tego stanu, program się zamyka.

## Schemat blokowy dla funkcji main:

<img width="3834" height="2240" alt="SFML Brick Breaker Game Architecture-2026-12-21-143930" src="https://github.com/user-attachments/assets/7103f06c-c393-46a5-b2ae-785c24bb9e4a" />

## Zatrzymanie gry

Zatrzymanie gry zostało wykonane dzięki rozdzieleniu pomiędzy wydarzeniami zachodzącymi w grze, a rysowaniem obecnego stanu w klasie Game.
W momencie, gdy użytkownik naciśnie klawisz "I", stan maszyny zostaje zmieniony na Pause, wywołując jedynie metodę game.render(window). W momencie naciśnięcia przycisku "O" stan maszyny zamienia się na Playing i metoda game.update(dt) ponowanie rozoczyna swoje działanie ożywiając grę.

## Zapis stanu gry

Gra zapisywana jest za pomocą funkcji saveToFile()(przy zapisie i odczycie z plików wykorzystywane są funkcje z biblioteki "fstream"), która jest metodą klasy gamestate. Metoda saveToFile korzysta z danych zebranych przez konstruktor klasy gamestate, które następnie zapisuje do pliku "saveGame.txt".

## Wczytanie stanu gry do nowej rozgrywki

Analogicznie, funkcja loadFromFile(), klasy gamestate odczytuje dane z pliku przypisując odpowiednie wartości zmiennym prywatnym klasy gamestate. Następnie metoda apply wywołana w pliku main.cpp nadaje rzeczywistym obiektom poprawne wartości poprzez dopisane do tych obiektów metody.
