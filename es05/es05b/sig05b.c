#include <stdio.h>
#include <unistd.h>
#include <signal.h>

// Funzione che gestisce i segnali ricevuti
void gestore_segnale(int num_segnale) {
    printf("\nHo ricevuto il segnale numero: %d\n", num_segnale);
}

int main() {
    // Registriamo alcuni segnali comuni per non far chiudere bruscamente il programma
    signal(SIGINT, gestore_segnale);   // Segnale 2 (Ctrl+C da tastiera)
    signal(SIGUSR1, gestore_segnale);  // Segnale 10 (Segnale utente 1)
    signal(SIGTERM, gestore_segnale);  // Segnale 15 (Terminazione standard)

    // Stampiamo anche il PID così è facile inviare segnali da un altro terminale
    printf("Il mio PID è: %d\n", getpid());
    printf("Programma in attesa di segnale... (premi Ctrl+C per testare)\n");

    // Mette il programma in pausa finché non arriva un segnale
    pause();

    // Questa parte viene eseguita DOPO che il gestore_segnale ha finito
    printf("Il programma ha ripreso l'esecuzione e ora termina normalmente.\n");

    return 0;
}
