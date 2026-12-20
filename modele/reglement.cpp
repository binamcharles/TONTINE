#include "reglement.h"
reglement::reglement()
    : m_montant_cotisation(5000),
      m_penalite_retard(500),
      m_penalite_absence(1000),
      m_taux_interet(10),
      m_delai_remboursement(3)
{
}

long reglement::montant_cotisation() const {
    return m_montant_cotisation;
}

long reglement::penalite_retard() const {
    return m_penalite_retard;
}

long reglement::penalite_absence() const {
    return m_penalite_absence;
}

int reglement::taux_interet() const {
    return m_taux_interet;
}

int reglement::delai_remboursement() const {
    return m_delai_remboursement;
}
bool reglement::definir_cotisation(long montant) {
    if (montant <= 0)
        return false;

    m_montant_cotisation = montant;
    return true;
}

bool reglement::definir_penalite_retard(long montant) {
    if (montant < 0)
        return false;

    m_penalite_retard = montant;
    return true;
}

bool reglement::definir_penalite_absence(long montant) {
    if (montant < 0)
        return false;

    m_penalite_absence = montant;
    return true;
}

bool reglement::definir_taux_interet(int taux) {
    if (taux < 0)
        return false;

    m_taux_interet = taux;
    return true;
}

bool reglement::definir_delai_remboursement(int delai) {
    if (delai <= 0)
        return false;

    m_delai_remboursement = delai;
    return true;
}
long reglement::montant_a_rembourser(long capital) const {
    if (capital <= 0)
        return 0;

    return capital + (capital * m_taux_interet) / 100;
}