# Raytracer

Un path tracer physiquement réaliste, écrit de zéro en C++17, sans autre dépendance qu'une bibliothèque d'écriture PNG.
Chaque fonctionnalité s'appuie sur les maths qu'elle implémente et sur une mesure.

<!-- Remplace par ton plus beau rendu dès que tu en as un -->
![Dernier rendu](renders/latest.png)

## Compiler et lancer

Prérequis : un compilateur C++17 (MSVC 2022, GCC 11+ ou Clang 14+), CMake 3.20+ et Git.

```bash
cmake --preset default        # configuration (télécharge stb et doctest)
cmake --build --preset default
ctest --preset default        # lance les tests unitaires
```

Puis lance le moteur de rendu (le nom du fichier de sortie est facultatif) :

```bash
build/Release/raytracer.exe render.png   # Windows (MSVC)
build/raytracer render.png               # Linux / macOS
```

Dans VS Code, ouvre le dossier, accepte les extensions recommandées (C/C++, CMake Tools), choisis le preset `Release`, puis utilise **Build** et **Run** dans la barre d'état.

## Feuille de route

- [x] Un rayon par pixel depuis une caméra sténopé, sortie PNG
- [ ] Intersections
  - [x] Rayon-sphère, avec tests unitaires (touché en t = 0,5, rayon décalé qui rate)
  - [x] Normale au point d'impact, affichée en couleur pour vérifier t
  - [ ] Plusieurs objets dans la scène (interface commune, on garde l'impact le plus proche)
  - [ ] Rayon-plan (un sol)
  - [ ] Rayon-triangle (algorithme de Möller-Trumbore)
- [ ] Anticrénelage : plusieurs rayons par pixel
- [ ] Matériaux : diffus (lambertien), métal, verre (réflexion et réfraction)
- [ ] Path tracing : éclairage global par échantillonnage de Monte-Carlo
- [ ] Chargement de maillages `.obj` et accélération par une hiérarchie de volumes englobants (BVH)
- [ ] Rendu multithread

## Les maths derrière le code

<!-- Rédige chaque section toi-même au fur et à mesure : démontre la formule, puis renvoie vers le code. -->

### Rayons et caméra
Un rayon est la demi-droite P(t) = O + t·d, avec t ≥ 0. Chaque pixel (i, j) correspond à un point d'un écran virtuel placé à une distance 1 devant la caméra ; le rayon part du centre de la caméra et passe par ce point.

### Intersection rayon-sphère
Une sphère de centre C et de rayon r, c'est juste l'ensemble des points P qui sont à une distance r de C. Pour ne pas traîner de racine carrée, je l'écris avec la distance au carré :

    |P − C|² = r²

Et comme |v|² = v·v, ça revient à écrire (P − C)·(P − C) = r².

Mon rayon, lui, c'est P(t) = O + t·d. La question « est-ce que le rayon touche la sphère ? » devient donc : est-ce qu'il existe un t ≥ 0 pour lequel le point P(t) vérifie l'équation de la sphère ? Je remplace P par O + t·d :

    (O + t·d − C)·(O + t·d − C) = r²

Pour alléger, je note oc = C − O, le vecteur qui va de l'origine du rayon jusqu'au centre de la sphère. Alors O + t·d − C = t·d − oc, et je développe comme une identité remarquable, (u − v)² = u² − 2u·v + v² :

    t²(d·d) − 2t(d·oc) + (oc·oc) − r² = 0

On tombe sur une bonne vieille équation du second degré en t, de la forme a·t² + b·t + c = 0, avec :

- a = d·d (la longueur de d au carré)
- b = −2(d·oc)
- c = oc·oc − r²

Une petite simplification que j'ai remarquée en codant : b contient toujours un facteur −2. Si je pose h = d·oc, alors b = −2h, et dans la formule du lycée t = (−b ± √(b² − 4ac)) / 2a, les 2 et les 4 se simplifient :

    t = (h ± √(h² − a·c)) / a

C'est exactement ce que calcule `Sphere::hit` dans [src/sphere.hpp](src/sphere.hpp). Ça fait quelques multiplications en moins, mais surtout je trouve ça plus lisible.

Tout se joue sur le signe du discriminant Δ = h² − a·c :

- Δ < 0 : pas de solution réelle, la droite passe à côté de la sphère.
- Δ = 0 : une seule solution, le rayon frôle la sphère (il lui est tangent).
- Δ > 0 : deux solutions, le rayon entre dans la sphère en t₁ = (h − √Δ)/a et en ressort en t₂ = (h + √Δ)/a.

Il reste un piège qui m'a fait réfléchir : l'équation parle d'une droite entière, alors qu'un rayon n'est qu'une demi-droite. Une solution avec t négatif correspond à un point situé derrière la caméra, qu'il ne faut surtout pas compter. C'est pour ça que `hit` prend un intervalle [t_min, t_max]. Je teste d'abord t₁, la plus petite racine, donc le point le plus proche. Si elle sort de l'intervalle, j'essaie t₂ (ça arrive par exemple quand l'origine du rayon est à l'intérieur de la sphère). Si aucune des deux ne convient, le rayon rate la sphère.

Pour me convaincre que tout ça marche, j'ai refait à la main le calcul des tests de [tests/test_sphere.cpp](tests/test_sphere.cpp). La sphère a pour centre C = (0, 0, −2) et pour rayon r = 1.

Premier cas, le rayon part de O = (0, 0, 0) avec d = (0, 0, −2) :

- oc = (0, 0, −2), donc a = 4, h = 4 et c = 4 − 1 = 3
- Δ = 16 − 12 = 4, donc √Δ = 2
- t₁ = (4 − 2)/4 = 0,5 et t₂ = (4 + 2)/4 = 1,5

Le point d'impact est P(0,5) = (0, 0, −1), c'est bien la face avant de la sphère, et P(1,5) = (0, 0, −3) est le point où le rayon ressort par l'arrière.

Deuxième cas, je décale le rayon vers le haut : O = (0; 1,5; 0), même direction :

- oc = (0; −1,5; −2), donc a = 4, h = 4 et c = 2,25 + 4 − 1 = 5,25
- Δ = 16 − 21 = −5 < 0

Le discriminant est négatif, donc pas d'intersection. Ça colle avec l'intuition : le rayon passe à 1,5 du centre, alors que la sphère n'a qu'un rayon de 1.

### Réflexion et réfraction
_À rédiger : réflexion miroir r = d − 2(d·n)n, loi de Snell-Descartes, approximation de Schlick._

### Intégration de Monte-Carlo
_À rédiger : pourquoi la moyenne de N échantillons aléatoires converge, et pourquoi le bruit décroît en 1/√N._

### Hiérarchie de volumes englobants
_À rédiger : construction de l'arbre, test rayon-boîte (méthode des slabs), pourquoi le coût passe de O(n) à environ O(log n)._

## Mesures de performance

<!-- Mesure toujours sur la même scène ; note ton processeur. -->

| Scène | Triangles | Échantillons/pixel | Naïf | BVH | BVH + threads |
| --- | --- | --- | --- | --- | --- |
| _à remplir_ | | | | | |

## Ce que j'ai appris et limites actuelles

_À rédiger à la fin : ce qui a été difficile, ce que tu ferais autrement, ce qui manque encore._

## Licence

MIT, voir [LICENSE](LICENSE).
