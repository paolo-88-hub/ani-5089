# C1 – Exercice 2 : le tableau des budgets

## Méthode et limite du document fourni

Le résumé du cours transmis rappelle le budget mouvement-vers-photon (environ 20 ms, dont une dizaine pour le code), mais il ne reproduit pas le tableau détaillé des cinq étapes ni leurs libellés. Pour éviter de leur attribuer de faux chiffres, le tableau ci-dessous suit les étapes mesurables de la chaîne d’un casque et indique quand une source ne sépare pas les coûts. Les chiffres de l’étude concernent un Oculus Rift DK2 et son système expérimental de 2016 ; ils ne constituent pas une mesure universelle des casques actuels.

| Étape de la chaîne | Valeur mesurée trouvée | Source et interprétation |
|---|---:|---|
| Échantillonnage du suivi de tête | Intervalle moyen entre échantillons : **1,5 ms** ; le capteur était configuré à **1 kHz**. | Friston et al., *Construction and Evaluation of an Ultra Low Latency Frameless Renderer for VR*, section 3.3. Les 1,5 ms sont l’intervalle moyen entre échantillons reçus dans leur expérience, pas une mesure du temps de calcul du capteur. [Article, p. 4](https://pure.rug.nl/ws/portalfiles/portal/94413264/07383313.pdf#page=5). |
| Traitement de la pose et travail CPU | **Pas de valeur isolée trouvée.** | L’étude n’isole pas le temps CPU. Son relevé commence lors du changement d’orientation commandé par l’application et regroupe plusieurs opérations dans la mesure suivante. [Protocole, p. 5](https://pure.rug.nl/ws/portalfiles/portal/94413264/07383313.pdf#page=6). |
| Rendu, attente de synchronisation et arrivée au premier pixel modifié | **25,7 ± 0,4 ms** pour le système GPU testé. | C’est une mesure « tracker-to-beam » : du changement d’orientation à la première modification visible, sans le balayage complet de l’écran. Le résultat ne donne pas séparément le temps GPU, l’envoi des commandes et l’attente de VSync. [Résultats, p. 5](https://pure.rug.nl/ws/portalfiles/portal/94413264/07383313.pdf#page=6). |
| Balayage de l’écran (scan-out) | **13,2 ms** pour un balayage à 75 Hz ; jusqu’à environ **11 ms** supplémentaires entre le début du balayage et la zone étudiée dans leur exemple. | La période de 13,2 ms correspond à la cadence de 75 Hz. Les auteurs expliquent que le balayage ajoute ce délai selon la position verticale du pixel ; ce n’est donc pas un coût identique pour tous les pixels. [Analyse des résultats, p. 5–6](https://pure.rug.nl/ws/portalfiles/portal/94413264/07383313.pdf#page=6). |
| Transition du pixel et émission de lumière | **Pas de durée mesurée séparément pour le DK2.** | Le DK2 de l’étude utilise un écran OLED ; les auteurs décrivent ses transitions comme très rapides, sans leur attribuer une durée chiffrée. Une valeur LCD ne serait pas transposable à cet écran. [Description du DK2, p. 6](https://pure.rug.nl/ws/portalfiles/portal/94413264/07383313.pdf#page=7). |

## Ce que les chiffres permettent de conclure

Ces mesures ne forment pas cinq durées indépendantes qu’on pourrait additionner. Le résultat de **25,7 ± 0,4 ms** regroupe déjà plusieurs opérations avant le premier changement visible ; le balayage ajoute ensuite un délai qui varie selon la position sur l’écran. L’étude montre donc pourquoi le budget dépend du point de mesure et du matériel. Elle ne fournit pas une ventilation complète du budget en cinq coûts séparés.

Le résumé du cours donne comme repères **20 ms** pour le mouvement-vers-photon et environ **10 ms** disponibles pour le code. Ce sont les repères du cours, pas des mesures effectuées sur le DK2 de l’étude ci-dessus.

## Sources

- Friston, Sebastian, Anthony Steed, Simon Tilbury et Georgi Gaydadjiev, « [Construction and Evaluation of an Ultra Low Latency Frameless Renderer for VR](https://doi.org/10.1109/TVCG.2016.2518079) », *IEEE Transactions on Visualization and Computer Graphics*, 2016. [Version intégrale consultée](https://pure.rug.nl/ws/portalfiles/portal/94413264/07383313.pdf).
- Hoffman, David M. et Grace Lee, « [Temporal Requirements for VR Displays to Create a More Comfortable and Immersive Visual Experience](https://doi.org/10.1002/msid.1018) », *Information Display*, 2019. Cette source décrit les étapes d’une chaîne d’affichage VR et distingue rendu, reprojection, transmission/balayage, transition LCD et émission ; elle ne donne pas une mesure unique applicable à tous les casques.
