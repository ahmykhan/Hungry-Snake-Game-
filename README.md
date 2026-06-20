# Hungry Python (Brain Rot Edition)

A retro-style terminal Snake game built in C++ using the native Windows API. It features multi-mode gameplay, customizable difficulty, dynamic colored graphics via the GDI library, a leveling system, and high-score tracking.

## 🚀 Features

* **Multiple Styles:**
  * **Marathon Style:** Classic infinite wrap-around survival mode.
  * **Level Style:** Progress through pre-designed maps with obstacles or choose **Immortal Reign** for procedurally increasing difficulty with randomized dynamic walls.
  * **Creative Style:** Build your own challenge! Choose the number of custom walls, drop their starting/ending coordinates, and set a custom speed.
  * **Max Rizz:** A scoreboard tracking local offline high scores for all game modes.
* **Brain-Rot Customization:** Customize your snake's color (Red, Green, Blue, Purple, Pink, L Blue, Pear) using interactive arrow-key menu navigation before diving in.
* **GDI Rendering Engine:** Uses native Windows graphics device contexts to draw shapes and ellipses directly over the console layer instead of relying on standard text characters.

---

## 🛠️ Requirements & Compilation

### Requirements
* **Operating System:** Windows (relies on `<windows.h>`, `conio.h`, and Direct-GDI rendering).
* **Compiler:** Any standard C++ compiler supporting C++11 or higher (e.g., MinGW, MSVC).

### Compilation via Command Line (MinGW/GCC)
To compile the project, use the following command in your terminal:
`g++ -O3 "L242541.cpp (2).txt" -o HungryPython.exe -luser32 -lgdi32`
*(Note the `-lgdi32` and `-luser32` flags, which are required to link the Windows layout and graphics engines.)*

---

## 🕹️ Controls

| Key | Action |
| :--- | :--- |
| `↑`  | Move Up |
| `↓`  | Move Down |
| `←`  | Move Left |
| `→`  | Move Right |
| `Enter` | Select Menu Option / Confirm |

---

## ⚠️ Important Troubleshooting

### "Help! The game runs, but the snake/food is invisible!"
If you are playing this on Windows 11, you will likely notice that the boundary, snake, and fruit do not render. This is because modern Windows installs use **Windows Terminal** as the default command host, which uses an advanced GPU-accelerated engine that blocks legacy GDI pixel manipulation (`GetDC`).

**How to fix it:**
1. Open your Windows **Settings** app.
2. Navigate to **Privacy & security** > **For developers** (or search for *Terminal* in settings).
3. Under **Default terminal application**, change the setting from *Let Windows decide* or *Windows Terminal* to **Windows Console Host** (`conhost.exe`).
4. Relaunch your compiled executable.

---

