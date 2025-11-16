/**
 * @file funzioni.c
 * @brief Implementazione delle funzioni principali per la gestione della banca di criptovalute 
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dati.h"
#include "file.h"
#include "controlli.h"
#include "funzioni.h"

/**
 * @brief Apre il menu principale dell'applicazione
 * @param arrUs Array di utenti
 * @param arrCry Array di criptovalute
 */
void apriMenu(array_utenti arrUs, array_crypto arrCry) {
    utente utenteLoggato = NULL;

    while (1) {
        banner_principale();
        printf("Scelta:");
        int scelta = 0;
        controllo_scelta(&scelta);
        switch (scelta) {
            case 1:
                if (registraUtente(arrUs)) {
                    salvaUtentiSuFile(arrUs, "dati/utenti.txt");
                }
                break;

            case 2:
                utenteLoggato = login(arrUs);
                if (utenteLoggato) {
                    visualizzaWallet(utenteLoggato);
                    apriMenuUtente(utenteLoggato, arrCry, arrUs);
                    salvaUtentiSuFile(arrUs, "dati/utenti.txt");
                }
                break;

            case 3:
                printf("Uscita effettuata.\n");
                return;

            default:
                printf("Errore: scelta non valida.\n");
                continue;
        }
    }
}

/**
 * @brief Registra un nuovo utente nell'array di utenti
 * @param arrUs Array di utenti
 * @return 1 se la registrazione ha avuto successo, 0 altrimenti
 */
int registraUtente(array_utenti arrUs) {
    char username[50], password[50];

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);


    if (!controlla_input_vuoto(username) || !controlla_input_vuoto(password)) {
        printf("Username e password non possono essere vuoti!\n");
        return 0;
    }

    if (controlla_username_esistente(arrUs, username)) {
        printf("Username gi� esistente!\n");
        return 0;
    }

    if (!controlla_limite_array(getArrayUsersSize(arrUs), N)) {
        printf("Limite massimo utenti raggiunto!\n");
        return 0;
    }


    aggiungiUtente(arrUs, username, password);
    printf("Registrazione completata per %s\n", username);
    return 1;
}

/**
 * @brief Esegue il login di un utente
 * @param arrUs Array di utenti
 * @return Puntatore all'utente loggato, NULL se il login fallisce
 */
utente login(array_utenti arrUs)
{
    char username[50], password[50];

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    for (int i = 0; i < getArrayUsersSize(arrUs); i++)
    {
        utente u = getUtenteAt(arrUs, i);
        if (strcmp(getUsername(u), username) == 0)
        {
            if (strcmp(getPassword(u), password) == 0)
            {
                printf("Login effettuato come %s\n", username);
                return u;
            }
            else
            {
                printf("Password errata!\n");
                return NULL;
            }
        }
    }

    printf("Utente non trovato!\n");
    return NULL;
}

/**
 * @brief Visualizza il wallet di un utente
 * @param u Utente di cui visualizzare il wallet
 */
void visualizzaWallet(utente u)
{
    printf("\n--- Portafoglio di %s ---\n", getUsername(u));
    for (int i = 0; i < getWalletSize(u); i++)
    {
        printf("%s: %.4f\n",
               getWalletCryptoName(u, i),
               getWalletCryptoAmount(u, i));
    }
}

/**
 * @brief Apre il menu utente dopo il login
 * @param utenteLoggato Utente loggato
 * @param arrCry Array di criptovalute
 * @param arrUs Array di utenti
 */
void apriMenuUtente(utente utenteLoggato, array_crypto arrCry, array_utenti arrUs)
{
    int sceltaUtente;

    while (1)
    {
        banner_utente();
        printf("Scelta: ");

        controllo_scelta(&sceltaUtente);

        switch (sceltaUtente)
        {
        case 1:
            mostraCryptosDisponibili(arrCry);
            break;
        case 2:
            eseguiTransazione(utenteLoggato, arrCry, arrUs, "buy");
            salvaUtentiSuFile(arrUs, "dati/utenti.txt");
            break;
        case 3:
            eseguiTransazione(utenteLoggato, arrCry, arrUs, "sell");
            salvaUtentiSuFile(arrUs, "dati/utenti.txt");
            break;
        case 4:
            visualizzaWallet(utenteLoggato);
            break;
        case 5:
            ordinaCryptoPerPrezzoADT(arrCry);
            printf("Criptovalute ordinate per prezzo.\n");
            break;
        case 6:
            printf("Logout effettuato.\n");
            return;
        default:
            printf("Errore: Inserisci un numero tra 1 e 6.\n");
            continue;
        }
    }
}

/**
 * @brief Mostra le criptovalute disponibili con i loro prezzi
 * @param arrCry Array di criptovalute
 */
void mostraCryptosDisponibili(array_crypto arrCry)
{
    printf("\n--- Cryptovalute disponibili ---\n");
    for (int i = 0; i < getArrayCryptoSize(arrCry); i++)
    {
        cryptovaluta c = getCryptoAt(arrCry, i);
        printf("%s: $%.2f\n", getCryptoName(c), getCryptoPrice(c));
    }
}

/**
 * @brief Ordina le criptovalute per prezzo in ordine crescente usando l'ADT
 * @param arrCry Array di criptovalute
 */
void ordinaCryptoPerPrezzoADT(array_crypto arrCry)
{
    // Implementazione bubble sort
    int n = getArrayCryptoSize(arrCry);
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            cryptovaluta c1 = getCryptoAt(arrCry, j);
            cryptovaluta c2 = getCryptoAt(arrCry, j + 1);

            if (getCryptoPrice(c1) > getCryptoPrice(c2))
            {

                scambiaCrypto(arrCry, j, j + 1);
            }
        }
    }
}

/**
 * @brief Esegue una transazione di acquisto o vendita di criptovalute
 * @param u Utente che effettua la transazione
 * @param arrCry Array di criptovalute
 * @param arrUs Array di utenti
 * @param tipo Tipo di transazione ("buy" o "sell")
 */
void eseguiTransazione(utente u, array_crypto arrCry, array_utenti arrUs, const char* tipo) {
    char cryptoName[20];
    double quantita;

    printf("Inserisci nome crypto: ");
    scanf("%s", cryptoName);
    printf("Inserisci quantita: ");
    scanf("%lf", &quantita);

    if (!controlla_quantita_valida(quantita)) {
        printf("Quantit� non valida!\n");
        return;
    }

    if (!controlla_crypto_esiste(arrCry, cryptoName)) {
        printf("Criptovaluta non trovata!\n");
        return;
    }

    cryptovaluta crypto = NULL;
    for (int i = 0; i < getArrayCryptoSize(arrCry); i++) {
        cryptovaluta c = getCryptoAt(arrCry, i);
        if (strcmp(getCryptoName(c), cryptoName) == 0) {
            crypto = c;
            break;
        }
    }

    if (strcmp(tipo, "buy") == 0) {
        compraCrypto(u, crypto, quantita);
    } else if (strcmp(tipo, "sell") == 0) {
        vendiCrypto(u, crypto, quantita);
    }


}

/**
 * @brief Visualizza il banner principale
 */
void banner_principale() {
    printf("\n");
    printf("|----------------------------------------------------------|\n");
    printf("|                     CRYPTO BANK                          |\n");
    printf("|                  La tua banca digitale                   |\n");
    printf("|                   per cryptovalute                       |\n");
    printf("|----------------------------------------------------------|\n");
    printf("|  [1]  Registrati    [2]  Login    [3]  Esci              |\n");
    printf("|----------------------------------------------------------|\n");

}

/**
 * @brief Visualizza il banner del menu utente
 */
void banner_utente() {
    printf("\n");
    printf("|----------------------------------------------------------|\n");
    printf("|                       MENU UTENTE                        |\n");
    printf("|----------------------------------------------------------|\n");
    printf("|  [1]   Lista Crypto    [2]   Compra    [3]   Vendi       |\n");
    printf("|  [4]   Portafoglio     [5]   Ordina    [6]   Logout      |\n");
    printf("|----------------------------------------------------------|\n");
}
