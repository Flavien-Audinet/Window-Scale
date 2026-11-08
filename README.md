<div align="center">

# 🖥️ Window Scale

**Force n'importe quelle fenêtre en 16:9, 21:9 ou 32:9 sur un écran 4K, et garde la souris là où elle doit être.**

![Windows](https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6?logo=windows)
![AutoHotkey](https://img.shields.io/badge/AutoHotkey-v1.1-334455?logo=autohotkey)
![Version](https://img.shields.io/badge/version-2.0-2ea44f)

</div>

---

## ✨ Ce que fait Window Scale

Pensé pour les **joueurs et les écrans ultra-larges** :

- 📐 **Ratio forcé** : la fenêtre verrouillée est redimensionnée et centrée en **2160 px de haut** au ratio choisi — 16:9 (3840×2160), 21:9 (5120×2160) ou 32:9 (7680×2160).
- 🪟 **Fenêtré sans bordure** : transforme une fenêtre classique en plein écran « borderless ».
- 🖱️ **Bordure de 40 px** : la souris ne peut plus descendre sur la barre des tâches (fini les clics accidentels en jeu).
- 🔒 **Confinement** : la souris reste dans la fenêtre du jeu, même sur plusieurs écrans.
- ↩️ **Restauration complète** : à la sortie, chaque fenêtre retrouve son style, sa position et sa taille d'origine.

### Raccourcis

| Raccourci | Action |
|---|---|
| `Ctrl` `Alt` `L` | verrouiller / déverrouiller la fenêtre sous le curseur |
| `Ctrl` `Alt` `R` | ratio suivant (16:9 → 21:9 → 32:9) |
| `Ctrl` `Alt` `P` | activer / désactiver le redimensionnement automatique |
| `Ctrl` `Alt` `F` | forcer le mode fenêtré sans bordure |
| `Ctrl` `Alt` `B` | bordure de 40 px en bas de l'écran |
| `Ctrl` `Alt` `C` | confinement de la souris dans la fenêtre |
| `Ctrl` `Alt` `Q` | quitter et tout restaurer |

---

## 🚀 Installation

1. Installe **[AutoHotkey v1.1](https://www.autohotkey.com/download/)** (la v2 n'est pas compatible avec ce script).
2. Télécharge `Window-Scale-v2.0.ahk` depuis la [dernière release](../../releases/latest) (ou `Window Scale.ahk` dans le dépôt).
3. **Clic droit › Exécuter en tant qu'administrateur** — obligatoire : Windows réserve le confinement du curseur (`ClipCursor`) aux programmes élevés quand le jeu l'est.

Les raccourcis se changent en haut du script :
```ahk
raccourciBasculerBarre := "^!x"   ; Ctrl+Alt+X au lieu de Ctrl+Alt+B
```

---

## ⚙️ Comment ça marche

```mermaid
flowchart LR
    K["Raccourci clavier"] --> L["Fenêtre verrouillée<br/>(style, position et taille sauvegardés)"]
    L --> R["Redimensionnement<br/>ratio × 2160 px, centré"]
    L --> B["Style sans bordure<br/>(WinSet Style)"]
    T["Minuterie 1 ms"] --> C{"modes actifs ?"}
    C -- "bordure" --> RB["rectangle = écran − 40 px en bas"]
    C -- "confinement" --> RF["rectangle = fenêtre"]
    C -- "les deux" --> RI["intersection des deux"]
    RB & RF & RI --> CC["ClipCursor (API Win32)"]
```

La minuterie réapplique `ClipCursor` toutes les millisecondes, car beaucoup de jeux réinitialisent la zone du curseur en permanence. Cette méthode est plus stable que de déplacer la souris (`MouseMove`), qui provoque des saccades.

---

## 🗂️ Organisation des fichiers

```
Window-Scale/
├── Window Scale.ahk   le script complet (configuration en tête de fichier)
└── README.md
```

---

## 💻 Compatibilité

| | |
|---|---|
| **Système** | Windows 10 et 11 |
| **AutoHotkey** | v1.1 (pas la v2) |
| **Écran** | conçu pour du 2160 px de haut (4K, 5K2K, 32:9 « dual 4K ») |
| **Jeux** | mode fenêtré ou sans bordure ; certains anti-triche (Easy Anti-Cheat, BattlEye) bloquent `ClipCursor` |

### Problèmes connus

| Symptôme | Solution |
|---|---|
| La souris sort de la fenêtre après un changement de mode | réappuyer sur `Ctrl+Alt+B` ou `Ctrl+Alt+C` |
| Le confinement ne marche pas dans un jeu | anti-triche : désactiver le confinement ou jouer en fenêtré |
| La fenêtre n'est pas centrée | vérifier l'écran principal dans Paramètres › Système › Affichage |

---

## 🧭 Historique et suite

- **v2.0** : ratio 32:9, bordure et confinement de la souris (combinables), minuterie 1 ms, restauration complète des fenêtres.
- **v1.0** : ratios 16:9 et 21:9, redimensionnement et fenêtré sans bordure.
- [ ] Prochaine étape : choix de la hauteur cible (1440 p, 1080 p) et du moniteur.

---

<div align="center"><sub>AutoHotkey · API Win32 · pour les écrans ultra-larges</sub></div>
