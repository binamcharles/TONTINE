#include "requetes.h"
#include <cstdio>


std::vector<membre> quiNaPasCotise(const tontine& t, int numeroSeance) {
    std::vector<membre> absents;
    for (int i = 0; i < t.nb_membres(); i++) {
        const membre& m = t.membre_a(i);
        if (!m.actif()) continue;

        bool aPaye = false;
        for (int j = 0; j < t.nb_operations(); j++) {
            const operation& op = t.operation_a(j);
            const cotisation* c = dynamic_cast<const cotisation*>(&op);
            if (c != nullptr && c->membre_id() == m.id() && c->seance() == numeroSeance) {
                aPaye = true;
            }
        }
        if (!aPaye) absents.push_back(m);
    }
    printf("Seance %d : %d membre(s) n'ont pas cotise\n", numeroSeance, (int)absents.size());
    return absents;
}


long resteEnCaisseApresPaiement(const tontine& t, long montantDonne) {
    long reste = t.caisse() - montantDonne;
    printf("Caisse avant : %ld - Donne : %ld = Reste : %ld\n", t.caisse(), montantDonne, reste);
    return reste;
}


long caisseALaSeance(const tontine& t, int numeroSeance) {
    long caisse = 0;
    for (int j = 0; j < t.nb_operations(); j++) {
        const operation& op = t.operation_a(j);
        if (op.seance() > numeroSeance) continue;

        if (dynamic_cast<const cotisation*>(&op) != nullptr) caisse += op.montant();
        if (dynamic_cast<const penalite*>(&op) != nullptr) caisse += op.montant();
        if (dynamic_cast<const remboursement*>(&op) != nullptr) caisse += op.montant();
        if (dynamic_cast<const pret*>(&op) != nullptr) caisse -= op.montant();
        if (dynamic_cast<const distribution*>(&op) != nullptr) caisse -= op.montant();
    }
    printf("Caisse a la seance %d : %ld\n", numeroSeance, caisse);
    return caisse;
}


bool estPretEnRetard(const tontine& t, int idMembre, int seanceActuelle) {
    for (int j = 0; j < t.nb_operations(); j++) {
        const operation& op = t.operation_a(j);
        const pret* p = dynamic_cast<const pret*>(&op);
        if (p != nullptr && p->membre_id() == idMembre) {
            if (seanceActuelle > p->echeance()) {
                printf("Pret membre %d : EN RETARD (echeance %d, on est a %d)\n", idMembre, p->echeance(), seanceActuelle);
                return true;
            }
        }
    }
    printf("Pret membre %d : A JOUR\n", idMembre);
    return false;
}

// 6. Bilan membre qui part
BilanMembre bilanSiMembrePart(const tontine& t, int idMembre) {
    BilanMembre b;
    for (int j = 0; j < t.nb_operations(); j++) {
        const operation& op = t.operation_a(j);
        if (op.membre_id() != idMembre) continue;
        if (dynamic_cast<const cotisation*>(&op) != nullptr) b.verse += op.montant();
        if (dynamic_cast<const penalite*>(&op) != nullptr) b.verse += op.montant();
        if (dynamic_cast<const distribution*>(&op) != nullptr) b.recu += op.montant();
        if (dynamic_cast<const pret*>(&op) != nullptr) {
            b.recu += op.montant();
            b.doit += op.montant();
        }
        if (dynamic_cast<const remboursement*>(&op) != nullptr) b.doit -= op.montant();
    }
    printf("Membre %d -> Verse : %ld | Recu : %ld | Doit : %ld\n", idMembre, b.verse, b.recu, b.doit);
    return b;
}