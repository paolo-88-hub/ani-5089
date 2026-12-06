# Journal de bord du portage

> **Note de méthode :** ces entrées sont reconstituées à partir des sorties de commandes et des fichiers conservés pendant notre travail. Les hypothèses initiales et les durées n’ayant pas été notées au moment des incidents, les formulations « J’ai cru » et les minutes sont des estimations rétrospectives, pas des mesures contemporaines. À partir de maintenant, le journal doit être complété au moment de chaque nouvel incident.

## Entrée 1 — Détection du workspace Jenga

Symptôme : `jenga info -v` affiche `Error loading workspace: useconfig: fichier de config introuvable: C:\Users\PAOLO\AppData\Local\Temp\ani-5089-R3D-kit\R3D\R3D.jenga` et charge `C:\Users\PAOLO\ani-5089\attenuations-build.jenga`.

J'ai cru : Jenga allait utiliser le projet du dossier où je lançais la commande, ou trouver une copie valide du kit R3D.

C'était : l’auto-détection a choisi le fichier de workspace à la racine du dépôt. Celui-ci référence un fichier `R3D.jenga` dans un dossier temporaire qui n’existe plus. Le problème venait du workspace sélectionné, pas du code C++.

Temps perdu : 2 minutes environ (estimation rétrospective).

## Entrée 2 — Ajout Git bloqué

Symptôme : `git add` répond `fatal: Unable to create 'C:/Users/PAOLO/ani-5089/.git/index.lock': Permission denied`.

J'ai cru : l’index Git pouvait être bloqué par un autre processus ou endommagé.

C'était : l’environnement autorisait l’écriture dans le dossier du projet, mais protégeait le dossier `.git`. L’index n’était pas corrompu ; il fallait l’autorisation d’écriture adaptée pour l’opération Git.

Temps perdu : 1 minute environ (estimation rétrospective).

## Entrée 3 — Outils Android absents

Symptôme : la recherche de `adb` ne renvoie aucune commande ; les chemins Android SDK vérifiés ne contiennent pas `adb.exe`, aucune variable `ANDROID_*` n’est configurée et Windows ne signale aucun périphérique Android présent.

J'ai cru : les outils Android seraient déjà installés avec Jenga ou qu’un appareil serait visible immédiatement.

C'était : aucun SDK Android/ADB n’était disponible dans cet environnement et aucun appareil ou émulateur n’était connecté. Sans ces outils et sans cible Android, impossible de lancer l’application et de recueillir honnêtement une trace système.

Temps perdu : 3 minutes environ (estimation rétrospective des vérifications).

## Entrée 4 — Fichiers locaux ajoutés par Jenga

Symptôme : après `jenga build`, le dossier de l’exercice contient aussi un répertoire `Build` et un `pyrightconfig.json`, en plus des fichiers préparés pour le rendu.

J'ai cru : la construction écrirait seulement la sortie compilée et le journal demandé.

C'était : Jenga avait produit des fichiers locaux de construction et sa configuration d’aide à l’IDE. Ils ne faisaient pas partie des livrables ; je les ai identifiés puis retirés du dossier à rendre, en conservant le journal complet de la construction réussie.

Temps perdu : 1 minute environ (estimation rétrospective).

## Entrée 5 — Source nécessaire absente de la liste des livrables

Symptôme : l’énoncé demande d’écrire `main.cpp` et le projet doit compiler ses sources, mais la liste des fichiers à rendre ne nomme que `projet.jenga` et `sortie-build.txt`.

J'ai cru : la liste « exactement ces fichiers » signifiait qu’il fallait retirer `main.cpp` après la construction.

C'était : sans `main.cpp`, le projet déclaré par `files(["main.cpp"])` ne serait plus reconstructible. J’ai gardé ce fichier source minimal dans le dossier ; Jenga a alors trouvé une source, compilé le programme et confirmé `Build Successful`.

Temps perdu : 2 minutes environ (estimation rétrospective pour résoudre cette contradiction).
