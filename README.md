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


