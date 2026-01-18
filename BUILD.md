# Build & Run Instructions

## 🔹 Prerequisites

- C++ compiler (g++)
- Raylib installed and configured
- Basic command-line knowledge

---

## 🛠 Compile (Windows – MinGW)

```bash
g++ src/02_dda_line.cpp -o dda_line -lraylib -lopengl32 -lgdi32 -lwinmm
````

Run:

```bash
./dda_line
```

---

## 🐧 Linux / macOS

```bash
g++ src/02_dda_line.cpp -o dda_line -lraylib
./dda_line
```

---

## 🔁 Compile Any Practical

Replace the filename:

```bash
g++ src/<file_name>.cpp -o output -lraylib
```

---

## ❗ Notes

* Only **one program** should be compiled at a time
* Each file contains its own `main()` function
* Window closes when **ESC** is pressed

````
