#pragma once
#include<string>
  class membre{
      public:
      membre(int id, const std:: string& nom);
      int id() const;
      const std::string& nom() const;
      bool actif() const;
      void quitter();
      private:
      std:: string m_nom;
      int m_id;
      bool m_actif;
  };