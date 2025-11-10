# 🧠 Custom Memory Allocator in C

**Authors:** Adam TAWFIK & Abdallah ABDELSADEK  
**School:** Polytech Grenoble  
**Language:** C  
**Project type:** TP Système — Allocateur Mémoire

---

## 🧩 Description du projet

Ce projet implémente un **système de gestion de mémoire personnalisé** (allocateur mémoire) inspiré du fonctionnement de `malloc()` et `free()`.  
La mémoire est gérée sous forme de **liste chaînée** composée de blocs libres et de blocs occupés.

L’objectif est de :
- Gérer dynamiquement la mémoire via une structure simple et efficace.
- Implémenter différentes stratégies d’allocation (`first-fit`, `best-fit`, `worst-fit`).
- Gérer la libération et la fusion des blocs libres.
- Tester le fonctionnement complet à l’aide de programmes de vérification.

---

## ⚙️ Fonctionnalités principales

### 🔹 Structure des blocs
Chaque bloc mémoire contient :
- La **taille totale** du bloc.
- Un **pointeur vers le bloc suivant**.
- Un **indicateur d’état** (libre ou occupé).
- Un **pointeur de fonction** pour la stratégie de recherche de bloc libre.

### 🔹 Allocation
L’allocation est influencée par :
1. La **taille demandée** (alignée sur 16 octets pour éviter les erreurs et améliorer la vitesse).
2. La **stratégie d’allocation** utilisée :
   - `mem_fit_first` → premier bloc libre convenable.  
   - `mem_fit_best` → plus petit bloc libre suffisant.  
   - `mem_fit_worst` → plus grand bloc libre disponible.

### 🔹 Libération
Lors de la libération d’un bloc :
- Le programme gère la **fusion des blocs libres adjacents** (avant et après).  
- Les adresses allouées sont stockées dans un tableau pour faciliter la libération.

### 🔹 Tests intégrés
Deux tests principaux ont été ajoutés :
1. **Test Free :** libération d’une mémoire non allouée et fusion des blocs.  
2. **Test Realloc :** vérifie la réallocation correcte d’un bloc existant.

Pour exécuter tous les tests :
```bash
make test

