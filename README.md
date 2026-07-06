# 🪟 Window-Ratio-Lock
**Outil AutoHotkey pour verrouiller et ajuster les fenêtres en 16:9 ou 21:9**

[![AutoHotkey](https://img.shields.io/badge/AutoHotkey-v1.1%2B-green)](https://www.autohotkey.com/)
[![Windows](https://img.shields.io/badge/Windows-10%2F11-blue)](https://www.microsoft.com/windows)
[![Licence](https://img.shields.io/badge/Licence-MIT-green)](https://github.com/Flavien-Audinet/Window-Ratio-Lock/blob/main/LICENCE)

---
## 📌 **Description**
Outil **léger et puissant** pour :
✅ Verrouiller une fenêtre active (taille/position fixe)
✅ Changer de ratio en un clic (16:9 ↔ 21:9)
✅ Forcer le mode fenêtré (désactive le plein écran)
✅ Raccourcis clavier personnalisables

**Idéal pour** : Écrans ultra-wide (21:9, 32:9), jeux, streaming.

---
## 🎯 **Fonctionnalités**
| Raccourci        | Action                                |
|------------------|---------------------------------------|
| `Ctrl + Alt + P` | Activer/Désactiver le script          |
| `Ctrl + Alt + R` | Changer de ratio (16:9 ↔ 21:9)        |
| `Ctrl + Alt + L` | Verrouiller/Déverrouiller une fenêtre |
| `Ctrl + Alt + F` | Forcer le mode fenêtré                |
| `Ctrl + Alt + Q` | Quitter le script                     |

**Dimensions prédéfinies** :
- **16:9** : 3840x2160 (X=1920)
- **21:9** : 5120x2160 (X=1280)

---
## 📥 **Installation**
1. Téléchargez [AutoHotkey v1.1+](https://www.autohotkey.com/)
2. Clonez ce dépôt :
   ```bash
   git clone https://github.com/Flavien-Audinet/Window-Ratio-Lock.git# Window-Ratio-Lock
Outil AutoHotkey pour verrouiller et ajuster automatiquement les fenêtres en 16:9 ou 21:9.
Idéal pour les écrans ultra-wide (21:9 ou 32:9) pour contrôler précisément la taille et la position de leurs fenêtres.

Fonctionnalités :
Verrouillage de fenêtre :
   - Verrouille une fenêtre active pour qu’elle reste toujours à la même taille et position.
   - Utile pour éviter les redimensionnements accidentels (ex : jeux, logiciels de streaming).

Changement de ratio en un clic :
   - Passe de **16:9 (Full HD)** à **21:9 (Ultra-Wide)** et vice versa.
   - Dimensions prédéfinies :
     - **16:9** : 3840x2160 (positionnée à X=1920).
     - **21:9** : 5120x2160 (positionnée à X=1280).

Mode fenêtré forcé :
   - Force une fenêtre verrouillée à **rester en mode fenêtré** (désactive le plein écran).

Raccourcis clavier personnalisables :
   Raccourci          | Action                          |
 |--------------------|---------------------------------|
 | `Ctrl + Alt + P`    | Activer/Désactiver le script    |
 | `Ctrl + Alt + R`    | Changer de ratio (16:9 ↔ 21:9)  |
 | `Ctrl + Alt + L`    | Verrouiller/Déverrouiller une fenêtre |
 | `Ctrl + Alt + F`    | Forcer le mode fenêtré         |
 | `Ctrl + Alt + Q`    | Quitter le script               |

Notifications visuelles :
   - Affichage d’un **ToolTip** (info-bulle) pour confirmer les actions (ex : "Ratio changé: 21:9").

Technologies & Prérequis
- Langage : [AutoHotkey v1.1+](https://www.autohotkey.com/) *(script léger, sans installation lourde)*.
- Compatibilité : Windows 10/11.
- Matériel : Écran 21:9 ou 32:9 recommandé (mais fonctionnel sur tout écran).
