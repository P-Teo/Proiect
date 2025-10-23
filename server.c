#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include <unistd.h>

#include <fcntl.h>

#include <sys/stat.h>

#include <stdbool.h>



int okuser(char *username);

void check_login(char *comanda, int wpipe);

bool logout(const char *username);



bool isLogged = false;



typedef struct {

    char username[50];

    bool isLogged;

} User;



#define MAX_USERS 10

User users[MAX_USERS]; // Aranjament pentru utilizatori

int currentUserCount = 0;



bool logout(const char *username) {

    for (int i = 0; i < currentUserCount; i++) {

        if (strcmp(users[i].username, username) == 0) {

            if (users[i].isLogged) { // Verifică dacă utilizatorul este logat

                users[i].isLogged = false; // Deconectează utilizatorul

                printf("Utilizator %s deconectat cu succes.\n", username);

                

                // Eliminăm utilizatorul din structura users

                for (int j = i; j < currentUserCount - 1; j++) {

                    users[j] = users[j + 1]; // Mutăm utilizatorii înapoi pentru a umple golul

                }

                currentUserCount--; // Reducem numărul de utilizatori

                return true; // Returnăm true că utilizatorul a fost deconectat

            } else {

                printf("Utilizatorul %s nu este conectat.\n", username);

                return false; // Returnăm false că utilizatorul nu era logat

            }

        }

    }

    printf("Utilizatorul %s nu este înregistrat.\n", username);

    return false; // Returnăm false că utilizatorul nu a fost găsit

}

void check_login(char *comanda, int wpipe) {



        comanda += strlen("login : "); // Move pointer to the start of the username



        char *username = (char*)malloc(strlen(comanda) + 1);

        if (username == NULL) {

            printf("Eroare: nu s-a putut aloca memoria pentru username\n");

           

        }

        strcpy(username, comanda);

      username[strcspn(username, "\n")] = '\0';

       

       

        

     if (okuser(username)) {

        // Verificăm dacă utilizatorul este deja logat

        for (int i = 0; i < currentUserCount; i++) {

                            printf("Utilizatorul %s \n", users[i].username);

            if (strcmp(users[i].username, username) == 0) {

                if (users[i].isLogged) {

                

                    printf("Utilizatorul %s este deja logat.\n", username);

                    free(username);

                    isLogged = false;

                    write(wpipe, &isLogged, sizeof(isLogged)); // Notifică că eșuează logarea



                    return;

                }

            }

        }

        



        // Scriem în pipe că utilizatorul este valid și că se poate autentifica

        isLogged = true;

        write(wpipe, &isLogged, sizeof(isLogged));



    } else {

        // Scriem în pipe că utilizatorul nu este valid

        isLogged = false;

        printf("Utilizator invalid: %s\n", username);

        write(wpipe, &isLogged, sizeof(isLogged));

    }



        free(username); 

    

}





int okuser(char *username) {

    int ok = 0;

    FILE *cfg_file = fopen("utilizatori", "r");

    if (!cfg_file) {

        printf("Eroare: fisierul nu poate fi deschis\n");

        return ok;      

    }



    char *linie_fisier = (char*)malloc(sizeof(username)+1); 

    if (linie_fisier == NULL) {

        printf("Eroare: nu s-a putut aloca memoria\n");

        fclose(cfg_file);

        return ok;

    }





    

    while (fscanf(cfg_file, "%s", linie_fisier) != EOF) {

        if (strcmp(linie_fisier, username) == 0) {

            ok = 1;  // Utilizator valid găsit

            break;

        }

    }



    free(linie_fisier); 

    fclose(cfg_file); 

    return ok;  

}



int main() {

    

    int fifo;
	
    int pipes[2];



  // Create the pipe

    if (pipe(pipes) == -1) {

        exit(EXIT_FAILURE);

    }


unlink("fifo");
    // Creăm FIFO-ul (dacă nu există deja)

    if (mkfifo("fifo", 0777) == -1) {

        exit(EXIT_FAILURE);

    }



    // Deschidem FIFO-ul în modul de citire

    fifo = open("fifo", O_RDONLY);

    if (fifo == -1) {

        exit(EXIT_FAILURE);

    }



    char comanda[100];

    // Ascultăm comenzi și procesăm fiecare comandă într-un proces copil

    do{

        ssize_t message_in_bytes = read(fifo, comanda, sizeof(comanda) - 1);

        /*  */

        if (message_in_bytes > 0) {

            

            comanda[message_in_bytes] = '\0'; // Termină șirul citit



            if (strncmp(comanda, "quit", 4) == 0) {

                printf("oprire server\n");

                return 0;  

            }



            if (strncmp(comanda, "logout", 6) == 0) 

            {

            char username[50];

            sscanf(comanda, "logout : %s", username); // Citește utilizatorul din comandă

             bool logoutSuccess = logout(username);

            write(pipes[1], &logoutSuccess, sizeof(logoutSuccess)); // Scrie în pipe dacă logout a avut succes



            continue; // Trecem la următoarea iterație a buclei

       	    }



            pid_t pid = fork();

           if (pid == 0) { // Proces copil

                if (strncmp(comanda, "login", 5) == 0) {

                    check_login(comanda, pipes[1]);  // Procesul copil verifică autentificarea

                }

                exit(0); // Procesul copil se închide aici

            }



            if (pid > 0) {

                // Citim din pipe rezultatul autentificării

                read(pipes[0], &isLogged, sizeof(isLogged));



                if (isLogged) {

                    // Dacă autentificarea a reușit, copiem utilizatorul și incrementăm contorul

                    comanda[strcspn(comanda, "\n")] = '\0'; // Elimină newline-ul din comanda originală



                    char *username = (char *)malloc(strlen(comanda) + 1);

                    strcpy(username, comanda + strlen("login : "));



                    // Copiem username-ul în structura `User` în procesul părinte

                    strcpy(users[currentUserCount].username, username);

                    users[currentUserCount].isLogged = true;

                    currentUserCount++;  // Incrementăm contorul de utilizatori



                    printf("Utilizator %s autentificat cu succes! Current user count: %d\n", username, currentUserCount);



                    free(username);  // Eliberăm memoria

                } else {

                    // Dacă autentificarea a eșuat

                    printf("Autentificare eșuată.\n");

                }

            }

        }

    }while(1);



    close(fifo);

    unlink("fifo");  

    close(pipes[1]);

    close(pipes[0]);

    return 0;

}
