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
    const NkColor2D fond{8, 8, 12, 255};
    const NkColor2D blanc{247, 244, 255, 255};
    const NkColor2D noir{5, 5, 8, 255};
    const NkColor2D violetFonce{34, 10, 54, 255};
    const NkColor2D texteClair{245, 242, 255, 255};
    const NkColor2D texteGris{170, 158, 186, 255};
    const NkColor2D ligneViolette{54, 43, 66, 255};
    const NkColor2D violetElectrique{178, 38, 255, 255};
    const NkColor2D boutonInactif{42, 25, 56, 255};
    const NkColor2D texteBouton{207, 177, 226, 255};

    NkWindowConfig config;
    config.title = "CHARAU - Caisse";
    config.width = 960;
    config.height = 540;
    config.centered = true;
    config.resizable = false;
    config.bgColor = 0x08080CFF;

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

    nkentseu::renderer::NkFont police;

    if (cible.GetRenderer() == nullptr ||
        !police.LoadEmbedded(
            *cible.GetRenderer(),
            NkEmbeddedFontId::Inter))
    {
        return 1;
    }

    NkRenderer2D &dessin = cible.GetRenderer2D();
    NkEventSystem &evenements = NkEvents();

    bool continuer = true;

    
    evenements.AddEventCallback<NkWindowCloseEvent>(
        [&](NkWindowCloseEvent *)
        {
            continuer = false;
        }
    );

    while (continuer && fenetre.IsOpen())
    {
        evenements.PollEvents();

        if (dessin.Begin())
        {
            dessin.Clear(fond);

            
            Rectangle(dessin, 0, 0, 178, 540, noir);

            dessin.DrawFilledCircle(
                NkVec2f{32, 34},
                16,
                violetElectrique,
                24
            );

            Texte(dessin, police, "C", 27, 40, 18, noir);
            Texte(dessin, police, "CHARAU", 55, 39, 16, blanc);
            Texte(dessin, police, "GESTION DE GROUPE", 22, 69, 9, texteGris);
            Texte(dessin, police, "MENU PRINCIPAL", 22, 111, 10, texteGris);

            
            Rectangle(dessin, 12, 126, 154, 36, violetFonce);
            Rectangle(dessin, 22, 139, 9, 9, violetElectrique);
            Texte(dessin, police, "Caisse", 42, 148, 13, blanc);

            Texte(dessin, police, "Accueil", 42, 190, 13, texteGris);
            Texte(dessin, police, "Membres", 42, 229, 13, texteGris);
            Texte(dessin, police, "Prets", 42, 268, 13, texteGris);
            Texte(dessin, police, "Journal", 42, 307, 13, texteGris);
            Texte(dessin, police, "Cotisations", 42, 346, 13, texteGris);
            Texte(dessin, police, "Rapports", 42, 385, 13, texteGris);
            Texte(dessin, police, "Parametres", 42, 424, 13, texteGris);

            Ligne(dessin, 20, 479, 158, 479, violetFonce);
            Texte(dessin, police, "Espace tresorier", 22, 506, 11, texteGris);

            
            Texte(dessin, police, "Caisse", 202, 38, 25, texteClair);
            Texte(
                dessin,
                police,
                "Tableau de bord de CHARAU",
                202,
                61,
                11,
                texteGris
            );

            
            Rectangle(dessin, 198, 78, 228, 76, noir);
            Rectangle(dessin, 438, 78, 228, 76, noir);
            Rectangle(dessin, 678, 78, 258, 76, noir);

            Texte(dessin, police, "SOLDE EN CAISSE", 214, 100, 10, texteGris);
            Texte(dessin, police, "-- FCFA", 214, 130, 20, texteClair);

            Texte(dessin, police, "ENTREES", 454, 100, 10, texteGris);
            Texte(dessin, police, "-- FCFA", 454, 130, 20, texteClair);

            Texte(dessin, police, "PRETS EN COURS", 694, 100, 10, texteGris);
            Texte(dessin, police, "-- FCFA", 694, 130, 20, texteClair);

            
            Rectangle(dessin, 198, 170, 450, 270, noir);
            Texte(dessin, police, "Evolution de la caisse", 216, 197, 15, texteClair);
            Texte(
                dessin,
                police,
                "Les donnees apparaitront plus tard",
                216,
                217,
                10,
                texteGris
            );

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
                    ligneViolette
                );
            }

            Texte(
                dessin,
                police,
                "La courbe sera affichee quand les fonctions seront codees.",
                259,
                320,
                9,
                texteGris
            );

            
            Rectangle(dessin, 663, 170, 273, 270, noir);
            Texte(dessin, police, "Journal des operations", 680, 197, 14, texteClair);
            Ligne(dessin, 680, 218, 920, 218, ligneViolette);
            Texte(
                dessin,
                police,
                "Aucune operation affichee.",
                680,
                250,
                10,
                texteGris
            );

            
            Rectangle(dessin, 198, 454, 738, 64, noir);
            Texte(
                dessin,
                police,
                "Les fonctions de saisie sont en cours de creation.",
                216,
                490,
                11,
                texteGris
            );

            Rectangle(dessin, 755, 468, 163, 34, boutonInactif);
            Texte(
                dessin,
                police,
                "Nouveau versement",
                769,
                490,
                10,
                texteBouton
            );

            dessin.End();
            cible.Display();
        }

        NkClock::YieldThread();
    }

    fenetre.Close();
    return 0;
}
