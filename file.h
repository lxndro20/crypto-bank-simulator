/**
 * @file file.h
 * @brief Dichiarazione delle funzioni di caricamento e salvataggio dei dati per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#ifndef FILE_H
#define FILE_H

#include "dati.h"
void caricaCryptoDaFile(array_crypto arr, const char* filename);
void caricaUtentiDaFile(array_utenti arr, const char* filename);
void salvaUtentiSuFile(array_utenti arr, const char* filename);

#endif
