#include "operation.h"

     int operation::membre_id() const { return m_membre;}
     long operation::montant() const { return m_montant;}
     long cotisation:: effet_sur_la_caisse() const {return montant();}
     const char* cotisation:: type() const { return "Cotisation";}
         long pret:: effet_sur_la_caisse() const { return -montant();}
         const char* pret:: type() const { return "Pret" ;}
         long pret:: montant_du() const { return montant()+ montant()*m_taux/100;}
 long penalite:: effet_sur_la_caisse() const{ return montant();}
 const char* penalite:: type() const { return "Penalite";}  
   int operation::seance() const{
       return m_seance;
   }
   int pret::echeance() const{
       return m_echeance;
   }
   int pret:: taux() const{ return m_taux;}
   long remboursement::effet_sur_la_caisse() const{ return montant();}
   const char* remboursement:: type() const{ return "remboursement";}
   long distribution::effet_sur_la_caisse() const{ return -montant();}
   const char* distribution::type() const{ return "distribution";}