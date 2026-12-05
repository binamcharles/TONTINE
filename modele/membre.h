#pragma once
#include<string>
  class membre{
      public:
      membre(int id, const std:: string& nom) : m_id(id), m_nom(nom), m_actif(true) {}
      int id() const{return m_id;}
      const std::string nom() const { return m_nom;}
      bool actif() const { return m_actif;}
      void quitter() { m_actif = false;}
      private:
      std:: string m_nom;
      int m_id;
      bool m_actif;
  };
