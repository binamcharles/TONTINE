#include "etat_de_ecran.h"

etat_ecran::etat_ecran(tontine& t)
    : membre_choisi(-1), m_tontine(t), m_onglet(onglet::membres) {
    m_historique.push_back(t.caisse());
}

onglet etat_ecran::courant() const { return m_onglet; }

void etat_ecran::choisir(onglet o) { m_onglet = o; }

long etat_ecran::lire_montant() const {
    if (saisie_montant.empty()) return -1;
    long v = 0;
    for (int i = 0; i < (int)saisie_montant.size(); i++) {
        char c = saisie_montant[i];
        if (c < '0' || c > '9') return -1;
        v = v * 10 + (c - '0');
        if (v > 100000000L) return -1;
    }
    return v;
}

void etat_ecran::noter_caisse() {
    m_historique.push_back(m_tontine.caisse());
}

void etat_ecran::ajouter_membre() {
    if (saisie_nom.empty()) {
        message = "Nom vide";
        return;
    }
    membre_choisi = m_tontine.ajouter_membre(saisie_nom);
    saisie_nom.clear();
    message = "Membre ajoute";
}

void etat_ecran::retirer_membre_choisi() {
    if (membre_choisi < 0) {
        message = "Choisis un membre";
        return;
    }
    if (!m_tontine.retirer_membre(membre_choisi)) {
        message = "Membre deja parti";
        return;
    }
    message = "Membre parti";
}

void etat_ecran::cotiser() {
    long montant = lire_montant();
    if (membre_choisi < 0 || montant <= 0) {
        message = "Membre ou montant invalide";
        return;
    }
    if (!m_tontine.cotiser(membre_choisi, montant)) {
        message = "Cotisation refusee";
        return;
    }
    saisie_montant.clear();
    noter_caisse();
    message = "Cotisation enregistree";
}

void etat_ecran::penaliser() {
    long montant = lire_montant();
    if (membre_choisi < 0 || montant <= 0) {
        message = "Membre ou montant invalide";
        return;
    }
    if (!m_tontine.penaliser(membre_choisi, montant)) {
        message = "Penalite refusee";
        return;
    }
    saisie_montant.clear();
    noter_caisse();
    message = "Penalite enregistree";
}

void etat_ecran::seance_suivante() {
    m_tontine.seance_suivante();
    noter_caisse();
    message = "Seance suivante";
}

int etat_ecran::nb_points() const { return (int)m_historique.size(); }

long etat_ecran::point(int i) const { return m_historique[i]; }