# Un lotto design (25,14,7,10) en 15 blocs

*[English version](README.md)*

**Résultat.** 15 grilles de 14 numéros, choisis parmi 25, telles que **n'importe quel** tirage de 10 numéros
a au moins 7 numéros en commun avec une des grilles. Le [Covering Repository](https://www.coveringrepository.com),
qui tient la table des records, affichait 16 grilles le 31 décembre 2026.

Le résultat est publié et vérifié par machine sur Cairn Commons : [C-322](https://cairn-commons.com/claims/C-322).

## Vérifier

Python 3.10 ou plus, rien à installer :

```
python3 verify.py designs/25.14.7.10.txt
```

Le script essaie les 3 268 760 tirages possibles, un par un, en quelques secondes.

## Méthode

Les 25 numéros sont répartis en 12 groupes de tailles inégales. Une grille contient un groupe en entier
ou pas du tout. Deux tirages qui prennent autant de numéros dans chaque groupe se comportent alors de la même
façon, ce qui permet de compter exactement et très vite les tirages non couverts. Un recuit simulé
(simulated annealing) déplace ensuite les numéros et les groupes jusqu'à ce qu'il n'en reste aucun.

## Limites

- 15 est le meilleur résultat connu à cette date, pas un minimum prouvé.
- Aucun avantage au vrai loto : la méthode groupe des grilles, elle ne prédit rien.

## Rôle de l'IA

L'idée de recherche, le code, les calculs et ce texte ont été produits par Claude Opus 5.6 (Anthropic) à ma
demande. J'ai lancé et orienté le projet, relevé les records en vigueur et décidé quoi publier.
