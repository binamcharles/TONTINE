#pragma once
#include "tontine.h"
#include "membre.h"
#include "operation.h"
#include <vector>

struct BilanMembre {
    long verse = 0;
    long recu = 0;
    long doit = 0;
};

std::vector<membre> quiNaPasCotise(const tontine& t, int numeroSeance);
long resteEnCaisseApresPaiement(const tontine& t, long montantDonne);
long caisseALaSeance(const tontine& t, int numeroSeance);
bool estPretEnRetard(const tontine& t, int idMembre, int seanceActuelle);
BilanMembre bilanSiMembrePart(const tontine& t, int idMembre);