SKLEK SIMULATOR: REBIRTH — PSP HOMEbrew PROJECT

Ovo je PSP SDK C source projekat za izgradnju EBOOT.PBP fajla.
Nije gotov EBOOT.PBP: u ovom okruzenju nije instaliran PSPSDK/psp-gcc,
pa ne mogu da kompajliram i testiram izvrsni fajl.

Sadrzaj:
- main.c: igrica, kontrole, shop, rebirth, jaja/petovi, auto-sklek,
  kriticni sklekovi, combo, dostignuca i cuvanje.
- Makefile: konfiguracija za PSPSDK.
- Kompajliran izlaz treba da bude EBOOT.PBP.

Build (na racunaru sa instaliranim PSPSDK):
1. Otvori terminal u ovom folderu.
2. Pokreni: make
3. Ako build prodje, dobijas EBOOT.PBP.
4. Na Androidu napravi folder:
   PSP/GAME/SKLEKREBIRTH/
5. Kopiraj EBOOT.PBP u taj folder.
6. U PPSSPP-u otvori Games i pokreni Sklek Simulator Rebirth.

Kontrole:
X = sklek / potvrdi
O = kupi / potvrdi
Levo-desno = promena menija
Gore-dole = izbor nadogradnje
START = sacuvaj
SELECT = sacuvaj i izadji

Napomena:
Ovo je pocetna funkcionalna PSP homebrew implementacija. Potrebna je
kompilacija PSPSDK-om i testiranje u PPSSPP-u pre nego sto se moze smatrati
gotovom, kompatibilnom igrom. Ne menjaj ekstenziju izvornog fajla u .PBP.
