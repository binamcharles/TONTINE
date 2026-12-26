#include "tontine.h"

         tontine::tontine() : m_caisse(0), m_prochain_id(0), m_seance(0) {}

         tontine::~tontine() {
             for (int i = 0; i < (int)m_operations.size(); i++) delete m_operations[i];
             for (int i = 0; i < (int)m_prets.size(); i++) delete m_prets[i];
         }

         int tontine::ajouter_membre(const std::string& nom) {
             int id = m_prochain_id;
             m_prochain_id++;
             m_membres.push_back(membre(id, nom));
             return id;
         }

         bool tontine::retirer_membre(int id) {
             int i = indice_membre(id);
             if (i < 0 || !m_membres[i].actif()) return false;
             m_membres[i].quitter();
             return true;
         }

         bool tontine::cotiser(int id, long montant) {
             if (!est_actif(id) || montant <= 0) return false;
             operation* op = new cotisation(id, montant, numero_seance());
             m_caisse += op->effet_sur_la_caisse();
             m_operations.push_back(op);
             return true;
         }

         bool tontine::penaliser(int id, long montant) {
             if (!est_actif(id) || montant <= 0) return false;
             operation* op = new penalite(id, montant, numero_seance());
             m_caisse += op->effet_sur_la_caisse();
             m_operations.push_back(op);
             return true;
         }

         bool tontine::preter(int id, long montant, int taux, int echeance) {
             if (!est_actif(id) || montant <= 0 || montant > m_caisse) return false;
             pret* p = new pret(id, montant, taux, echeance, numero_seance());
             m_caisse += p->effet_sur_la_caisse();
             m_prets.push_back(p);
             return true;
         }

         bool tontine::rembourser_pret(int id) {
             for (int i = 0; i < (int)m_prets.size(); i++) {
                 if (m_prets[i]->membre_id() == id) {
                     long montant = m_prets[i]->montant_du();
                 operation* op = new remboursement(id, montant, numero_seance());    
                     m_caisse += op->effet_sur_la_caisse();
                     m_operations.push_back(op);
                     delete m_prets[i];
                     m_prets.erase(m_prets.begin() + i);
                     return true;
                 }
             }
             return false;
         }

         long tontine::caisse() const { return m_caisse; }

         int tontine::nb_membres() const { return (int)m_membres.size(); }

         int tontine::nb_membres_actifs() const {
             int n = 0;
             for (int i = 0; i < (int)m_membres.size(); i++) {
                 if (m_membres[i].actif()) n++;
             }
             return n;
         }

         int tontine::nb_operations() const {
             return (int)(m_operations.size() + m_prets.size());
         }

         const membre& tontine::membre_a(int i) const { return m_membres[i]; }

         const operation& tontine::operation_a(int i) const {
             int n = (int)m_operations.size();
             if (i < n) return *m_operations[i];
             return *m_prets[i - n];
         }

         int tontine::numero_seance() const { return m_seance + 1; }

         void tontine::seance_suivante() { m_seance++; }

         int tontine::beneficiaire() const {
             int n = nb_membres_actifs();
             if (n == 0) return -1;
             int cible = m_seance % n;
             int vu = 0;
             for (int i = 0; i < (int)m_membres.size(); i++) {
                 if (m_membres[i].actif()) {
                     if (vu == cible) return m_membres[i].id();
                     vu++;
                 }
             }
             return -1;
         }

         int tontine::indice_membre(int id) const {
             for (int i = 0; i < (int)m_membres.size(); i++) {
                 if (m_membres[i].id() == id) return i;
             }
             return -1;
         }

         bool tontine::est_actif(int id) const {
             int i = indice_membre(id);
             return i >= 0 && m_membres[i].actif();
             }
             reglement& tontine::obtenir_reglement() {
                 return m_reglement;
             }

             const reglement& tontine::obtenir_reglement() const {
                 return m_reglement;
             }

             bool tontine::cotiser_reglementaire(int id) {
                 return cotiser(id, m_reglement.montant_cotisation());
             }

             bool tontine::penaliser_retard(int id) {
                 return penaliser(id, m_reglement.penalite_retard());
             }

             bool tontine::preter_reglementaire(int id, long montant) {
                 int taux = m_reglement.taux_interet();

                 int echeance = numero_seance()
                              + m_reglement.delai_remboursement();

                 return preter(id, montant, taux, echeance);
             }
         
