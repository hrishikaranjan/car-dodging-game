# Car Dodging Game

A 2D car dodging game developed using C++ and SFML 2.6.2.

## Technologies Used
- C++
- SFML 2.6.2
- Microsoft Visual C++ (MSVC)

## Project Structure
- Main.cpp – Main game entry point
- Car.cpp / Car.h – Car functionality
- PlayerCar.cpp / PlayerCar.h – Player car
- EnemyCar.cpp / EnemyCar.h – Enemy car
- Assets/ – Game assets
- Screenshots/ – Game screenshots
- DS-DIGI.TTF – Game font

## Build Instructions (Windows)

Open x64 Developer PowerShell in the project directory and run:

```powershell
cl /EHsc /std:c++17 /I"D:\SFML\include" /Fe:CarGame.exe Main.cpp Car.cpp PlayerCar.cpp EnemyCar.cpp /link /LIBPATH:"D:\SFML\lib" sfml-graphics.lib sfml-window.lib sfml-system.lib
Get-ChildItem README.md
