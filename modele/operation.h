#pragma once
    class operation {
        private:
        int m_membre;
        long m_montant;
     public :
       operation(int membre_id, long montant) :   m_membre(membre_id), m_montant(montant) {}
       virtual ~operation(){}
       int membre_id() const;
       long montant() const ;
       virtual long effet_sur_la_caisse() const =0;
       virtual const char* type() const =0;
       
    };
    class cotisation : public operation{
        public :
        cotisation(int membre_id, long montant) : operation(membre_id,montant){}
       long effet_sur_la_caisse()  const override;
       const char* type() const override;
       
    };
    class pret : public operation{
        public:
        pret(int membre_id, long montant, int taux, int echeance) : operation(membre_id,montant), m_echeance(echeance), m_taux(taux){}
        long effet_sur_la_caisse() const override ;
        long montant_du() const ;
        const char* type() const override ;     
         private:
       int m_echeance;
       int m_taux;
    };
    class penalite : public operation{
        public:
        penalite(int membre_id, long montant) : operation(membre_id, montant){}
        long effet_sur_la_caisse() const override;
        const char* type() const override;
    };