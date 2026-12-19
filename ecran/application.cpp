#include "application.h"
#include <cstdio>

using namespace nkentseu;

application::application() : mEtat(mTontine) {}

bool application::OnGuiInit() {
    return true;
}

void application::OnTick(float32 deltaTime) {
    double ms = deltaTime * 1000.0;
    mNbImages++;
    mSommeMs += ms;
    if (ms > mPireMs) mPireMs = ms;
    if (mNbImages == 600) {
        printf("Images : %d\n", mNbImages);
        printf("Temps d'image moyen : %.3f ms\n", mSommeMs / mNbImages);
        printf("Pire cas : %.3f ms\n", mPireMs);
    }
}

void application::dessiner_membres(nkgui::NkGuiDrawList &dl, float x, float &y, float h) {
    char ligne[128];
    for (int i = 0; i < mTontine.nb_membres(); i++) {
        const membre& m = mTontine.membre_a(i);
        snprintf(ligne, sizeof(ligne), "%s%d. %s %s",
                 m.id() == mEtat.membre_choisi ? "> " : "  ",
                 m.id(), m.nom().c_str(), m.actif() ? "" : "(parti)");
        Text(dl, FontBody(), x, y, ligne, mCouleurTexte);
        y += h * 1.3f;
    }
}

void application::dessiner_seance(nkgui::NkGuiDrawList &dl, float x, float &y, float h) {
    char ligne[128];
    snprintf(ligne, sizeof(ligne), "Seance %d", mTontine.numero_seance());
    Text(dl, FontBody(), x, y, ligne, mCouleurTexte);
    y += h * 1.3f;

    int id = mTontine.beneficiaire();
    if (id >= 0) {
        snprintf(ligne, sizeof(ligne), "Beneficiaire : %s", mTontine.membre_a(id).nom().c_str());
        Text(dl, FontBody(), x, y, ligne, mCouleurTexte);
        y += h * 1.3f;
    }

    for (int i = 0; i < mTontine.nb_operations(); i++) {
        const operation& op = mTontine.operation_a(i);
        snprintf(ligne, sizeof(ligne), "%s membre %d : %ld", op.nom(), op.membre_id(), op.montant());
        Text(dl, FontSmall(), x, y, ligne, mCouleurTexte);
        y += h * 1.1f;
    }
}

void application::dessiner_caisse(nkgui::NkGuiDrawList &dl, float x, float &y, float h) {
    char ligne[64];
    for (int i = 0; i < mEtat.nb_points(); i++) {
        snprintf(ligne, sizeof(ligne), "Point %d : %ld", i, mEtat.point(i));
        Text(dl, FontSmall(), x, y, ligne, mCouleurTexte);
        y += h * 1.1f;
    }
}

void application::OnDraw(nkgui::NkGuiDrawList &dl) {
    char ligne[128];
    float x = 20.f;
    float y = 20.f;
    float h = LineH(FontBody(), 20.f);

    snprintf(ligne, sizeof(ligne), "Caisse : %ld FCFA", mTontine.caisse());
    Text(dl, FontTitle(), x, y, ligne, mCouleurTexte);
    y += h * 2.5f;

    if (mEtat.courant() == onglet::membres) dessiner_membres(dl, x, y, h);
    if (mEtat.courant() == onglet::seance) dessiner_seance(dl, x, y, h);
    if (mEtat.courant() == onglet::caisse) dessiner_caisse(dl, x, y, h);

    Text(dl, FontSmall(), x, y, mEtat.message.c_str(), mCouleurTexte);
}