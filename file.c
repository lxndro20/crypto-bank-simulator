/**
 * @file file.c
 * @brief Implementazione delle funzioni di caricamento e salvataggio dei dati per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dati.h"

/**
 * @brief Carica le criptovalute da un file nell'array di criptovalute
 * @param arrCry Array di criptovalute in cui caricare i dati
 * @param filename Nome del file da cui caricare le criptovalute
 * @return void
 */
void caricaCryptoDaFile(array_crypto arrCry, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Errore apertura file cryptos");
        return;
    }

    char nome[30];
    double prezzo;
    int count = 0;

    while (fscanf(fp, "%s %lf", nome, &prezzo) == 2 && count < N) {
        aggiungiCrypto(arrCry, nome, prezzo);
        count++;
    }

    fclose(fp);
    printf("Caricate %d cryptovalute\n", count);
}

/**
 * @brief Salva le criptovalute su un file dall'array di criptovalute
 * @param arrCry Array di criptovalute da salvare
 * @param filename Nome del file su cui salvare le criptovalute
 * @return void
 */
void caricaUtentiDaFile(array_utenti arrUs, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Errore apertura file utenti");
        return;
    }

    char username[50];
    char password[50];
    int numCryptos;
    int count = 0;

    while (fscanf(fp, "%s %s", username, password) == 2) {
        // Leggi il numero di cryptovalute possedute
        if (fscanf(fp, "%d", &numCryptos) != 1) {
            break;
        }

        // Aggiungi l'utente
        aggiungiUtente(arrUs, username, password);

        // Ottieni l'utente appena aggiunto
        utente u = getUtenteAt(arrUs, getArrayUsersSize(arrUs) - 1);

        // Sovrascrivi il wallet con i dati dal file
        setWalletSize(u, 0); // Resetta il wallet

        // Leggi le cryptovalute del wallet dal file
        for (int i = 0; i < numCryptos && i < MAX_WALLET; i++) {
            char cryptoName[20];
            double amount;
            if (fscanf(fp, "%s %lf", cryptoName, &amount) == 2) {
                setWalletEntry(u, i, cryptoName, amount);
            }
        }
        setWalletSize(u, numCryptos);

        count++;
    }

    fclose(fp);
    printf("Caricati %d utenti\n", count);
}

/**
 * @brief Salva gli utenti su un file dall'array di utenti
 * @param arrUs Array di utenti da salvare
 * @param filename Nome del file su cui salvare gli utenti
 * @return void
 */
void salvaUtentiSuFile(array_utenti arrUs, const char* filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Errore apertura file utenti in scrittura");
        return;
    }

    for (int i = 0; i < getArrayUsersSize(arrUs); i++) {
        utente u = getUtenteAt(arrUs, i);

        // Scrivi username e password
        fprintf(fp, "%s %s\n", getUsername(u), getPassword(u));

        // Scrivi il numero di cryptovalute nel wallet
        fprintf(fp, "%d\n", getWalletSize(u));

        // Scrivi tutte le cryptovalute nel wallet
        for (int j = 0; j < getWalletSize(u); j++) {
            fprintf(fp, "%s %.4f\n",
                   getWalletCryptoName(u, j),
                   getWalletCryptoAmount(u, j));
        }
    }

    fclose(fp);
    printf("Utenti salvati correttamente\n");
}
