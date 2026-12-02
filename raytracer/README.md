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
- [ ] Intersections rayon-sphère, rayon-plan et rayon-triangle
- [ ] Matériaux : diffus (lambertien), métal, verre (réflexion et réfraction)
- [ ] Path tracing : éclairage global par échantillonnage de Monte-Carlo, anticrénelage
- [ ] Chargement de maillages `.obj` et accélération par une hiérarchie de volumes englobants (BVH)
- [ ] Rendu multithread

## Les maths derrière le code

<!-- Rédige chaque section toi-même au fur et à mesure : démontre la formule, puis renvoie vers le code. -->

### Rayons et caméra
Un rayon est la demi-droite P(t) = O + t·d, avec t ≥ 0. Chaque pixel (i, j) correspond à un point d'un écran virtuel placé à une distance 1 devant la caméra ; le rayon part du centre de la caméra et passe par ce point.

### Intersection rayon-sphère
_À rédiger : remplacer P(t) dans |P − C|² = r², résoudre l'équation du second degré en t, discuter le signe du discriminant._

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
