#pragma once
#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "../modele/tontine.h"
#include "etat_de_ecran.h"

class application : public nkentseu::renderer::NkCanvasGuiApp {
public:
    application();
protected:
    bool OnGuiInit() override;
    void OnTick(nkentseu::float32 deltaTime) override;
    void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
private:
    void dessiner_membres(nkentseu::nkgui::NkGuiDrawList &dl, float x, float &y, float h);
    void dessiner_seance(nkentseu::nkgui::NkGuiDrawList &dl, float x, float &y, float h);
    void dessiner_caisse(nkentseu::nkgui::NkGuiDrawList &dl, float x, float &y, float h);

    tontine mTontine;
    etat_ecran mEtat;
    nkentseu::nkgui::NkColor mCouleurTexte;
    int mNbImages = 0;
    double mSommeMs = 0.0;
    double mPireMs = 0.0;
};