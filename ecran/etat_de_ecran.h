#pragma once
#include <string>
#include <vector>
#include "../modele/tontine.h"

enum class onglet { membres, seance, caisse };

class etat_ecran {
public:
    explicit etat_ecran(tontine& t);

    onglet courant() const;
    void choisir(onglet o);

    std::string saisie_nom;
    std::string saisie_montant;
    int membre_choisi;
    std::string message;

    void ajouter_membre();
    void retirer_membre_choisi();
    void cotiser();
    void penaliser();
    void seance_suivante();

    int nb_points() const;
    long point(int i) const;

private:
    long lire_montant() const;
    void noter_caisse();

    tontine& m_tontine;
    onglet m_onglet;
    std::vector<long> m_historique;
};