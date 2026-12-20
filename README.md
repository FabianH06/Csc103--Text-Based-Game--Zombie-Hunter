# Zombie Hunter

You wake up inside an abandoned hospital during a zombie apocalypse and must find a way to escape. Explore rooms, collect supplies, fight zombies, and make decisions to survive. 


## How to Run

Make sure you have Git, CMake, and a C++ compiler installed. Open the project folder containing `CMakeLists.txt` in VS Code. 

### Windows

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\main.exe
```
### GitHub Codespaces 

```bash
cmake -S . -B build
cmake --build build
./build/main
```

In Codespaces, open the forwarded desktop port (6080) to view the game.

## Controls

| Control | Action |
| --- | --- |
| Arrow keys | Navigate menu options |
| Enter | Select an option |
| Mouse click | Select an option |
| Esc | Return to the main menu |

## Objective

Explore the hospital, find the items required to repair the emergency radio, and unlock the main exit. Rescue a survivor or collect patient records to discover different ending variations.

## Technologies Used

- C++17
- raylib
- CMake


