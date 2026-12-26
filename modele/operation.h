#pragma once
    class operation {
        private:
        int m_membre;
        long m_montant;
        int m_seance;
     public :
       operation(int membre_id, long montant, int seance =1) :   m_membre(membre_id), m_montant(montant), m_seance(seance) {}
       virtual ~operation(){}
       int membre_id() const;
       long montant() const ;
       int seance() const;
       virtual long effet_sur_la_caisse() const =0;
       virtual const char* type() const =0;

    };
    class cotisation : public operation{
        public :
        cotisation(int membre_id, long montant, int seance=1) : operation(membre_id,montant, seance){}
       long effet_sur_la_caisse()  const override;
       const char* type() const override;

    };
    class pret : public operation{
        public:
        pret(int membre_id, long montant, int taux, int echeance, int seance=1) : operation(membre_id,montant, seance), m_echeance(echeance), m_taux(taux){}
        long effet_sur_la_caisse() const override ;
        long montant_du() const ;
        int echeance() const;
        int taux() const;
        const char* type() const override ;     
         private:
       int m_echeance;
       int m_taux;
    };
    class penalite : public operation{
        public:
        penalite(int membre_id, long montant, int seance=1) : operation(membre_id, montant,seance){}
        long effet_sur_la_caisse() const override;
        const char* type() const override;
    };
    class remboursement: public operation{
     public:
     remboursement(int membre_id, long montant, int seance=1) : operation(membre_id, montant,seance){}
      long effet_sur_la_caisse() const override ;
      const char* type() const override ;
    };
    class distribution: public operation{
        public: 
        distribution(int membre_id, long montant, int seance=1): operation(membre_id, montant, seance){}
         long effet_sur_la_caisse() const override ;
          const char* type() const override;
        
    };