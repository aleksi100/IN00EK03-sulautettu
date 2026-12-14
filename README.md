# V2T1 – Liikennevalot RGB-ledillä

Tekijä: Aleksi Eskola

## Tehtävä

## Viikko2:
Liikennevalot laitteen RGB-ledillä taskeihin perustuen ja tilakonetta käyttäen.
Pohjana `esimerkit/1_RTOS_osa1/led_example.c` ja `button_example.c`.

## Vikko3:
Valosekmentin vastaanotto sarjaportista.
Ohjelma hyväksyy komenneto muodossa [KOMENTO],[AIKA][TERMINOINTI]

Komennot:
    R: red
    G: green
    Y: yellow
    T: repeat

Esimerkki:
    R,1000\n
    G,800\n
    Y,1200\n
    T\n

Terminnissa käytin \r sijaan \n sillä minun sarjaporttiohjelmassa enter lähetti \n. Tätä voi kuitenkin helposti muuttaa koodista.

Kahta T komentoa ei saa lähettää peräkkäin!
Mitään muita komentoja tai värejä ei tueta ja ohjalma todennäköisesti kaatuu jos käytetään vääriä komentoja!

## Viikko 4

Tehtävän suoritus suunnitelma
(X) : Oma debug taski jonne kaikki muut taskit lähettää debug viestit fifon kautta.(1p)
(X) : Logitus päälle ja pois komennon kautta (1p)
(!) : Liikennevalojen ajoitukset (1p)
(X) : Lisää ajoituksia (1p)
(X) : Assertit (1p)

En ole ihan varma tuosta sekvenssin ajoituksesta koska koodissani ei oikeen ole käsitystä mikä on sekvenssi vaan jokainen värin komento tulee omana yksikkänään dispatcherille ja käsittelee sen. Ei ole oikein tapaa kertoa mistä jokin tietty sekvenssi alkaa ja milloin se loppuu. Tähän poikkeuksena on tallennettu repeat sekvenssi.

## Viikko 5

1. Kopioin 4_Unit_testing kansion tähän projektiin.
2. Kehitin time_parse funktion sekä sitä tukevat testit.
3. Integroin time_parse funktion toteutuksen projektiin omana tiedostona joka tuli mukaa käännökseen.
4. Timerin "hälyttäessä" alkaa ledit vilkkua nopeasti.
5. Lisäominaisuutena tein timerin virhekoodien logitus tekstimuodossa. Ja lisäsin testejä tälle toteutukselle.
6. Näitä tehdessä refactoroin ja selkeytin komentojen käsittelylogiikkaa.

## Viikko 6
1. Lisäsin robottiin testejä TDD menetelmällä.
2. Lisäsin aikamerkkijonon testejä joita jo testattiin yksikkötesteillä mutta nyt on koko ketju testissä ja hardware mukana.

Testien vakaudessa oli paljon haasteita sillä testit jätti laudan eri tilaan kuin alussa jolloin seuraava testiajo menisi pieleen. Tämän ratkaisin C clear komennolla joka korjasi asian. Myös syötteen käsittelyssä oli ongelmia sillä robotti antaa dataa nopeampaa entä nykyinen käsittelijä pystyy käsittelemään. Koitin firmware puolella parantaa vastaanoton prioriteettiä mutta se on silti liian hidas ja tarvittaisiin interrupt pohjainen vastaanotto. Lopulta korjasin ongelman rotbotti scriptin sleep komennoilla.
