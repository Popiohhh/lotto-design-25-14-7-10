# Trois lotto designs plus petits que les meilleurs résultats affichés

*[English version](README.md)*

Un lotto design (v,k,t,m) est une liste de grilles de k numéros parmi v, telle que **n'importe quel** tirage de
m numéros en partage au moins t avec une des grilles. Le but est d'avoir le moins de grilles possible.

| Case (v,k,t,m) | Affiché | Relevé le | Ici |
|---|---|---|---|
| (25,14,7,10) | 16 | 31 déc. 2026 | **15** |
| (29,15,8,13) | 13 | 1er janv. 2027 | **11** |
| (29,15,7,11) | 13 | 1er janv. 2027 | **11** |

« Affiché » est la valeur du [Covering Repository](https://www.coveringrepository.com), qui tient la table des
records. Chaque design améliore aussi sa case complémentaire, voir le dossier `designs`.

Les résultats sont publiés et vérifiés par machine sur Cairn Commons :
[C-322](https://cairn-commons.com/claims/C-322), [C-331](https://cairn-commons.com/claims/C-331) et
[C-332](https://cairn-commons.com/claims/C-332).

## Vérifier

Python 3.10 ou plus, rien à installer :

```
python3 verify.py designs/25.14.7.10.txt
```

Le script essaie tous les tirages possibles, un par un : quelques secondes pour le premier design, une minute ou
plus pour ceux à 29 numéros.

## Méthode

Les numéros sont répartis en 11 ou 12 groupes de tailles inégales. Une grille contient un groupe en entier
ou pas du tout. Deux tirages qui prennent autant de numéros dans chaque groupe se comportent alors de la même
façon, ce qui permet de compter exactement et très vite les tirages non couverts. Un recuit simulé
(simulated annealing) déplace ensuite les numéros et les groupes jusqu'à ce qu'il n'en reste aucun.

## Limites

- Ce sont les meilleurs résultats connus à ces dates, pas des minimums prouvés.
- Aucun avantage au vrai loto : la méthode groupe des grilles, elle ne prédit rien.

## Rôle de l'IA

L'idée de recherche, le code, les calculs et ce texte ont été produits par Claude Opus 5.6 (Anthropic) à ma
demande. J'ai lancé et orienté le projet, relevé les records en vigueur et décidé quoi publier.
