#pragma once
#include <string>
#include <vector>
#include "operation.h"
#include "membre.h"
#include "reglement.h"

class tontine {
public:
    tontine();
    ~tontine();
    tontine(const tontine&) = delete;
    tontine& operator=(const tontine&) = delete;
    bool echanger_tours(int idA, int idB);

    int ajouter_membre(const std::string& nom);
    bool retirer_membre(int id);
    bool cotiser(int id, long montant);
    bool penaliser(int id, long montant);
    bool preter(int id, long montant, int taux, int echeance);
    bool rembourser_pret(int id);

    long caisse() const;
    int nb_membres() const;
    int nb_membres_actifs() const;
    int nb_operations() const;

    const membre& membre_a(int i) const;
    const operation& operation_a(int i) const;
    int numero_seance() const;
    int beneficiaire() const;
    void seance_suivante();
    
    reglement& obtenir_reglement();
    const  reglement& obtenir_reglement() const ;
    
    bool cotiser_reglementaire(int id);
    bool penaliser_retard(int id);
    bool preter_reglementaire(int id, long montant);

private:
    int indice_membre(int id) const;
    bool est_actif(int id) const;
    reglement m_reglement;

    std::vector<membre> m_membres;
    std::vector<operation*> m_operations;
    std::vector<pret*> m_prets;
    long m_caisse;
    int m_prochain_id;
    int m_seance;
};