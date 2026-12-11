#pragma once
#include<string>
  class membre{
      public:
<<<<<<< HEAD
      membre(int id, const std:: string& nom);
      int id() const;
      const std::string& nom() const;
      bool actif() const;
      void quitter();
=======
      membre(int id, const std:: string& nom) : m_id(id), m_nom(nom), m_actif(true) {}
      int id() const{return m_id;}
      const std::string nom() const { return m_nom;}
      bool actif() const { return m_actif;}
      void quitter() { m_actif = false;}
>>>>>>> 7d3bfae18724eabaf8bb43e0b9ccbbff49bb3d69
      private:
      std:: string m_nom;
      int m_id;
      bool m_actif;
<<<<<<< HEAD
  };
=======
  };
>>>>>>> 7d3bfae18724eabaf8bb43e0b9ccbbff49bb3d69
