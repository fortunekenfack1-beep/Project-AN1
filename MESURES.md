# Mesures
#mesure S3
Chaque chiffre avec sa machine, sa méthode et sa date.

## Machine de Doriane
- Ordinateur :  < Dell Latitude7280 >
- Processeur : < Intel(R) Core(TM) i5-7200U CPU @ 2.50GHz (2.70 GHz) >
- Mémoire : < 8,00 Go (7,86 Go utilisable) >
- Système :  < Windows 11 Professionnel >

## Temps de construction du dessin (ecran, onglet Conseil)

| Mesure | Valeur | Méthode | Date |
|---|---|---|---|
| Moyenne | 0,0916 ms | Release, 1000 images après 60 ignorées, std::chrono::steady_clock, cadence non plafonnée (imagesParSeconde = 0) | 20/12/2026 |
| Pire cas | 2,4075 ms | Release | 20/12/2026 |

Ce que cette mesure couvre : la durée de OnDraw (préparation du dessin par le programme). Elle ne couvre pas l'envoi à la carte graphique ni l'affichage.
Données : 3 élèves d'exemple, 2 matières.
Non mesuré : le temps d'ouverture d'un fichier de 1000 enregistrements .

mesures S4 
MESURES — S4
Projet : Application de gestion du conseil de classe
Classe : AN1
Période : S4
Date : 27 décembre 2026
1. Objectif
L'objectif de cette séance est de vérifier la persistance des données de l'application. Le programme doit pouvoir enregistrer les informations d'une classe, fermer son exécution, puis récupérer ces informations lors d'un nouveau lancement.
Les vérifications portent sur la sauvegarde des matières, des élèves, des notes et des absences.
2. Tests réalisés
Test 1 : Sauvegarde des données
Fichier : tests/test_persistant.cpp
Une classe de test nommée « Terminale C » a été créée avec les données suivantes :
    • Matière : Physique.
    • Coefficient : 4.
    • Élève 1 : KENFACK FORTUNE, numéro 10.
    • Note de l'élève 1 : 15/20.
    • Élève 2 : TSAMA DORIANE, numéro 11.
    • Statut de l'élève 2 : ABSENT.
Les données ont été enregistrées dans le fichier :
donnees/classe_test.txt
Résultat : RÉUSSI
Le programme a confirmé la sauvegarde de la classe.
Test 2 : Lecture des données sauvegardées
Fichier : tests/test_lecture_persistante.cpp
Le programme de sauvegarde a été exécuté séparément du programme de lecture. Après la sauvegarde, le premier programme a été fermé avant de lancer le second.
Les vérifications ont porté sur :
    • La récupération de la classe.
    • La récupération de la matière Physique.
    • La récupération des deux élèves.
    • La conservation de la note de 15/20.
    • La conservation du statut ABSENT.
Résultat : RÉUSSI
Les données enregistrées ont été récupérées correctement.
3. Vérification de la persistance
Le test de lecture indépendante confirme que les informations sont conservées dans le fichier après la fermeture du programme.
La distinction entre une note normale et une absence est également conservée :
    • Une note de 15/20 est représentée par 1500 centièmes.
    • Une absence est représentée par std::nullopt en mémoire et par -1 dans le fichier.
4. Bilan de la S4
Les tests de sauvegarde et de recharge ont été exécutés avec succès sur le scénario prévu.
La persistance des données testées est donc validée. L'intégration complète de ce mécanisme dans l'application principale reste une étape à réaliser.
5. Conclusion
Cette séance a permis de vérifier qu'une classe, ses élèves, ses matières et les informations relatives aux notes peuvent être enregistrés puis récupérés lors d'une nouvelle exécution.
Statut : Tests de persistance validés.
6. Sortie obtenu
7. ```
=== TEST DE LECTURE PERSISTANTE ===
SUCCES : classe rechargee.

Nombre de matieres : 1
Nombre d'eleves : 2

Numero : 10
Nom : KENFACK
Prenom : FORTUNE
Nom : KENFACK
Prenom : FORTUNE
Matiere : Physique
Note : 15/20

Numero : 11
Nom : TSAMA
Prenom : DORIANE
Matiere : Physique
Statut : ABSENT

FIN DU TEST DE LECTURE.
```

