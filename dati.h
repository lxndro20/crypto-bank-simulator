/**
 * @file dati.h
 * @brief Dichiarazione delle strutture dati e delle funzioni di accesso per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#ifndef DATI_H
#define DATI_H

#define N 100
#define MAX_WALLET 10
#define MAX_CRYPTO_NAME 20
#define MAX_USERNAME 50
#define MAX_PASSWORD 50

// Tipi opachi
typedef struct User* utente;
typedef struct Crypto* cryptovaluta;
typedef struct arrayUsers* array_utenti;
typedef struct arrayCrypto* array_crypto;

// Prototipi per la gestione delle struct
array_utenti crea_array_utenti();

array_crypto crea_array_crypto();

// Getter e Setter per User
const char* getUsername(utente u);
const char* getPassword(utente u);
int getWalletSize(utente u);
void setWalletSize(utente u, int size);
void setWalletEntry(utente u, int index, const char* cryptoName, double amount);
double getWalletAmount(utente u, const char* cryptoName);

// Getter e Setter per ArrayUsers
int getArrayUsersSize(array_utenti arr);
utente getUtenteAt(array_utenti arr, int index);

// Funzioni per aggiungere utenti
void aggiungiUtente(array_utenti arr, const char* username, const char* password);
// Getter e Setter per Crypto
const char* getCryptoName(cryptovaluta c);
double getCryptoPrice(cryptovaluta c);
void setCryptoPrice(cryptovaluta c, double price);

// Getter e Setter per ArrayCrypto
int getArrayCryptoSize(array_crypto arr);
cryptovaluta getCryptoAt(array_crypto arr, int index);

// Funzioni per aggiungere crypto
void aggiungiCrypto(array_crypto arr, const char* nome, double prezzo);
// Getter per le voci specifiche del wallet
const char* getWalletCryptoName(utente u, int index);
double getWalletCryptoAmount(utente u, int index);

// Funzioni per le transazioni
int compraCrypto(utente u, cryptovaluta c, double quantita);
int vendiCrypto(utente u, cryptovaluta c, double quantita);
double calcolaCostoTransazione(cryptovaluta c, double quantita);
int haSaldoSufficiente(utente u, double costo);
int trovaIndiceCryptoWallet(utente u, const char* cryptoName);
void aggiungiCryptoAlWallet(utente u, const char* cryptoName, double quantita);
// Getter per il saldo USD
double getSaldoUSD(utente u);
// Aggiungi in dati.h dopo gli altri prototipi:
void caricaUtentiDaFile(array_utenti arr, const char* filename);
void apriMenu(array_utenti arrUs, array_crypto arrCry);
// Aggiungi questo prototipo
void scambiaCrypto(array_crypto arr, int i, int j);
#endif
