/**
 * @file controlli.c
 * @brief Implementazione delle funzioni di controllo per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico
 * (829734)
 * @date 5-11-2025
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "controlli.h"
#include "dati.h"

/**
 * @brief Controlla e acquisisce la scelta dell'utente
 * @param scelta Puntatore alla variabile dove memorizzare la scelta
 */
void controllo_scelta(int *scelta) {
    scanf("%d", scelta);
    while(getchar() != '\n');
}
/**
 * @brief Controlla se l'input di tipo stringa non è vuoto
 * @param input Stringa da controllare
 * @return 1 se l'input non è vuoto, 0 altrimenti
 */
int controlla_input_vuoto(const char *input) {
    return input != NULL && input[0] != '\0';
}

/**
 * @brief Controlla se la quantità è valida (maggiore di zero)
 * @param quantita Quantità da controllare
 * @return 1 se la quantità è valida, 0 altrimenti
 */
int controlla_quantita_valida(double quantita) {
    return quantita > 0;
}

/**
 * @brief Controlla se una criptovaluta esiste nell'array
 * @param arrCry Array di criptovalute
 * @param cryptoName Nome della criptovaluta da cercare
 * @return 1 se la criptovaluta esiste, 0 altrimenti
 */
int controlla_crypto_esiste(array_crypto arrCry, const char *cryptoName) {
    for (int i = 0; i < getArrayCryptoSize(arrCry); i++) {
        cryptovaluta c = getCryptoAt(arrCry, i);
        if (strcmp(getCryptoName(c), cryptoName) == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Controlla se la dimensione di un array è entro un limite massimo
 * @param size Dimensione attuale dell'array
 * @param max_size Limite massimo consentito
 * @return 1 se la dimensione è entro il limite, 0 altrimenti
 */
int controlla_limite_array(int size, int max_size) {
    return size < max_size;
}

/**
 * @brief Controlla se uno username esiste già nell'array di utenti
 * @param arrUs Array di utenti
 * @param username Username da cercare
 * @return 1 se lo username esiste, 0 altrimenti
 */
int controlla_username_esistente(array_utenti arrUs, const char *username) {
    for (int i = 0; i < getArrayUsersSize(arrUs); i++) {
        utente u = getUtenteAt(arrUs, i);
        if (strcmp(getUsername(u), username) == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Controlla se una criptovaluta è presente nel wallet di un utente
 * @param u Utente da controllare
 * @param cryptoName Nome della criptovaluta da cercare
 * @return 1 se la criptovaluta è presente, 0 altrimenti
 */
int controlla_crypto_nel_wallet(utente u, const char *cryptoName) {
    return trovaIndiceCryptoWallet(u, cryptoName) != -1;
}

/**
 * @brief Controlla se un utente ha una quantità sufficiente di una criptovaluta
 * @param u Utente da controllare
 * @param cryptoName Nome della criptovaluta
 * @param quantita Quantità richiesta
 * @return 1 se l'utente ha una quantità sufficiente, 0 altrimenti
 */
int controlla_quantita_sufficiente(utente u, const char *cryptoName, double quantita) {
    int index = trovaIndiceCryptoWallet(u, cryptoName);
    if (index == -1) return 0;
    return getWalletCryptoAmount(u, index) >= quantita;
}
