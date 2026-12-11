#include"membre.h"
    membre::membre(int id, const std:: string& nom) : m_id(id), m_nom(nom), m_actif(true) {}
    int membre:: id() const { return m_id;}
    const std:: string& membre:: nom() const {return m_nom;}
    bool membre:: actif() const{ return m_actif;}
    void membre:: quitter() { m_actif = false;}
    
    
    
    
    
    