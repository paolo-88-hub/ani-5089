# C2 – Exercice 10 : les trois espaces dessinés

## Coupe de la pièce vue de côté

Schéma numérique à recopier sur une même feuille. Il s’agit d’un schéma explicatif, pas d’une photo d’un dessin fait à la main. L’utilisateur est debout ; pour rendre le dessin calculable, je suppose que le milieu de ses yeux est à **1,70 m** du plancher. L’axe **Y** est vertical et positif vers le haut.

```text
 hauteur Y
 2,70 m  ┌──────────────────────────────────────────────── plafond
         │
 1,70 m  │                    ● O_LOCAL (pose de départ)
         │                    ● O_VIEW  (yeux, suit la tête)
         │                    ○ yeux de l’utilisateur debout
         │                    │
         │                    │ utilisateur
         │                    │
 0,90 m  │       ┌────────────┴────┐
         │       │ TABLE LOCAL /   │  0,80 m sous l’origine tête
         │       │ VIEW au départ  │
 0,80 m  │ ┌─────┴──────┐          │
         │ │ TABLE     │          │  plateau STAGE à 0,80 m du sol
         │ │ STAGE     │          │
 0,00 m  └─●──────────────────────┴──────────────────────── plancher
           O_STAGE (origine au sol, centre de la zone)

            ←────────────────  salle ────────────────→
```

Les hauteurs des plateaux et des origines sont indiquées à gauche. Le dessin n’est pas à l’échelle. Au repos, O_VIEW et O_LOCAL se trouvent au même endroit ; leurs contrats diffèrent : O_VIEW suit les yeux, tandis qu’O_LOCAL reste à la pose de départ.

## Position de la table dans chaque espace

Je place le plateau à **0,80 m** de l’origine correspondante, vers le bas pour les deux origines situées à la tête et vers le haut depuis l’origine au sol. Avec les yeux à 1,70 m :

| Espace | Origine | Position donnée au plateau | Position dans la pièce |
|---|---|---|---|
| **STAGE** | Plancher, au centre de la zone | `Y = +0,80 m` | Plateau à **0,80 m du sol**. C’est la hauteur physique voulue pour la table. |
| **LOCAL** | Pose de la tête au démarrage, alignée sur la gravité | `Y = −0,80 m` | Plateau à **1,70 − 0,80 = 0,90 m du sol**. Il reste lié au repère de départ même si la tête bouge ensuite. |
| **VIEW** | Entre les yeux, dans la pose actuelle | `Y = −0,80 m` | Au départ, plateau à **0,90 m du sol** ; ensuite il suit la tête et se déplace avec le regard. |

Les deux plateaux placés dans LOCAL et VIEW se retrouvent donc 10 cm plus haut que celui placé dans STAGE dans cet exemple. Après un mouvement de tête, celui de VIEW bouge avec les yeux ; celui de LOCAL reste à sa place de départ. Pour poser un décor ou une table à une hauteur physique fixe, je choisis **STAGE**, dont l’origine est au plancher.
