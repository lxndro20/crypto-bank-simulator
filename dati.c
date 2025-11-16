/**
 * @file dati.c
 * @brief Implementazione delle strutture dati e delle funzioni di accesso per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dati.h"
#include "controlli.h"

// Definizione delle struct
/**
 * @brief Struttura per rappresentare una voce del wallet
 * @struct WalletEntry
 * @var cryptoName Nome della criptovaluta
 * @var amount Quantità posseduta
 */
typedef struct {
    char cryptoName[MAX_CRYPTO_NAME];
    double amount;
} WalletEntry;

/**
 * @brief Struttura per rappresentare un utente
 * @struct User
 * @var username Nome utente
 * @var password Password dell'utente
 * @var wallet Array di voci del wallet
 * @var walletSize Dimensione attuale del wallet
 */
struct User {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    WalletEntry wallet[MAX_WALLET];
    int walletSize;
};

/**
 * @brief Struttura per rappresentare una criptovaluta
 * @struct Crypto
 * @var cryptoName Nome della criptovaluta
 * @var price Prezzo attuale della criptovaluta
 */
struct Crypto {
    char cryptoName[MAX_CRYPTO_NAME];
    double price;
};

/**
 * @brief Struttura per rappresentare un array di utenti
 * @struct arrayUsers
 * @var slots Array di utenti
 * @var size Dimensione attuale dell'array
 */
struct arrayUsers {
    struct User slots[N];
    int size;
};

/**
 * @brief Struttura per rappresentare un array di criptovalute
 * @struct arrayCrypto
 * @var slots Array di criptovalute
 * @var size Dimensione attuale dell'array
 */
struct arrayCrypto {
    struct Crypto slots[N];
    int size;
};

// Implementazione delle funzioni

/**
 * @brief Crea e inizializza un array di utenti
 * @return Puntatore all'array di utenti creato
 */
array_utenti crea_array_utenti() {
    array_utenti arr = malloc(sizeof(struct arrayUsers));
    if (arr) {
        arr->size = 0;
    }
    return arr;
}

/**
 * @brief Crea e inizializza un array di criptovalute
 * @return Puntatore all'array di criptovalute creato
 */
array_crypto crea_array_crypto() {
    array_crypto arr = malloc(sizeof(struct arrayCrypto));
    if (arr) {
        arr->size = 0;
    }
    return arr;
}

// Getter e Setter per User
/**
 * @brief Ottiene lo username di un utente
 * @param u Utente di cui ottenere lo username
 */
const char* getUsername(utente u) {
    return u->username;
}

/**
 * @brief Ottiene la password di un utente
 * @param u Utente di cui ottenere la password
 */
const char* getPassword(utente u) {
    return u->password;
}

/**
 * @brief Ottiene la dimensione del wallet di un utente
 * @param u Utente di cui ottenere la dimensione del wallet
 */
int getWalletSize(utente u) {
    return u->walletSize;
}

/**
 * @brief Imposta la dimensione del wallet di un utente
 * @param u Utente di cui impostare la dimensione del wallet
 */
void setWalletSize(utente u, int size) {
    if (size >= 0 && size <= MAX_WALLET) {
        u->walletSize = size;
    }
}

/**
 * @brief Imposta una voce del wallet di un utente
 * @param u Utente di cui impostare la voce del wallet
 */
void setWalletEntry(utente u, int index, const char* cryptoName, double amount) {
    if (index >= 0 && index < MAX_WALLET) {
        strncpy(u->wallet[index].cryptoName, cryptoName, MAX_CRYPTO_NAME);
        u->wallet[index].amount = amount;
    }
}

/**
 * @brief Ottiene la quantità di una criptovaluta specifica nel wallet di un utente
 * @param u Utente di cui ottenere la quantità
 */
double getWalletAmount(utente u, const char* cryptoName) {
    for (int i = 0; i < u->walletSize; i++) {
        if (strcmp(u->wallet[i].cryptoName, cryptoName) == 0) {
            return u->wallet[i].amount;
        }
    }
    return 0.0;
}

// Getter e Setter per ArrayUsers

/**
 * @brief Ottiene la dimensione dell'array di utenti
 * @param arr Array di utenti
 */
int getArrayUsersSize(array_utenti arr) {
    return arr->size;
}

/**
 * @brief Ottiene un utente specifico dall'array di utenti
 * @param arr Array di utenti
 * @param index Indice dell'utente da ottenere
 */
utente getUtenteAt(array_utenti arr, int index) {
    if (index >= 0 && index < arr->size) {
        return &arr->slots[index];
    }
    return NULL;
}

/**
 * @brief Aggiunge un nuovo utente all'array di utenti
 * @param arr Array di utenti
 * @param username Nome utente del nuovo utente
 * @param password Password del nuovo utente
 */
void aggiungiUtente(array_utenti arr, const char* username, const char* password) {
    if (arr->size < N) {
        utente u = &arr->slots[arr->size];
        strncpy(u->username, username, MAX_USERNAME);
        strncpy(u->password, password, MAX_PASSWORD);
        u->walletSize = 1;

        // Imposta USD 100000 come credito iniziale
        strncpy(u->wallet[0].cryptoName, "USD", MAX_CRYPTO_NAME);
        u->wallet[0].amount = 100000.0;

        arr->size++;
    }
}

// Getter e Setter per Crypto

/**
 * @brief Ottiene il nome di una criptovaluta
 * @param c Criptovaluta di cui ottenere il nome
 */
const char* getCryptoName(cryptovaluta c) {
    return c->cryptoName;
}

/**
 * @brief Ottiene il prezzo di una criptovaluta
 * @param c Criptovaluta di cui ottenere il prezzo
 */
double getCryptoPrice(cryptovaluta c) {
    return c->price;
}

/**
 * @brief Imposta il prezzo di una criptovaluta
 * @param c Criptovaluta di cui impostare il prezzo
 */
void setCryptoPrice(cryptovaluta c, double price) {
    c->price = price;
}

// Getter e Setter per ArrayCrypto

/**
 * @brief Ottiene la dimensione dell'array di criptovalute
 * @param arr Array di criptovalute
 */
int getArrayCryptoSize(array_crypto arr) {
    return arr->size;
}

/**
 * @brief Ottiene una criptovaluta specifica dall'array di criptovalute
 * @param arr Array di criptovalute
 * @param index Indice della criptovaluta da ottenere
 */
cryptovaluta getCryptoAt(array_crypto arr, int index) {
    if (index >= 0 && index < arr->size) {
        return &arr->slots[index];
    }
    return NULL;
}

/**
 * @brief Aggiunge una nuova criptovaluta all'array di criptovalute
 * @param arr Array di criptovalute
 * @param nome Nome della nuova criptovaluta
 * @param prezzo Prezzo della nuova criptovaluta
 */
void aggiungiCrypto(array_crypto arr, const char* nome, double prezzo) {
    if (arr->size < N) {
        cryptovaluta c = &arr->slots[arr->size];
        strncpy(c->cryptoName, nome, MAX_CRYPTO_NAME);
        c->price = prezzo;
        arr->size++;
    }
}

/**
 * @brief Funzioni di supporto per le operazioni di acquisto e vendita
 * @param u Utente coinvolto nell'operazione
 * @param c Criptovaluta coinvolta nell'operazione
 * @param quantita Quantità coinvolta nell'operazione
 * @return 1 se l'operazione ha successo, 0 altrimenti
 */
const char* getWalletCryptoName(utente u, int index) {
    if (index >= 0 && index < u->walletSize) {
        return u->wallet[index].cryptoName;
    }
    return "";
}

/**
 * @brief Ottiene la quantità di una criptovaluta specifica nel wallet di un utente
 * @param u Utente di cui ottenere la quantità
 */
double getWalletCryptoAmount(utente u, int index) {
    if (index >= 0 && index < u->walletSize) {
        return u->wallet[index].amount;
    }
    return 0.0;
}

// Funzione di supporto per lo scambio

/**
 * @brief Scambia due criptovalute nell'array di criptovalute
 * @param arr Array di criptovalute
 * @param i Indice della prima criptovaluta
 * @param j Indice della seconda criptovaluta
 */
void scambiaCrypto(array_crypto arr, int i, int j) {
    if (i >= 0 && i < arr->size && j >= 0 && j < arr->size) {
        struct Crypto temp = arr->slots[i];
        arr->slots[i] = arr->slots[j];
        arr->slots[j] = temp;
    }
}

/**
 * @brief Calcola il costo totale di una transazione
 * @param c Criptovaluta coinvolta nella transazione
 * @param quantita Quantità coinvolta nella transazione
 * @return Costo totale della transazione
 */
double calcolaCostoTransazione(cryptovaluta c, double quantita) {
    return getCryptoPrice(c) * quantita;
}

/**
 * @brief Controlla se un utente ha saldo sufficiente per una transazione
 * @param u Utente da controllare
 * @param costo Costo della transazione
 * @return 1 se l'utente ha saldo sufficiente, 0 altrimenti
 */
int haSaldoSufficiente(utente u, double costo) {
    double saldoUSD = getWalletAmount(u, "USD");
    return saldoUSD >= costo;
}

/**
 * @brief Trova l'indice di una criptovaluta nel wallet di un utente
 * @param u Utente da controllare
 * @param cryptoName Nome della criptovaluta da cercare
 * @return Indice della criptovaluta nel wallet, -1 se non trovata
 */
int trovaIndiceCryptoWallet(utente u, const char* cryptoName) {
    for (int i = 0; i < getWalletSize(u); i++) {
        if (strcmp(getWalletCryptoName(u, i), cryptoName) == 0) {
            return i;
        }
    }
    return -1;
}

/**
 * @brief Aggiunge una criptovaluta al wallet di un utente
 * @param u Utente a cui aggiungere la criptovaluta
 * @param cryptoName Nome della criptovaluta da aggiungere
 * @param quantita Quantità da aggiungere
 */
void aggiungiCryptoAlWallet(utente u, const char* cryptoName, double quantita) {
    int index = trovaIndiceCryptoWallet(u, cryptoName);

    if (index != -1) {
        u->wallet[index].amount += quantita;
    } else if (getWalletSize(u) < MAX_WALLET) {
        int newIndex = getWalletSize(u);
        setWalletEntry(u, newIndex, cryptoName, quantita);
        setWalletSize(u, getWalletSize(u) + 1);
    }
}

/**
 * @brief Esegue l'acquisto di una criptovaluta da parte di un utente
 * @param u Utente che effettua l'acquisto
 * @param c Criptovaluta da acquistare
 * @param quantita Quantità da acquistare
 * @return 1 se l'acquisto ha successo, 0 altrimenti
 */
int compraCrypto(utente u, cryptovaluta c, double quantita) {
    double costo = calcolaCostoTransazione(c, quantita);
    const char* cryptoName = getCryptoName(c);

    // Controlli difensivi
    if (!haSaldoSufficiente(u, costo)) {
        printf("Saldo insufficiente! Ti servono $%.2f, hai $%.2f\n",
               costo, getWalletAmount(u, "USD"));
        return 0;
    }

    if (!controlla_limite_array(getWalletSize(u), MAX_WALLET) &&
        !controlla_crypto_nel_wallet(u, cryptoName)) {
        printf("Limite massimo cryptovalute nel wallet raggiunto!\n");
        return 0;
    }

    int usdIndex = trovaIndiceCryptoWallet(u, "USD");
    if (usdIndex != -1) {
        u->wallet[usdIndex].amount -= costo;
    }

    aggiungiCryptoAlWallet(u, cryptoName, quantita);

    printf("Acquistato %.4f %s per $%.2f\n", quantita, cryptoName, costo);
    printf("Nuovo saldo USD: $%.2f\n", getWalletAmount(u, "USD"));

    return 1;
}

/**
 * @brief Esegue la vendita di una criptovaluta da parte di un utente
 * @param u Utente che effettua la vendita
 * @param c Criptovaluta da vendere
 * @param quantita Quantità da vendere
 * @return 1 se la vendita ha successo, 0 altrimenti
 */
int vendiCrypto(utente u, cryptovaluta c, double quantita) {
    const char* cryptoName = getCryptoName(c);


    int cryptoIndex = trovaIndiceCryptoWallet(u, cryptoName);


    if (cryptoIndex == -1) {
        printf("Non possiedi %s nel tuo wallet!\n", cryptoName);
        return 0;
    }

    if (getWalletCryptoAmount(u, cryptoIndex) < quantita) {
        printf("Quantit� insufficiente di %s!\n", cryptoName);
        return 0;
    }

    double ricavo = calcolaCostoTransazione(c, quantita);


    u->wallet[cryptoIndex].amount -= quantita;

    // Se la quantit� diventa 0, rimuovi la crypto dal wallet
    if (u->wallet[cryptoIndex].amount == 0) {
        // Sposta le crypto successive per compattare l'array
        for (int i = cryptoIndex; i < getWalletSize(u) - 1; i++) {
            u->wallet[i] = u->wallet[i + 1];
        }
        setWalletSize(u, getWalletSize(u) - 1);
    }

    // Aggiungi USD al wallet
    int usdIndex = trovaIndiceCryptoWallet(u, "USD");
    if (usdIndex != -1) {
        u->wallet[usdIndex].amount += ricavo;
    }

    printf("Venduto %.4f %s per $%.2f\n", quantita, cryptoName, ricavo);
    printf("Nuovo saldo USD: $%.2f\n", getWalletAmount(u, "USD"));

    return 1;
}

/**
 * @brief Ottiene il saldo in USD di un utente
 * @param u Utente di cui ottenere il saldo
 */
double getSaldoUSD(utente u) {
    return getWalletAmount(u, "USD");
}
