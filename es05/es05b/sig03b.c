#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void gestore_segnali(int sig) {
    if (sig == SIGUSR1) {
        printf("\nSegnale 1 ricevuto - LED VERDE acceso\n");
    } 
    else if (sig == SIGUSR2) {
        printf("\nSegnale 2 ricevuto - LED ROSSO acceso\n");
    } 
    else if (sig == SIGINT) {
        printf("\nTerminazione richiesta dall'utente\n");
        exit(0);
    }

    // Ri-registra i segnali così non si disattivano dopo il primo utilizzo
    signal(SIGUSR1, gestore_segnali);
    signal(SIGUSR2, gestore_segnali);
}

int main() {
    // Colleghiamo i tre segnali alla stessa funzione gestore
    signal(SIGUSR1, gestore_segnali);
    signal(SIGUSR2, gestore_segnali);
    signal(SIGINT, gestore_segnali);

    // Stampiamo il PID per comodità
    printf("Programma avviato. PID: %d\n", getpid());
    printf("In attesa di segnali (SIGUSR1, SIGUSR2, SIGINT)...\n");

    // Loop infinito che aspetta i segnali senza consumare CPU
    while (1) {
        pause();
    }

    return 0;
}
