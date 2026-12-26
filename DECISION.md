Journal des décisions techniques

Projet : AN1-16 — La tontine

Équipe : [Binam charles et Afana fouda]

Décision 1 : Organisation des classes

Choix : Séparer le projet en plusieurs classes : "tontine", "membre", "operation", "cotisation", "penalite" ,"pret", "requete" et "reglement".

Justification : Cette organisation permet de séparer les responsabilités et de rendre le programme plus facile à comprendre et à maintenir.

Conséquence : Chaque classe possède un rôle précis dans la gestion de la tontine.

Décision 2 : Gestion des opérations

Choix : Utiliser une classe mère abstraite "operation" et des classes dérivées pour les différents types d'opérations.

Justification : Les cotisations, les pénalités, les prêts et les remboursements ont des comportements différents, mais partagent des informations communes.

Conséquence : Le polymorphisme permet de gérer les opérations de manière uniforme sans ambiguite.

Décision 3 : Gestion des membres

Choix : Lorsqu'un membre quitte la tontine, il n'est pas supprimé physiquement. Son état passe à inactif tous simplement.

Justification : Cela permet de conserver son historique de cotisations, de prêts et de remboursements.

Conséquence : Les membres inactifs ne doivent plus participer aux nouvelles cotisations ou distributions, mais leur historique reste consultable.

Décision 4 : Gestion des règles de la tontine

Choix : Regrouper les règles financières dans une classe "reglement".

Justification : Les montants des cotisations, les pénalités et les taux d'intérêt doivent pouvoir être modifiés sans changer toute la logique de la tontine.

Conséquence : La classe "tontine" utilise les paramètres définis dans "reglement".

Décision 5 : Gestion de l'historique

Choix : Conserver les remboursements comme des opérations enregistrées dans l'historique.

Justification : Supprimer un prêt remboursé sans enregistrer son remboursement ferait perdre une partie de l'historique financier.

Conséquence : La caisse et le bilan des membres peuvent être recalculés à partir des opérations enregistrées.

Décision 6 : Tests

Choix : Vérifier les fonctionnalités avec des tests exécutés dans la console.

Justification : Les tests permettent de détecter les erreurs avant de connecter l'interface graphique.

Conséquence : Les calculs de cotisation, de pénalité, de prêt et de remboursement doivent être vérifiés avec des résultats attendus.

---

Décisions à confirmer avec l'équipe

- Les règles exactes de remboursement lorsqu'un membre quitte la tontine.
- L'ordre de passage des bénéficiaires après le départ d'un membre.
- Les conditions et délais de remboursement des prêts.
- Les pénalités applicables en cas de retard ou d'absence.