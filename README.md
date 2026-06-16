# Bibliotekos knygu apskaita

## Projekto tikslas
Sukurti paprasta C++ konsoline programa, kuri leidzia valdyti bibliotekos knygu sarasa ir pritaiko strukturinio programavimo principus.

## Pasirinktos temos aprasymas
Pasirinkta tema - bibliotekos knygu apskaita. Programa saugo knygu duomenis tekstiniame faile, leidzia perziureti knygas, prideti naujas, redaguoti esamas ir istrinti nereikalingus irasus.

## Programos funkcionalumas
Programa turi meniu principu veikiancia vartotojo sasaja. Naudotojas gali pasirinkti veiksmus:

1. Rodyti visas knygas.
2. Rodyti viena knyga pagal ID.
3. Prideti nauja knyga.
4. Redaguoti knygos duomenis.
5. Istrinti knyga.
6. Ieskoti knygos pagal pavadinima arba autoriu.
7. Rikiuoti knygas pagal isleidimo metus.
8. Rodyti statistika.
0. Baigti darba.

## CRUD operacijos
- Create - naujos knygos pridejimas.
- Read - visu knygu arba vienos knygos perziura.
- Update - knygos duomenu redagavimas.
- Delete - knygos istrynimas pagal ID.

## Papildomos funkcijos
Programoje yra daugiau nei dvi papildomos funkcijos:

- Paieska pagal pavadinima arba autoriu.
- Rikiavimas pagal isleidimo metus.
- Statistikos skaiciavimas: kiek knygu yra bibliotekoje ir kiek yra paimta.

## Naudojami failai
- main.cpp - pagrindinis programos kodas.
- knygos.txt - pradinis duomenu failas. Jame yra 15 knygu irasu.

Failo formatas:

ID;Pavadinimas;Autorius;Metai;Busena

Busena:
- 1 - knyga yra bibliotekoje;
- 0 - knyga paimta.

## Programos paleidimas
Programa paleidziama su C++ kompiliatoriumi.

Svarbu, kad failas knygos.txt butu tame paciame aplanke.

## Naudotos programavimo konstrukcijos
Programoje panaudota:

- kintamieji ir pagrindiniai duomenu tipai;
- if, else ir switch sakiniai;
- for ir do-while ciklai;
- funkcijos;
- struct struktura;
- strukturu masyvas;
- duomenu nuskaitymas is failo;
- duomenu irasymas i faila.
