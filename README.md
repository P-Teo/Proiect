# Proiect Client-Server C - Autentificare Utilizatori

Acest proiect implementează un sistem simplu **client-server** în C, folosind **FIFO (named pipes)** și **pipe-uri anonime** pentru comunicarea între procese. Proiectul permite autentificarea utilizatorilor, logout-ul și gestionarea mai multor utilizatori conectați simultan.

---

## Structura proiectului

- `server.c` – Codul sursă al serverului care gestionează autentificarea și logout-ul utilizatorilor.  
- `clienti.c` – Codul sursă al clientului care trimite comenzi către server prin FIFO.  
- `utilizatori` – Fișier text ce conține lista utilizatorilor validați.  

---

## Funcționalități

### Server
- Ascultă comenzi prin FIFO (`fifo`) și procesează fiecare comandă într-un proces copil.
- Permite logarea unui utilizator existent (`login : <username>`).  
- Permite logout-ul unui utilizator (`logout : <username>`).  
- Gestionează mai mulți utilizatori conectați simultan, verificând dacă un utilizator este deja logat.
- Oprește serverul la comanda `quit`.  

### Client
- Trimite comenzi către server prin FIFO (`fifo`).  
- Permite tastarea și trimiterea comenzilor `login`, `logout` și `quit`.  
- Este responsabil doar de transmiterea comenzilor; serverul gestionează logica autentificării.  

---

## Fișier utilizatori
- Fiecare linie conține un nume de utilizator valid.  
- Exemplu de conținut:
user1
user2
user3

---

## Compilare și rulare

### Compilare
- gcc -o server server.c
- gcc -o client clienti.c

### Rulare
- Porniți serverul într-un terminal:
./server
- Porniți clientul într-un alt terminal:
./client

- În client, trimiteți comenzi, de exemplu:
login : user1
logout : user1
quit

Serverul va afișa informații despre autentificări și logout-uri.

---

## Note

- Proiectul este realizat în C, pe Linux/Ubuntu.
- Folosește FIFO (named pipes) pentru comunicarea între procese și pipe-uri anonime pentru transmiterea rezultatelor între procese copil și părinte.
- Gestionarea mai multor utilizatori logați este făcută folosind un array de structuri User.
- Codul este modular și respectă bune practici.


