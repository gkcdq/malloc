# 🛠️ Malloc - Dynamic Memory Allocation Library

Ce projet consiste à réimplémenter les fonctions clés de gestion dynamique de la mémoire de la bibliothèque C standard (`malloc`, `free`, `realloc`), ainsi qu'une fonction de monitoring de l'état de la mémoire (`show_alloc_mem`). 

L'objectif principal est de concevoir un allocateur d'arènes mémoire efficace, limitant les appels système coûteux (`mmap`, `munmap`) tout en garantissant un alignement strict et la sécurité des accès concurrents (*Thread-Safety*).

---

## 🏗️ Architecture & Stratégie d'Allocation

Pour minimiser les basculements dans le noyau Linux, la mémoire est segmentée en trois catégories de tailles de blocs, gérées au sein de listes chaînées de blocs de métadonnées (`t_block`) :

| Catégorie | Taille de la Requête | Stratégie d'Allocation |
| :--- | :--- | :--- |
| **TINY** | $\le 128$ octets | Pré-allocation d'arènes d'au moins 100 blocs, découpés par *Split*. |
| **SMALL** | $\le 1024$ octets | Pré-allocation d'arènes d'au moins 100 blocs, découpés par *Split*. |
| **LARGE** | $> 1024$ octets | Allocation dédiée et immédiate via appel `mmap` unitaire. |

### 🔬 Structure d'un Bloc de Mémoire (`t_block`)
Chaque allocation est précédée d'un header discret de 32 octets aligné contenant :
* `size_t size` : La taille brute des données utilisateur (toujours alignée à 16 octets).
* `int is_allocated` : Flag d'occupation (1 si utilisé, 0 si libre).
* `struct s_block *next / *prev` : Pointeurs de navigation pour le parcours et les fusions.

---

## ⚙️ Fonctionnalités Implémentées

### 🧩 1. `my_malloc(size_t size)`
* **Alignement strict :** Toutes les adresses mémoires renvoyées à l'utilisateur sont alignées sur des frontières de **16 octets** (`ALIGN16`), conformément aux architectures modernes x86_64 / ARM.
* **Mécanisme de Split :** Lorsqu'un bloc libre existant dans une arène `TINY` ou `SMALL` est trouvé et s'avère significativement plus grand que la taille demandée, il est découpé en deux. La portion restante est réinjectée immédiatement comme nouveau bloc disponible.

### ♻️ 2. `my_free(void *ptr)`
* **Coalescence (Fusion de mémoire) :** Pour éviter la fragmentation de la mémoire, lorsque un bloc est libéré, `my_free` inspecte ses voisins directs (`next` et `prev`). Si l'un d'eux (ou les deux) est également libre, ils sont fusionnés en un unique grand bloc.
* **Restitution LARGE :** Pour les allocations `LARGE`, la mémoire est rendue immédiatement au système d'exploitation via `munmap`.

### 🔄 3. `my_realloc(void *ptr, size_t size)`
* Optimisation de taille : Si la nouvelle taille demandée est inférieure ou égale à la taille actuelle du bloc, le pointeur actuel est conservé sans déplacement de données.
* Relocalisation sécurisée : Si le bloc doit grandir, une nouvelle zone est allouée, les données y sont copiées via `memcpy`, et l'ancienne zone est libérée sans risque de fuite en cas d'échec d'allocation.

### 🧵 4. Thread-Safety (Multi-threading)
L'intégralité de la bibliothèque est protégée contre les *Race Conditions* (accès simultanés par plusieurs threads) grâce à l'utilisation d'un verrou global `pthread_mutex_t`, rendant son utilisation parfaitement sûre au sein d'applications multi-threadées.

---

## 🛠️ Compilation & Utilisation

Le Makefile gère automatiquement la détection de l'architecture hôte via la variable `$HOSTTYPE`.

### Règles disponibles :
* `make` : Compile la `libft`, compile l'allocateur et génère la bibliothèque partagée ainsi que son lien symbolique.
* `make clean` : Supprime les fichiers objets (`.o`) du projet et de la libft.
* `make fclean` : Supprime les fichiers objets, la bibliothèque `.so` et le lien symbolique.
* `make re` : Force une recompilation totale et propre.

```bash
# Compiler le projet
$ make

# Résultat attendu :
# libft_malloc_x86_64_Linux.so  <- Bibliothèque réelle
# libft_malloc.so               <- Lien symbolique