<div align="center">

# 🖥️ Window Scale

**Force n'importe quelle fenêtre en 16:9, 21:9 ou 32:9, sur n'importe quel écran, et garde la souris là où elle doit être.**

![Windows](https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6?logo=windows)
![C](https://img.shields.io/badge/C-Win32-A8B9CC?logo=c)
![Version](https://img.shields.io/badge/version-3.0-2ea44f)

</div>

---

## ✨ Ce que fait Window Scale

Pensé pour les **joueurs et les écrans ultra-larges** :

- 📐 **Ratio forcé** : la fenêtre verrouillée prend toute la hauteur de **son** écran au ratio choisi — 16:9, 21:9 ou 32:9 — et se centre. Sur un écran 7680×2160 : 3840×2160, 5120×2160 ou 7680×2160.
- 🧮 **Aucune dimension codée en dur** : tout est calculé d'après l'écran où se trouve la fenêtre (résolution, zone de travail, barre des tâches). Fonctionne en 1080p, 1440p, 4K, 5K2K, 32:9… et sur plusieurs écrans.
- 🪟 **Vrai fenêtré sans bordure** : la barre de titre **et** le cadre de redimensionnement invisible de Windows 10/11 disparaissent.
- 🖱️ **Protection de la barre des tâches** : la souris s'arrête au-dessus de la barre, quelle que soit sa taille ou son bord (et à 2 px du bas si elle est en masquage automatique).
- 🔒 **Confinement** : la souris reste dans le contenu du jeu.
- 🔀 **Alt+Tab libre** : la souris n'est bridée que lorsque la fenêtre verrouillée est au premier plan.
- ↩️ **Restauration complète** : en déverrouillant ou en quittant, la fenêtre retrouve son style, sa position, sa taille (et son état agrandi).
- ⚡ **Exe natif de 165 Ko** : plus besoin d'AutoHotkey.

### Raccourcis

| Raccourci | Action |
|---|---|
| `Ctrl` `Alt` `L` | verrouiller / déverrouiller la fenêtre au premier plan |
| `Ctrl` `Alt` `R` | ratio suivant (16:9 → 21:9 → 32:9) |
| `Ctrl` `Alt` `P` | activer / désactiver le maintien du ratio |
| `Ctrl` `Alt` `F` | forcer une fois le mode sans bordure au ratio courant |
| `Ctrl` `Alt` `B` | protection de la barre des tâches |
| `Ctrl` `Alt` `C` | confinement de la souris dans la fenêtre |
| `Ctrl` `Alt` `Q` | quitter et tout restaurer |

Les mêmes raccourcis que les versions AutoHotkey. La protection de la barre et le confinement s'appliquent quand une fenêtre est verrouillée et au premier plan. Si un raccourci est déjà pris par un autre programme, Window Scale le signale au démarrage.

---

## 🚀 Installation

1. Télécharge `Window-Scale-v3.0.exe` depuis la [dernière release](../../releases/latest).
2. Lance-le : il demande lui-même les droits administrateur (fenêtre UAC). Ils sont obligatoires, car Windows interdit de déplacer ou de redimensionner les fenêtres d'un jeu lancé en administrateur, et de brider la souris à sa place.
3. Une petite bulle « Window Scale lancé » confirme le démarrage. Il n'y a pas de fenêtre : tout passe par les raccourcis.

> L'exe n'est pas signé : au premier lancement, Windows SmartScreen peut afficher « Windows a protégé votre ordinateur ». Clique sur **Informations complémentaires › Exécuter quand même**, ou compile-le toi-même (ci-dessous).

### Compiler soi-même

Le code tient dans un seul fichier, `WindowScale.c` (UTF-8) :

```
MSVC  : cl /O2 /W4 /utf-8 WindowScale.c /link /SUBSYSTEM:WINDOWS
MinGW : gcc -O2 -Wall -municode -mwindows WindowScale.c -o WindowScale.exe -luser32 -lgdi32 -lshell32 -ladvapi32
```

Les ratios se modifient en haut du fichier (tableau `RATIOS`), le reste du code s'adapte.

---

## ⚙️ Comment ça marche

```mermaid
flowchart LR
    K["Raccourci clavier<br/>(RegisterHotKey)"] --> L["Fenêtre verrouillée<br/>(style + placement sauvegardés)"]
    L --> E["Écran de la fenêtre<br/>(GetMonitorInfo)"]
    E --> R["Rectangle cible<br/>hauteur écran × ratio, centré"]
    R --> G["Sans bordure + SetWindowPos"]
    H["Événements de la fenêtre<br/>(SetWinEventHook)"] --> G
    T1["Filet de sécurité 250 ms"] --> G
    T2["Minuterie 10 ms"] --> C{"fenêtre au premier plan ?"}
    C -- "non" --> F["souris libre"]
    C -- "oui" --> Z["zone = écran<br/>∩ zone de travail (barre)<br/>∩ contenu de la fenêtre (confinement)"]
    Z --> CC["ClipCursor"]
```

- **Événements plutôt que boucle** : Window Scale s'abonne aux déplacements et redimensionnements de la fenêtre verrouillée et la remet en place dès qu'elle bouge. Une vérification toutes les 250 ms sert de filet de sécurité.
- **ClipCursor réappliqué toutes les 10 ms** (le minimum réel d'une minuterie Windows), car beaucoup de jeux redéfinissent leur propre zone de curseur.
- **Pixels physiques** : le programme gère la mise à l'échelle de Windows (125 %, 150 %…) écran par écran ; les dimensions restent justes sur un écran 7680×2160 à 150 %.
- **« 21:9 » = 64:27** : c'est le format réel des écrans vendus en 21:9 (2560×1080, 5120×2160). Un 21:9 exact donnerait 5040×2160.
- **Ratio plus large que l'écran** : la fenêtre prend toute la largeur et sa hauteur est réduite (bandes en haut et en bas).

---

## 🗂️ Organisation des fichiers

```
Window-Scale/
├── WindowScale.c       v3.0 : le programme complet en C / Win32
├── Window Scale.ahk    v2.0 : la version AutoHotkey
└── README.md
```

---

## 💻 Compatibilité

| | |
|---|---|
| **Système** | Windows 10 et 11 (64 bits) |
| **Écran** | toutes résolutions, un ou plusieurs écrans, mise à l'échelle comprise |
| **Jeux** | mode fenêtré ou sans bordure ; certains anti-triche (Easy Anti-Cheat, BattlEye) bloquent `ClipCursor` |
| **Dépendances** | aucune |

### Problèmes connus

| Symptôme | Solution |
|---|---|
| « Windows a protégé votre ordinateur » au lancement | exe non signé : **Informations complémentaires › Exécuter quand même**, ou compiler soi-même |
| Un raccourci ne répond pas | il est pris par un autre programme (message au démarrage) : changer la lettre dans le tableau `HOTKEYS` et recompiler |
| Le confinement ne marche pas dans un jeu | anti-triche : désactiver le confinement (`Ctrl+Alt+C`) ou jouer en fenêtré |
| Un jeu revient en plein écran exclusif | le passer en fenêtré dans ses options, puis `Ctrl+Alt+F` |

---

## 🧭 Historique

- **v3.0** : réécriture complète en C / Win32 (exe natif, sans AutoHotkey). Dimensions calculées d'après l'écran de la fenêtre au lieu d'être codées en dur, multi-écrans, mise à l'échelle, vrai sans bordure, réaction aux événements de la fenêtre, protection de la barre des tâches basée sur la zone de travail, souris libérée lors d'un Alt+Tab, déverrouillage automatique si la fenêtre se ferme, élévation automatique, une seule instance.
- **v2.0** (AutoHotkey) : ratio 32:9, bordure et confinement de la souris (combinables), minuterie 1 ms, restauration complète des fenêtres.
- **v1.0** (AutoHotkey) : ratios 16:9 et 21:9, redimensionnement et fenêtré sans bordure.

---

<div align="center"><sub>C · API Win32 · pour les écrans ultra-larges</sub></div>
