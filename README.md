# HopfieldProject
Réseau de neurones de Hopfield
Auteurs  : Marta Corradini, Giovanni Ferrera Presti, Eugenio Lischi
Date : 20 août 2025
1. Introduction

Ce projet développe un réseau de neurones de type Hopfield destiné à mémoriser et à reconnaître des motifs binaires (patterns). Son fonctionnement repose sur la mémoire associative caractéristique de ce modèle, qui permet au réseau d'associer une image légèrement dégradée à l'un des motifs utilisés pendant l'entraînement. Il s'agit d'un processus itératif au cours duquel le réseau converge vers un état stable, c'est-à-dire vers un minimum de la fonction d'énergie. Cette fonction est une grandeur mathématique qui mesure la « stabilité » de l'état du réseau. Chaque mise à jour des neurones diminue l'énergie, ou la laisse inchangée, afin de faire converger le système vers des minima d'énergie représentant les motifs mémorisés.

Le programme fonctionne en trois étapes principales :
- Acquisition des motifs : quatre images prédéfinies sont déjà incluses dans le code. Elles sont redimensionnées (jusqu'à une résolution de 64 × 64 pixels), puis converties en images binaires (noir et blanc). Au lancement du programme, l'utilisateur doit choisir l'une des quatre images. Celle-ci est ensuite dégradée par l'une des cinq méthodes de dégradation possibles et affichée à l'écran. La méthode de dégradation est choisie au hasard.
- Entraînement de la matrice : la matrice des poids est calculée à partir des quatre images originales, selon la règle de Hebb. Cette étape correspond à l'entraînement du réseau.
- Rappel (convergence) : lorsque l'utilisateur ferme la fenêtre affichant l'image dégradée, la matrice des poids est appliquée à cette image. En cinq itérations au maximum, le programme cherche à la ramener à une configuration stable. À la fin, il affiche l'image obtenue et un message indiquant si le réseau a reconnu l'un des motifs originaux.
2. Structure du projet
Le code est organisé en plusieurs modules :
- tools.hpp / tools.cpp : ensemble de fonctions pour gérer les motifs (redimensionnement, conversion binaire, dégradation et affichage). Cinq méthodes de dégradation ont été implémentées : la première modifie la couleur de 1 000 pixels ; les deux suivantes agissent sur les lignes (l'une rend des lignes entières noires, l'autre crée des bandes horizontales blanches qui ne sont pas forcément alignées) ; les deux dernières produisent des dégradations verticales et diagonales.
- matrix.hpp / matrix.cpp : classe qui construit la matrice des poids synaptiques selon la règle de Hebb.
- convergence.hpp / convergence.cpp : classe qui gère les mises à jour successives et la convergence du réseau, en appliquant la règle de Hopfield.
- main.cpp : fichier principal du programme. Il gère l'interaction avec l'utilisateur et les trois étapes décrites plus haut.
- test.cpp : fichier contenant plusieurs tests pour vérifier le bon fonctionnement des principales fonctions implémentées.
3. Instructions de compilation et d'exécution
Le projet utilise CMake pour la compilation. Voici les étapes décrites dans le document original.
1. Installer la bibliothèque externe SFML. SFML est utilisée pour l'affichage graphique des motifs, mais la logique du réseau de neurones peut également fonctionner sans cette bibliothèque, en mode texte uniquement.
2. Installer Ninja (système de compilation), puis configurer le projet avec CMake :
   cmake -S . -B build -G "Ninja Multi-Config"
3. Compiler :
   cmake --build build --config Debug

   cmake --build build --config Debug --target test

   cmake --build build --config Release

   cmake --build build --config Debug --target test
5. Exécuter le programme :
   ./build/Debug/network
Un dossier images/ a été créé à la racine du projet. Il contient toutes les images nécessaires au programme.

La commande suivante, présente dans CMakeLists.txt, permet de copier automatiquement les images dans le dossier build/ lors de la génération des fichiers de compilation :
file(COPY ${CMAKE_SOURCE_DIR}/images DESTINATION ${CMAKE_BINARY_DIR})
L'utilisateur n'a donc pas besoin de copier les images manuellement. Elles sont déjà disponibles dans build/, et le programme peut y accéder au moyen du chemin relatif images/nomdufichier.
4. Paramètres d'entrée et format de sortie
Au démarrage, le programme demande de choisir un nombre entier entre 1 et 4, correspondant au motif à sélectionner. Si l'utilisateur saisit un autre nombre ou une valeur non valide, un message d'erreur s'affiche.

Exemple d'interaction (message du programme conservé en italien) :
output: Cosa vuoi vedere (1, 2, 3, 4)??
input: 2
Le programme affiche deux images :
- Après la saisie du numéro, une fenêtre graphique présente l'image dégradée.
- Lorsque l'utilisateur ferme cette fenêtre, le programme commence les itérations, puis affiche l'image finale, suivie d'un message indiquant le résultat.
Messages possibles, tels qu'ils figurent dans le document original (en italien) :
Il vettore è stato riconosciuto come uno dei pattern originali dopo tot interazioni.
ou :
Il vettore NON è stato riconosciuto (numero max di iterazioni raggiunto).
En français, ces messages signifient respectivement que le motif a été reconnu après un certain nombre d'itérations, ou qu'il n'a pas été reconnu avant d'atteindre le nombre maximal d'itérations.
5. Stratégie de test
Les tests implémentés vérifient le fonctionnement de trois fonctions principales :
- matrixgenerator : cette fonction construit et entraîne la matrice de Hopfield à partir des motifs fournis en entrée. Les tests vérifient les propriétés essentielles de la matrice : elle doit être symétrique, avoir une diagonale nulle et être cohérente avec les motifs utilisés. Le nombre et la longueur des motifs varient afin de tester des matrices de différentes dimensions. La gestion des erreurs est également vérifiée lorsque les motifs ont des dimensions différentes ou une longueur nulle.
- refresh : cette fonction met à jour un motif dégradé à l'aide de la matrice des poids. Les tests vérifient d'abord la gestion des erreurs lorsque les dimensions de la matrice et du vecteur ne correspondent pas. Ensuite, plusieurs exemples simples de matrices et de vecteurs sont utilisés pour contrôler le processus de mise à jour.
- energy : cette fonction calcule l'énergie associée à un état donné du vecteur. Les tests vérifient d'abord les erreurs de dimensions entre la matrice et le motif. Ils vérifient ensuite que l'énergie de l'état diminue ou reste constante d'une itération à l'autre, conformément au comportement attendu.
6. Interprétation des résultats obtenus
Dans la plupart des cas, le vecteur dégradé atteint un état stable après une seule itération, ou au maximum deux. Lorsque ce n'est pas le cas, les expériences montrent que des itérations supplémentaires (jusqu'à la limite fixée à cinq) améliorent rarement le résultat. Si le réseau ne converge pas rapidement vers un attracteur correspondant à un motif attendu, il reste généralement « bloqué » dans un état parasite et ne parvient pas à reconnaître le motif correct.

Un autre résultat concerne la capacité de mémorisation. Avec la méthode utilisée, le réseau peut distinguer correctement un petit nombre d'images (environ quatre), à condition qu'elles soient suffisamment différentes. Lorsque les motifs mémorisés sont trop similaires, le réseau a tendance à les confondre : il peut reconnaître le mauvais motif ou converger vers un état parasite. Nous avons ainsi dû remplacer l'une des quatre images initiales, car elle ressemblait trop à une autre. Ce phénomène est cohérent avec les limites théoriques du réseau de Hopfield : sa capacité maximale augmente seulement de façon linéaire avec la dimension du vecteur et reste inférieure à celle de modèles plus avancés.

Du point de vue de la dynamique, la fonction d'énergie implémentée s'est révélée être un indicateur utile. Dans presque tous les tests, l'état du réseau converge vers un minimum local d'énergie, ce qui confirme que son évolution tend à se stabiliser dans un attracteur. Cela ne garantit toutefois pas que cet attracteur corresponde à l'un des motifs mémorisés au départ. En cas d'échec de reconnaissance, l'énergie reste stable, mais l'état final n'appartient pas à l'ensemble des motifs originaux.

En résumé, les résultats montrent que l'algorithme développé est capable de reconstruire correctement des motifs dégradés dans des situations simples, avec peu d'exemples bien distincts. Lorsque l'ensemble des images devient plus complexe, les limites du réseau de Hopfield et de la règle de mise à jour choisie (la fonction refresh) deviennent plus visibles et réduisent la fiabilité de la reconnaissance.
7. Déclaration concernant l'utilisation d'outils d'intelligence artificielle
Nous avons utilisé ChatGPT principalement pour mieux comprendre l'utilisation de la bibliothèque graphique SFML, notamment pour écrire le code permettant d'afficher les images à l'écran.

Après la rédaction d'une première version du projet, nous avons aussi cherché à rendre le code plus lisible et plus élégant. Nous avons surtout travaillé à réduire le nombre de boucles explicites, en essayant d'en remplacer certaines par des algorithmes de la bibliothèque standard de C++. Dans ce cadre également, ChatGPT a été consulté.
8. Conclusions
La réalisation de ce programme a été très intéressante pour nous, aussi bien pour la programmation elle-même que pour la compréhension des réseaux de neurones associatifs, dont les mécanismes interviennent dans de nombreux processus courants.

Nous avons d'abord apprécié de pouvoir développer un programme complet en équipe, depuis les premières idées jusqu'au résultat final. Ce travail nous a permis de mettre en pratique les connaissances acquises pendant l'année, ainsi que nos capacités de raisonnement. La réalisation du projet n'a pas été immédiate : elle nous a donné l'occasion de relever des difficultés et de comprendre l'importance de la collaboration et du travail en groupe dans les activités scientifiques.

Nous sommes également satisfaits d'avoir choisi ce sujet, car le fonctionnement du réseau de neurones nous a beaucoup intéressés. Nous avons compris que ce programme constitue une version simplifiée de certaines capacités de notre cerveau, notamment la reconnaissance d'images ressemblant à celles qui sont présentes dans notre mémoire.

Enfin, le processus itératif qui conduit à un état d'énergie stable rappelle le rôle des états stables dans de nombreux processus physiques spontanés. Ce projet a donc été pour nous une occasion de relier différentes connaissances et d'en acquérir de nouvelles.
