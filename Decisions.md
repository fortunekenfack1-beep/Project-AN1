# DECISIONS — S4
Projet : Application de gestion du conseil de classe
Classe : AN1
Date : 27 décembre 2026
Décision 1 : Séparer les tests de sauvegarde et de lecture
Il a été décidé d'utiliser deux programmes de test indépendants :
    • test_persistant.cpp : création et sauvegarde des données.
    • test_lecture_persistante.cpp : lecture et vérification des données sauvegardées.
Justification :
Cette séparation permet de vérifier que les données sont réellement conservées sur le disque et qu'elles ne dépendent pas uniquement des objets encore présents en mémoire.
Décision 2 : Utiliser un fichier texte pour la persistance
Le stockage des données de test est effectué dans le fichier :
donnees/classe_test.txt
Justification :
Ce mécanisme permet de conserver les informations entre plusieurs exécutions du programme, sans devoir recréer les objets à chaque lancement.
Décision 3 : Distinguer les absences des notes numériques
Une absence est représentée par std::nullopt, tandis qu'une note normale est stockée en centièmes.
La valeur -1 est utilisée dans le fichier pour représenter une absence.
Justification :
Cette représentation permet de distinguer clairement une absence d'une note égale à zéro et d'une évaluation qui n'a pas encore été renseignée.
Décision 4 : Conserver la gestion dynamique de la mémoire
Les objets dont la propriété est transférée continuent d'être gérés avec std::unique_ptr.
Justification :
Cette approche assure une gestion automatique de la durée de vie des objets et limite les risques de fuites mémoire.
Décision 5 : Prévoir l'intégration de la persistance dans l'application principale
Après validation des tests indépendants, la prochaine évolution consistera à intégrer la sauvegarde et le chargement dans le fonctionnement normal de l'application.
Objectif :
Permettre à un utilisateur de retrouver les informations de ses classes après avoir fermé puis relancé l'application.
Conclusion
Les décisions prises pendant la S4 visent à rendre la conservation des données fiable, vérifiable et indépendante de la durée d'exécution du programme.



