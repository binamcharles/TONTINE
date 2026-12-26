#include <iostream>
#include <vector>

#include "../modele/tontine.h"
#include "../modele/operation.h"
#include "../modele/membre.h"
#include "../modele/requetes.h"
#include "../modele/reglement.h"

using namespace std;

int total = 0;
int reussis = 0;

void tester(const string& nom, bool resultat) {
    total++;

    if (resultat) {
        reussis++;
        cout << "[REUSSI] " << nom << endl;
    } else {
        cout << "[ECHEC] " << nom << endl;
    }
}

int main() {

    cout << "\n================================\n";
    cout << "       TEST DU PROJET TONTINE\n";
    cout << "================================\n";

    cout << "\n--- CLASSE MEMBRE ---\n";

    membre m(1, "Paul");

    tester("Identifiant du membre", m.id() == 1);
    tester("Nom du membre", m.nom() == "Paul");
    tester("Membre actif", m.actif());

    m.quitter();

    tester("Depart du membre", !m.actif());


    cout << "\n--- CLASSE OPERATION ---\n";

    cotisation c(1, 5000);
    penalite pen(1, 500);
    pret p(1, 10000, 10, 4);
    remboursement r(1, 11000);
    distribution d(1, 2000);

    tester("Cotisation ajoutee a la caisse",
           c.effet_sur_la_caisse() == 5000);

    tester("Penalite ajoutee a la caisse",
           pen.effet_sur_la_caisse() == 500);

    tester("Pret retire de la caisse",
           p.effet_sur_la_caisse() == -10000);

    tester("Remboursement ajoute a la caisse",
           r.effet_sur_la_caisse() == 11000);

    tester("Distribution retiree de la caisse",
           d.effet_sur_la_caisse() == -2000);

    tester("Calcul des interets du pret",
           p.montant_du() == 11000);

    tester("Echeance du pret",
           p.echeance() == 4);

 
    cout << "\n--- CLASSE REGLEMENT ---\n";

    reglement reg;

    tester("Cotisation par defaut",
           reg.montant_cotisation() == 5000);

    tester("Penalite de retard",
           reg.penalite_retard() == 500);

    tester("Penalite d'absence",
           reg.penalite_absence() == 1000);

    tester("Taux d'interet",
           reg.taux_interet() == 10);

    tester("Delai de remboursement",
           reg.delai_remboursement() == 3);

    tester("Modification de cotisation",
           reg.definir_cotisation(10000));

    tester("Nouvelle cotisation",
           reg.montant_cotisation() == 10000);

    tester("Refus d'une cotisation negative",
           !reg.definir_cotisation(-100));

    tester("Calcul du montant a rembourser",
           reg.montant_a_rembourser(10000) == 11000);

  
    cout << "\n--- CLASSE TONTINE ---\n";

    tontine t;

    int id1 = t.ajouter_membre("Paul");
    int id2 = t.ajouter_membre("Marie");
    int id3 = t.ajouter_membre("Jean");

    tester("Ajout de trois membres",
           t.nb_membres() == 3);

    tester("Trois membres actifs",
           t.nb_membres_actifs() == 3);

    tester("Premiere cotisation",
           t.cotiser(id1, 5000));

    tester("Deuxieme cotisation",
           t.cotiser(id2, 5000));

    tester("Caisse egale a 10000",
           t.caisse() == 10000);

    tester("Ajout d'une penalite",
           t.penaliser(id1, 500));

    tester("Caisse egale a 10500",
           t.caisse() == 10500);

    tester("Refus d'un montant negatif",
           !t.cotiser(id1, -500));

    tester("Refus d'un membre inexistant",
           !t.cotiser(999, 5000));

 
    cout << "\n--- TEST DES PRETS ---\n";

    tester("Refus d'un pret superieur a la caisse",
           !t.preter(id1, 20000, 10, 4));

    tester("Accord d'un pret de 10000",
           t.preter(id1, 10000, 10, 4));

    tester("Caisse apres le pret",
           t.caisse() == 500);

    tester("Pret en retard a la seance 5",
           estPretEnRetard(t, id1, 5));


    cout << "\n--- TEST DES REQUETES ---\n";

    vector<membre> nonCotisants =
        quiNaPasCotise(t, t.numero_seance());

    tester("Recherche des membres non cotisants",
           nonCotisants.size() == 1);

    tester("Jean n'a pas cotise",
           nonCotisants.size() == 1 &&
           nonCotisants[0].id() == id3);

    tester("Calcul du reste en caisse",
           resteEnCaisseApresPaiement(t, 200) == 300);

    tester("Calcul de la caisse a la seance 1",
           caisseALaSeance(t, 1) == 500);

    BilanMembre bilan = bilanSiMembrePart(t, id1);

    tester("Bilan des versements de Paul",
           bilan.verse == 5500);

 
    cout << "\n--- TEST DU BENEFICIAIRE ---\n";

    tester("Paul est le premier beneficiaire",
           t.beneficiaire() == id1);

    t.seance_suivante();

    tester("Passage a la seance 2",
           t.numero_seance() == 2);

    tester("Marie est la deuxieme beneficiaire",
           t.beneficiaire() == id2);

    
    cout << "\n--- TEST DU DEPART ---\n";

    tester("Retrait de Jean",
           t.retirer_membre(id3));

    tester("Deux membres actifs restants",
           t.nb_membres_actifs() == 2);

    tester("Jean est devenu inactif",
           !t.membre_a(2).actif());

    tester("Impossible de retirer Jean deux fois",
           !t.retirer_membre(id3));

    cout << "\n--- TEST DU REMBOURSEMENT ---\n";

    tester("Remboursement du pret de Paul",
           t.rembourser_pret(id1));

    tester("Caisse apres remboursement",
           t.caisse() == 11500);

    tester("Le pret rembourse n'est plus en retard",
           !estPretEnRetard(t, id1, 5));

    tester("Refus d'un second remboursement",
           !t.rembourser_pret(id1));

    cout << "\n================================\n";
    cout << "          BILAN DES TESTS\n";
    cout << "================================\n";

    cout << "Tests reussis : " << reussis
         << "/" << total << endl;

    cout << "Tests echoues : " << total - reussis
         << "/" << total << endl;

    if (reussis == total) {
        cout << "\nTOUS LES TESTS SONT REUSSIS !\n";
    } else {
        cout << "\nCERTAINS TESTS ONT ECHOUE.\n";
    }

    return 0;
}