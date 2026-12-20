#pragma once

class reglement {
private:
    long m_montant_cotisation;
    long m_penalite_retard;
    long m_penalite_absence;

    int m_taux_interet;
    int m_delai_remboursement;

public:
    reglement();
    long montant_cotisation() const;
    long penalite_retard() const;
    long penalite_absence() const;

    int taux_interet() const;
    int delai_remboursement() const;
    bool definir_cotisation(long montant);
    bool definir_penalite_retard(long montant);
    bool definir_penalite_absence(long montant);

    bool definir_taux_interet(int taux);
    bool definir_delai_remboursement(int delai);

    long montant_a_rembourser(long capital) const;
};