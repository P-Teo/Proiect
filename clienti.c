#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include <unistd.h>

#include <fcntl.h>



int main() {

  

    int fifo;



    // Deschidem FIFO-ul în modul de scriere

    fifo = open("fifo", O_WRONLY);

    if (fifo == -1) {

        printf("nu putem deschide codita");

        exit(EXIT_FAILURE);

    }



    char comanda[100];

    // Citim comenzi de la tastatură și le trimitem serverului

    do{

        

        printf("Type your command: ");

        fgets(comanda, sizeof(comanda), stdin);

      

        ssize_t isNotFull = write(fifo, comanda, strlen(comanda)+1);

        if (isNotFull == -1) {

            printf("nu se poate scrie in coada..");

            exit(EXIT_FAILURE);

        }



         int isQuitCommand = strncmp(comanda, "quit", 4);

         if (isQuitCommand == 0) {

                printf("oprire client\n");

                break;  

         }

    }while(1);



    close(fifo);  // Închidem FIFO-ul

unlink("fifo");
    return 0;

}
