# Mesures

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