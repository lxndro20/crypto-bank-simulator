/**
 * @file funzioni.h
 * @brief Dichiarazione delle funzioni principali per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#ifndef FUNZIONI_H
#define FUNZIONI_H

#include "dati.h"

// Menu principale
void apriMenu(array_utenti arrUs, array_crypto arrCry);

// Autenticazione utenti
int registraUtente(array_utenti arrUs);
utente login(array_utenti arrUs);

// Menu utente
void apriMenuUtente(utente utenteLoggato, array_crypto arrCry, array_utenti arrUs);
void visualizzaWallet(utente u);

// Operazioni crypto
void mostraCryptosDisponibili(array_crypto arrCry);
void eseguiTransazione(utente u, array_crypto arrCry, array_utenti arrUs, const char* tipo);
void ordinaCryptoPerPrezzoADT(array_crypto arrCry);
//banner grafici
void banner_principale();
void banner_utente();
#endif
