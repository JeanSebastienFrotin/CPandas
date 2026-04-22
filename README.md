# Cuddle (G-AIA-200)
`Projet débuté le 07/03/2026`

Le but du projet **Cuddle** est de recréer la librairie [**Pandas de python en C**](https://pandas.pydata.org/),
un pilier dans la manipulation de données, notamment pour gérer les 
**fichiers .CSV et les structures de données complexes**. Ce projet de 3 semaines a pour but
de nous en apprendre plus sur les **différents types en C**, la gestion de données et l'optimisation de code.

>**Compiler la libraire**
>```bash
>make
>```
>**Tester la libraire avec votre code**
>```bash
>gcc `votre main` -Iinclude -L. -lcuddle -o cuddle
>```
>**Compiler les tests unitaires**
>```bash
>make tests_run
>```

## Fonction recréées

### Fonctions principales
| Fonction | Description |
|--------|-------------|
| `df_read_csv` | Lit un fichier CSV et extrait les données pour remplir une structure |
| `df_write_csv` | Écrit les données de la structure dans un fichier CSV |

### Opérations basiques
| Fonction | Description |
|--------|-------------|
| `df_head` | Retourne une nouvelle structure contenant uniquement les *n* premières lignes |
| `df_tail` | Retourne une nouvelle structure contenant uniquement les *n* dernières lignes |
| `df_shape` | Affiche le nombre de lignes et de colonnes de la structure |
| `df_info` | Affiche le nom des colonnes ainsi que leur type |
| `df_describe` | Fournit des statistiques pour chaque colonne numérique |

### Filtering
| Fonction | Description |
|--------|-------------|
| `df_filter` | Retourne une nouvelle structure contenant uniquement les lignes qui respectent une condition |

### Sorting
| Fonction | Description |
|--------|-------------|
| `df_sort` | Retourne une nouvelle structure triée selon une colonne donnée |

### Aggregation
| Fonction | Description |
|--------|-------------|
| `df_groupby` | Regroupe les données par colonne et additionne les valeurs correspondantes |

### Transformation
| Fonction | Description |
|--------|-------------|
| `apply` | Transforme les valeurs d'une colonne à l'aide d'une fonction fournie |
| `to_type` | Convertit les valeurs d'une colonne vers un autre type via une fonction externe |

### Utilities
| Fonction | Description |
|--------|-------------|
| `get_value` | Retourne la valeur située à une ligne et une colonne spécifiques |
| `get_values` | Retourne toutes les valeurs d'une colonne |
| `get_unique_values` | Retourne toutes les valeurs uniques d'une colonne |
| `df_free` | Libère toute la mémoire utilisée par la structure |
