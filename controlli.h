/**
 * @file controlli.h
 * @brief Dichiarazione delle funzioni di controllo per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#ifndef CONTROLLI_H
#define CONTROLLI_H

#include "dati.h"

// Controlli input utente
void controllo_scelta(int *scelta);
int controlla_input_vuoto(const char *input);
int controlla_quantita_valida(double quantita);

// Controlli dati
int controlla_crypto_esiste(array_crypto arrCry, const char *cryptoName);
int controlla_limite_array(int size, int max_size);
int controlla_username_esistente(array_utenti arrUs, const char *username);

// Controlli wallet
int controlla_crypto_nel_wallet(utente u, const char *cryptoName);
int controlla_quantita_sufficiente(utente u, const char *cryptoName, double quantita);

#endif
