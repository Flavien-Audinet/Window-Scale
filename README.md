# 🎮 **Window Ratio Lock**
*Un script AutoHotkey pour verrouiller, redimensionner et confiner la souris dans les fenêtres de jeux/applications en 1080p → 2160p.*

---

---

## 📋 **Description**
Ce script est conçu pour les **gamers et les utilisateurs multi-écrans** qui veulent :
✅ **Forcer un ratio d'écran** (16:9, 21:9, **32:9**) sur leurs applications ou jeux.
✅ **Éviter les clics accidentels** sur la barre des tâches grâce à une **bordure de 40px**.
✅ **Confinement de la souris** dans la fenêtre du jeu pour une immersion totale.
✅ **Redimensionnement automatique** en 4K (2160p) avec centrage parfait.

---

---

## 📥 **📌 Installation et Prérequis**

### 1️⃣ **Télécharger AutoHotkey (Obligatoire)**
→ **[Télécharger AutoHotkey v1.1+](https://www.autohotkey.com/download/)**
*(Le script ne fonctionnera pas sans AutoHotkey installé.)*

---

### 2️⃣ **Télécharger le Script**
→ **[Télécharger Window Scale.ahk](https://github.com/Flavien-Audinet/Window-Ratio-Lock/blob/main/Window%20Scale.ahk)**

---
### 3️⃣ **Exécuter le Script**
- **Fais un clic droit** sur `Window Scale.ahk`.
- Sélectionne **"Exécuter en tant qu'administrateur"** *(**OBLIGATOIRE** pour que `ClipCursor` fonctionne correctement)*.

---

---
---

## 🎯 **📌 Fonctionnalités Détaillées**

---

### 🔹 **1. Redimensionnement Automatique en 4K**
Le script **redimensionne automatiquement** une fenêtre en **2160p** (4K) selon le **ratio sélectionné** :
- **16:9** : 1920x1080 → **3840x2160**
- **21:9** : 2560x1080 → **5120x2160**
- **32:9** : 3840x1080 → **7680x2160** *(**NOUVEAU dans la v2.0**)*

**Fonctionnement :**
1. Appuie sur **`Ctrl+Alt+L`** pour **verrouiller la fenêtre active** (celle sous ton curseur).
2. Le script **redimensionne et centre** la fenêtre selon le ratio actuel.
3. Si tu changes de ratio (**`Ctrl+Alt+R`**), la fenêtre est **automatiquement redimensionnée et recentrée**.

**Exemple :**
- Si tu as un jeu en **1920x1080 (16:9)**, il sera **étiré en 3840x2160** et centré sur ton écran 4K.

---

### 🔹 **2. Gestion de la Souris *(NOUVEAU dans la v2.0)*
Deux **nouveaux modes** pour contrôler la souris et éviter les interférences avec la barre des tâches ou le bureau :
   **Mode**               | **Raccourci** | **Description**                                                                                     |
 |------------------------|---------------|-----------------------------------------------------------------------------------------------------|
 | **Bordure de 40px**    | `Ctrl+Alt+B`  | Empêche la souris de **descendre dans les 40 derniers pixels** de l'écran (pour éviter de cliquer sur la barre des tâches). |
 | **Confinement**        | `Ctrl+Alt+C`  | **Bloque la souris dans la fenêtre** du jeu/application (elle ne peut plus sortir).                   |

**💡 Fonctionnement combiné :**
- Si tu actives **les deux modes en même temps**, la souris sera :
  - **Confinée à la fenêtre** (comme avec le mode Confinement seul).
  - **ET ne pourra pas descendre dans les 40 derniers pixels** de l'écran (même si elle est dans la fenêtre).
  - *Exemple : Si ta fenêtre fait 5120x2160 (21:9), la souris sera bloquée dans cette fenêtre, mais ne pourra pas aller en dessous de 2120px (2160 - 40).*

---

### 🔹 **3. Autres Fonctionnalités Utiles**
 | **Fonction**               | **Raccourci**       | **Description**                                                                                     |
 |----------------------------|---------------------|-----------------------------------------------------------------------------------------------------|
 | **Mode fenêtré forcé**     | `Ctrl+Alt+F`        | Force la fenêtre en mode **borderless** (sans bordures, comme un plein écran sans barre des tâches). |
 | **Verrouiller/Déverrouiller** | `Ctrl+Alt+L`    | Verrouille la fenêtre sous ton curseur pour l'appliquer le script. Déverrouille pour revenir à la normale. |
 | **Changer de ratio**        | `Ctrl+Alt+R`        | Passe au **ratio suivant** (16:9 → 21:9 → 32:9 → 16:9...).                                       |
 | **Activer/Désactiver**      | `Ctrl+Alt+P`        | Active ou désactive le **mode principal** (redimensionnement automatique).                       |
 | **Quitter le script**       | `Ctrl+Alt+Q`        | Ferme le script et restaure les fenêtres à leur état d'origine.                                   |

---

---
---

## 🔄 **📌 Changements par rapport à l'Ancienne Version**

### ✅ **Nouveautés Majeures**
 | **Fonctionnalité**               | **Ancienne Version** | **Nouvelle Version** | **Impact** |
 |----------------------------------|----------------------|----------------------|------------|
 | **Ratios supportés**             | 16:9, 21:9          | **16:9, 21:9, 32:9** | Support des écrans ultra-larges (ex: 7680x2160). |
 | **Gestion de la souris**         | ❌ Aucune           | ✅ **Bordure + Confinement** | Évite les clics accidentels et bloque la souris dans la fenêtre. |
 | **Raccourcis**                    | 5 raccourcis         | **7 raccourcis** (+ `B` et `C`) | Contrôle plus fin. |
 | **Intervalle de vérification**   | 300ms               | **1ms** (timer ultra-rapide) | Réactivité instantanée. |
 | **Mode administrateur**          | Optionnel           | **Obligatoire** | Garantit que `ClipCursor` fonctionne. |
 | **Restauration des fenêtres**    | Basique             | **Sauvegarde complète** (style, position, taille) | Retour à la normale garanti. |

---

### ⚡ **Améliorations Techniques**
1. **Timer ultra-rapide (1ms)** :
   - Le script vérifie et réapplique `ClipCursor` **toutes les 1ms** pour éviter que le jeu ou Windows ne réinitialise la position de la souris.

2. **Utilisation de `ClipCursor`** :
   - Méthode plus **propre et stable** que `MouseMove` (qui peut faire kick sur certains jeux).
   - **Compatibilité optimisée** avec les jeux en plein écran.

3. **Combinaison des modes** :
   - La **bordure** et le **confinement** peuvent être **activés en même temps** sans conflit.
   - Si les deux sont activés, la souris est **confinée à la fenêtre ET ne peut pas descendre dans les 40 derniers pixels**.

4. **Messages ToolTip simplifiés** :
   - Moins intrusifs et plus clairs (ex: "Bordure: ON (40px)" au lieu d'un long message).

---

### 📉 **Suppressions**
- **Messages détaillés** dans les ToolTip (remplacés par des notifications courtes).

---

---
---

## ⚠️ **📌 Bugs Connus et Solutions**
 | **Bug** | **Cause** | **Solution** |
 |---------|-----------|--------------|
 | **La souris sort de la fenêtre après un changement de mode (bordure/confinement).** | Le jeu a capturé la souris avant que `ClipCursor` ne soit réappliqué. | Réactive le mode (`Ctrl+Alt+B` ou `Ctrl+Alt+C`) pour forcer la réapplication de `ClipCursor`. |
 | **Le confinement ne fonctionne pas avec mon jeu.** | Certains jeux (ex: avec **Easy Anti-Cheat** ou **BattlEye**) bloquent `ClipCursor`. | Désactive le confinement (`Ctrl+Alt+C`) ou passe en **mode fenêtré**. |
 | **Le script ne redimensionne pas la fenêtre.** | Aucune fenêtre n'est verrouillée. | Appuie sur **`Ctrl+Alt+L`** pour verrouiller une fenêtre. |
 | **Erreur "Admin requis".** | `ClipCursor` nécessite des **droits administrateur**. | **Exécute le script en tant qu'administrateur** (clic droit → Exécuter en tant qu'administrateur). |
 | **Le jeu me kick ou plante quand j'active le script.** | Certains anti-cheat (ex: **EAC, BattlEye**) détectent `ClipCursor` comme une intrusion. | Désactive le **confinement** (`Ctrl+Alt+C`) ou utilise le script **uniquement en mode fenêtré**. |
 | **La bordure et le confinement ne fonctionnent pas ensemble.** | Problème résolu dans cette version : les deux modes sont **100% compatibles**. | Vérifie que tu as bien la **dernière version** du script. Si le problème persiste, redémarre le script. |
 | **La fenêtre n'est pas centrée correctement.** | Le script utilise les coordonnées de l'écran principal. | Vérifie que ton **écran principal** est bien configuré dans Windows (Paramètres → Système → Affichage). |

---

---
---

## 🔧 **📌 Personnalisation du Script**

---

### 🔹 **Changer les Raccourcis Clavier**
Pour modifier les raccourcis, édite les variables en **haut du script** :
```ahk
; Exemple pour changer le raccourci de la bordure en "Ctrl+Alt+X"
raccourciBasculerBarre := "^!x"  ; (au lieu de "^!b")
