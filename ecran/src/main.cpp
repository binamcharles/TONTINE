#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKTime/NkClock.h"

#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include "NKCanvas/Renderer/Resources/NkFont.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "NKFont/Embedded/NkFontEmbedded.h"

using namespace nkentseu;

using nkentseu::renderer::NkColor2D;
using nkentseu::renderer::NkRect2f;
using nkentseu::renderer::NkRenderer2D;
using nkentseu::renderer::NkText;
using nkentseu::renderer::NkVec2f;

static void Rectangle(
    NkRenderer2D &dessin,
    float x,
    float y,
    float largeur,
    float hauteur,
    const NkColor2D &couleur)
{
    dessin.DrawFilledRect(
        NkRect2f{x, y, largeur, hauteur},
        couleur
    );
}

static void Ligne(
    NkRenderer2D &dessin,
    float x1,
    float y1,
    float x2,
    float y2,
    const NkColor2D &couleur,
    float epaisseur = 1.0f)
{
    dessin.DrawLine(
        NkVec2f{x1, y1},
        NkVec2f{x2, y2},
        couleur,
        epaisseur
    );
}

static void Texte(
    NkRenderer2D &dessin,
    const nkentseu::renderer::NkFont &police,
    const char *contenu,
    float x,
    float y,
    uint32 taille,
    const NkColor2D &couleur)
{
    NkText texte(police, contenu, taille);
    texte.SetFillColor(couleur);
    texte.SetPosition(NkVec2f{x, y});
    dessin.Draw(texte);
}

int nkmain(const NkEntryState &etat)
{
    const NkColor2D fond{244, 247, 251, 255};
    const NkColor2D blanc{255, 255, 255, 255};
    const NkColor2D marine{24, 39, 64, 255};
    const NkColor2D marineClair{39, 59, 91, 255};
    const NkColor2D texteFonce{38, 51, 72, 255};
    const NkColor2D texteGris{125, 139, 158, 255};
    const NkColor2D ligneGrise{228, 234, 242, 255};
    const NkColor2D vert{35, 155, 105, 255};
    const NkColor2D orange{242, 169, 59, 255};
    const NkColor2D bleu{72, 131, 220, 255};

    NkWindowConfig config;
    config.title = "TONTINE PRO - Caisse";
    config.width = 960;
    config.height = 540;
    config.centered = true;
    config.resizable = true;
    config.bgColor = 0xF4F7FBFF;

    NkWindow fenetre(config);

    if (!fenetre.IsValid())
    {
        return 1;
    }

    NkContextDesc description;

#if defined(NKENTSEU_PLATFORM_WINDOWS)
    description.api = NkGraphicsApi::NK_GFX_API_DX11;
#else
    description.api = NkGraphicsApi::NK_GFX_API_OPENGLES;
#endif

    nkentseu::renderer::NkRenderWindow cible(fenetre, description);

    if (!cible.IsValid())
    {
        return 1;
    }

    // Police de rendu NKCanvas, distincte de nkentseu::NkFont.
    nkentseu::renderer::NkFont police;

    if (cible.GetRenderer() == nullptr ||
        !police.LoadEmbedded(
            *cible.GetRenderer(),
            NkEmbeddedFontId::Inter))
    {
        return 1;
    }

    NkRenderer2D &dessin = cible.GetRenderer2D();

    bool continuer = true;
    NkEventSystem &evenements = NkEvents();

    evenements.AddEventCallback<NkWindowCloseEvent>(
        [&](NkWindowCloseEvent *)
        {
            continuer = false;
        }
    );

    evenements.AddEventCallback<NkWindowResizeEvent>(
        [&](NkWindowResizeEvent *e)
        {
            if (e->GetWidth() > 0 && e->GetHeight() > 0)
            {
                cible.OnResize(e->GetWidth(), e->GetHeight());
            }
        }
    );

    while (continuer && fenetre.IsOpen())
    {
        evenements.PollEvents();

        if (dessin.Begin())
        {
            dessin.Clear(fond);

            // Menu latéral
            Rectangle(dessin, 0, 0, 178, 540, marine);
            dessin.DrawFilledCircle(NkVec2f{32, 34}, 16, orange, 24);

            Texte(dessin, police, "T", 27, 40, 18, marine);
            Texte(dessin, police, "TONTINE PRO", 55, 39, 16, blanc);
            Texte(dessin, police, "GESTION DE GROUPE", 22, 69, 9, texteGris);

            Texte(dessin, police, "MENU PRINCIPAL", 22, 111, 10, texteGris);

            Rectangle(dessin, 12, 126, 154, 36, marineClair);
            Rectangle(dessin, 22, 139, 9, 9, orange);
            Texte(dessin, police, "Caisse", 42, 148, 13, blanc);

            Texte(dessin, police, "Accueil", 42, 194, 13, texteGris);
            Texte(dessin, police, "Membres", 42, 236, 13, texteGris);
            Texte(dessin, police, "Cotisations", 42, 278, 13, texteGris);
            Texte(dessin, police, "Rapports", 42, 320, 13, texteGris);
            Texte(dessin, police, "Parametres", 42, 362, 13, texteGris);

            Ligne(dessin, 20, 479, 158, 479, marineClair);
            Texte(dessin, police, "Espace tresorier", 22, 506, 11, texteGris);
            Texte(dessin, police, "Tontine principale", 22, 524, 10, blanc);

            // En-tête
            Texte(dessin, police, "Caisse", 202, 38, 25, texteFonce);
            Texte(
                dessin,
                police,
                "Suivi des entrees, des sorties et du solde",
                202,
                61,
                11,
                texteGris
            );

            Rectangle(dessin, 797, 19, 139, 34, blanc);
            Texte(dessin, police, "DECEMBRE 2026", 813, 41, 11, texteFonce);

            // Résumé de la caisse
            Rectangle(dessin, 198, 78, 228, 76, blanc);
            Rectangle(dessin, 438, 78, 228, 76, blanc);
            Rectangle(dessin, 678, 78, 258, 76, blanc);

            Texte(dessin, police, "SOLDE EN CAISSE", 214, 100, 10, texteGris);
            Texte(dessin, police, "1 240 000 FCFA", 214, 130, 20, texteFonce);

            Texte(dessin, police, "ENTREES DU MOIS", 454, 100, 10, texteGris);
            Texte(dessin, police, "420 000 FCFA", 454, 130, 20, vert);

            Texte(dessin, police, "SORTIES DU MOIS", 694, 100, 10, texteGris);
            Texte(dessin, police, "180 000 FCFA", 694, 130, 20, orange);

            // Courbe des entrées
            Rectangle(dessin, 198, 170, 450, 270, blanc);
            Texte(dessin, police, "Evolution de la caisse", 216, 197, 15, texteFonce);
            Texte(dessin, police, "Entrees - decembre", 216, 217, 10, texteGris);

            const float graphiqueX = 250.0f;
            const float graphiqueY = 242.0f;
            const float graphiqueW = 368.0f;
            const float graphiqueH = 145.0f;

            for (int i = 0; i < 4; ++i)
            {
                const float y = graphiqueY + i * (graphiqueH / 3.0f);
                Ligne(
                    dessin,
                    graphiqueX,
                    y,
                    graphiqueX + graphiqueW,
                    y,
                    ligneGrise
                );
            }

            Texte(dessin, police, "400k", 211, 247, 9, texteGris);
            Texte(dessin, police, "200k", 211, 319, 9, texteGris);
            Texte(dessin, police, "0", 228, 391, 9, texteGris);

            const float valeurs[] = {72, 118, 96, 168, 145, 218, 205, 286, 330};
            const int nombreValeurs = 9;

            float ancienX = 0.0f;
            float ancienY = 0.0f;

            for (int i = 0; i < nombreValeurs; ++i)
            {
                const float x =
                    graphiqueX + i * (graphiqueW / (nombreValeurs - 1));

                const float y =
                    graphiqueY + graphiqueH -
                    (valeurs[i] / 400.0f) * graphiqueH;

                if (i > 0)
                {
                    Ligne(dessin, ancienX, ancienY, x, y, vert, 3.0f);
                }

                dessin.DrawFilledCircle(NkVec2f{x, y}, 4.0f, vert, 20);
                ancienX = x;
                ancienY = y;
            }

            Texte(dessin, police, "01", graphiqueX - 3, 410, 9, texteGris);
            Texte(dessin, police, "05", graphiqueX + 88, 410, 9, texteGris);
            Texte(dessin, police, "09", graphiqueX + 180, 410, 9, texteGris);
            Texte(dessin, police, "13", graphiqueX + 272, 410, 9, texteGris);
            Texte(dessin, police, "17", graphiqueX + 350, 410, 9, texteGris);

            // Derniers versements
            Rectangle(dessin, 663, 170, 273, 270, blanc);
            Texte(dessin, police, "Dernieres entrees", 680, 197, 15, texteFonce);
            Texte(dessin, police, "VERSEMENTS RECENTS", 680, 217, 9, texteGris);
            Ligne(dessin, 680, 231, 920, 231, ligneGrise);

            dessin.DrawFilledCircle(NkVec2f{690, 252}, 5, vert, 16);
            Texte(dessin, police, "Amina N.", 704, 250, 11, texteFonce);
            Texte(dessin, police, "13 dec.", 704, 267, 9, texteGris);
            Texte(dessin, police, "+35 000", 852, 258, 11, vert);
            Ligne(dessin, 680, 278, 920, 278, ligneGrise);

            dessin.DrawFilledCircle(NkVec2f{690, 299}, 5, vert, 16);
            Texte(dessin, police, "Joseph M.", 704, 297, 11, texteFonce);
            Texte(dessin, police, "12 dec.", 704, 314, 9, texteGris);
            Texte(dessin, police, "+25 000", 852, 305, 11, vert);
            Ligne(dessin, 680, 325, 920, 325, ligneGrise);

            dessin.DrawFilledCircle(NkVec2f{690, 346}, 5, vert, 16);
            Texte(dessin, police, "Marie T.", 704, 344, 11, texteFonce);
            Texte(dessin, police, "11 dec.", 704, 361, 9, texteGris);
            Texte(dessin, police, "+40 000", 852, 352, 11, vert);
            Ligne(dessin, 680, 372, 920, 372, ligneGrise);

            dessin.DrawFilledCircle(NkVec2f{690, 393}, 5, vert, 16);
            Texte(dessin, police, "Ali K.", 704, 391, 11, texteFonce);
            Texte(dessin, police, "10 dec.", 704, 408, 9, texteGris);
            Texte(dessin, police, "+20 000", 852, 399, 11, vert);

            // Barre d'action
            Rectangle(dessin, 198, 454, 738, 64, blanc);
            Texte(
                dessin,
                police,
                "Enregistrer un nouveau versement",
                216,
                482,
                13,
                texteFonce
            );
            Texte(
                dessin,
                police,
                "Les montants affiches sont des donnees de demonstration.",
                216,
                501,
                10,
                texteGris
            );

            Rectangle(dessin, 755, 468, 163, 34, bleu);
            Texte(dessin, police, "+ Nouveau versement", 771, 490, 11, blanc);

            dessin.End();
            cible.Display();
        }

        NkClock::YieldThread();
    }

    fenetre.Close();
    return 0;
}