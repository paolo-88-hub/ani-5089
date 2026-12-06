# C2 – Exercice 6 : le bras en poses

## Modèle

Je prends l’épaule comme origine du monde et le bras dirigé au départ vers **+X**. Les longueurs ne sont pas imposées par l’énoncé ; pour cet exemple, le bras mesure **0,30 m** et l’avant-bras **0,25 m**. Toutes les positions sont en mètres.

Chaque pose enfant est exprimée dans le repère de son parent :

| Élément | Pose dans le repère parent |
|---|---|
| Épaule | position `x = 0,00 ; y = 0,00 ; z = 0,00 m`, rotation autour de Y |
| Coude | position locale `x = 0,30 ; y = 0,00 ; z = 0,00 m`, rotation identité |
| Main | position locale `x = 0,25 ; y = 0,00 ; z = 0,00 m` depuis le coude, rotation identité |

Pour composer une pose parent `(p, q)` avec une pose locale `(t, r)`, je calcule la position monde `p + R(q)t` et la rotation monde `q × r`. Ainsi :

- `coude_monde = épaule_monde ∘ coude_local` ;
- `main_monde = coude_monde ∘ main_locale`.

La rotation de l’épaule s’applique donc aussi aux translations locales du coude et de la main. C’est ce qui fait suivre la main lorsque l’épaule tourne.

## Positions obtenues

Avec l’épaule à **0°**, le bras reste sur l’axe +X :

| Point | Position monde (m) |
|---|---|
| Coude | `x = 0,30 ; y = 0,00 ; z = 0,00 m` |
| Main | `x = 0,55 ; y = 0,00 ; z = 0,00 m` |

Je tourne ensuite l’épaule de **+90° autour de Y**. Avec la convention main droite, +X tourne vers −Z. En ordre `(w, x, y, z)`, le quaternion de cette rotation est `(cos 45°, 0, sin 45°, 0)` :

| Point | Position monde (m) |
|---|---|
| Coude | `x = 0,00 ; y = 0,00 ; z = −0,30 m` |
| Main | `x = 0,00 ; y = 0,00 ; z = −0,55 m` |

Le coude reste à une distance de **0,30 m** de l’épaule, et la main à **0,25 m** du coude. La main a changé de position monde avec la rotation de l’épaule : la composition parent-enfant fonctionne.
