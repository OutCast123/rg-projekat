# Projekat SV

Projekat studenta Strahinje Vasiljevic broj indeksa mi121/2024 za predmet Računarska Grafika


## Implementacije

* Shaderi u odvojenim fajlovima sa klasom za lakši rad

* Crna pozadina, četiri kvadranta sa različitim teksturama

* Shift + K + (r | g | b) menja boju K-tog kvadranta na odgovarajuću boju

* Shift + K + t uključuje (isključuje) mešanje teksture K-tog kvadranta sa bojom tog kvadranta

* F menja način filtriranja svih tekstura (GL_LINEAR / GL_NEAREST)

* Automatska rekompilacija šejdera: kada se .vs ili .fs fajl promeni na disku, šejder se ponovo kompajlira i linkuje. Ako novi kod ima grešku, ostaje prethodni šejder

* Esc gasi aplikaciju

* Postavljanje kvadranata preko model matrice

* Crtanje X, Y, Z osa pomoću linija

* Crtanje X, Y ravni kao poluprozirne popunjene površine, ograničene na [-2.0, 2.0]

* Postavljene 4 teksturisane kocke

* Slobodno kretanje po sceni: WASD, Space, Ctrl i pogled mišem, klasa Kamera

*Dodato zaključavanje kamere na pod pritiskom C ograničeno na iscrtani pod i zabranjen ulazak u kocke