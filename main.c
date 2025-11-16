/** 
 * @file main.c
 * @brief Punto di ingresso principale per la gestione della banca di criptovalute
 * @author Simone Lorusso (826907), Simone Epifani (827204), Alessandro D'Amico (829734)
 * @date 5-11-2025
 */

#include <stdio.h>
#include <stdlib.h>
#include "dati.h"
#include "file.h"
#include "controlli.h"
#include "funzioni.h"

/**
 * @brief Funzione principale
 * @return Codice di uscita
 */
int main()
{
    array_crypto arrCry = crea_array_crypto();
    caricaCryptoDaFile(arrCry, "dati/cryptos.txt");

    array_utenti arrUs = crea_array_utenti();
    caricaUtentiDaFile(arrUs, "dati/utenti.txt");

    apriMenu(arrUs, arrCry);

    // Libera la memoria alla fine
    free(arrCry);
    free(arrUs);

    return 0;
}
