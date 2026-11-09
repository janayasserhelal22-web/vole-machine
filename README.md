=====================================================================
 Vole Machine Simulator  -  C++ OOP + Qt GUI
 CS213 - Assignment 2 - Part 3
 Faculty of Computers and Artificial Intelligence (FCAI)
=====================================================================

Course  : CS213 - Object-Oriented Programming
Section : S37 / S38
Doctor  : Dr. Mohammad El-Ramly

Team members:
  1. Joussyana Sabry            -  20250167
  2. Jessica Sabry (Team leader) -  20250171
  3. Salma Adly                 -  20250286
  4. Jana Yasser                -  20251105


---------------------------------------------------------------------
1. WHAT IS THIS PROJECT?
---------------------------------------------------------------------
A simulator for the Vole machine (256 bytes of Memory, 16 Registers,
a CPU with PC and IR, and a Screen at address FF).

The project has two separate parts:

  * Core (folder "src")  : the machine itself (VoleMachine, CPU,
                           Memory, RegisterFile, ALU, Instruction,
                           ProgramLoader, Screen). It contains the
                           fetch / decode / execute logic.
  * GUI  (folder "GUI")  : a Qt window that shows the machine state
                           and lets the user control it with buttons.
                           The GUI contains NO Vole logic; it only
                           asks the machine for its state and calls
                           its public functions.


---------------------------------------------------------------------
2. FILES
---------------------------------------------------------------------
src/   (Core)
  *.h / *.cpp       Header and source files of all Core classes.

GUI/
  CMakeLists.txt    Build file (links Qt and the Core files).
  A2-S37S38-20250167-20250171-20250286-20251105.cpp
                    Application file with main(). It starts Qt and
                    opens the window.
  Theme.h           All colors and the Qt style sheet.
  MainWindow.h      MainWindow class declaration.
  MainWindow.cpp    MainWindow implementation (UI, buttons, drawing).

Note: The console files of the Core (the old main and Menu) are
excluded from the GUI build by CMakeLists.txt, because a program can
have only one main().


---------------------------------------------------------------------
3. REQUIREMENTS
---------------------------------------------------------------------
  * A C++17 compiler (MinGW or MSVC on Windows, GCC/Clang on Linux/Mac)
  * Qt 6 (or Qt 5) with the "Widgets" module
  * CMake 3.16 or newer
  * Qt Creator (recommended)

The Qt libraries are NOT included in this zip. Install Qt from
https://www.qt.io (Qt Online Installer) and select a Qt version with a
matching compiler kit.


---------------------------------------------------------------------
4. HOW TO BUILD AND RUN  (Qt Creator - recommended)
---------------------------------------------------------------------
  1. Unzip the project. Keep the folders "src" and "GUI" next to each
     other (the GUI build looks for the Core in ../src).
  2. Open Qt Creator.
  3. File > Open File or Project... and choose  GUI/CMakeLists.txt
  4. In "Configure Project" select a Kit that has Qt, then press
     "Configure Project".
  5. Press Ctrl+R (the green Run button). The project is built and
     the window opens.

If you add or rename any .cpp file later, run  Build > Run CMake  once.


---------------------------------------------------------------------
5. HOW TO BUILD AND RUN  (command line)
---------------------------------------------------------------------
From the folder that contains "GUI" and "src":

    cd GUI
    cmake -S . -B build
    cmake --build build

Then run the executable that is created inside the "build" folder
(VoleGUI, or VoleGUI.exe on Windows).

If CMake cannot find Qt, pass its location, for example:

    cmake -S . -B build -DCMAKE_PREFIX_PATH=<path to Qt kit>


---------------------------------------------------------------------
6. HOW TO USE THE PROGRAM
---------------------------------------------------------------------
Quick start:
  1. In the "Load a program" card choose an example (for example
     "Add 5 + 7") and press "Load example".
  2. Press "Step" (F10) to execute one instruction at a time.
  3. Watch the changed Register / Memory cell turn pink, and read the
     explanation of the instruction under "What is the machine doing?".
  4. Continue until the status becomes "Halted".
     For the Add example: R2 = 0C and the Screen shows 0C.

Buttons:
  Step (F10)        Execute one instruction.
  Run all (F5)      Execute until Halt (stops after 100000 steps to
                    avoid an infinite loop).
  Step back         Go back one step (Memory, Registers, PC, IR and
                    Screen are restored).
  Restart           Reload the same program from the beginning.
  HEX / DEC         Show all numbers in hexadecimal or decimal.
  Set PC            Change the Program Counter (even hex value,
                    below FC).
  Browse            Choose a program text file.
  Load program      Load the chosen file at the given Start address.
  Load example      Load one of the 5 built-in sample programs.

Manual editing:
  Double-click any Memory cell or any Register value, type a value
  (hex, or decimal when the DEC mode is on) and press Enter. An
  invalid value is rejected and the old value comes back.

Loading a program from a file:
  * Write a .txt file, one instruction per line, 4 hex digits each
    (example: 2005). Text after ";" is a comment.
  * Press Browse, choose the file, write the Start address (an even
    hex value from 00 to FC), then press "Load program".
  * If the file has an error, a message shows the wrong line number.

Colors:
  White        empty cell (0)
  Light blue   cell / register that contains a value
  Light pink   part of the loaded program
  Pink         changed by the last operation
  Dark blue    where the PC points (the next instruction)

Example program file (add_test.txt):
    2005   ; R0 = 05
    2107   ; R1 = 07
    5201   ; R2 = R0 + R1
    32FF   ; store R2 in FF (the Screen)
    C000   ; Halt


---------------------------------------------------------------------
7. TROUBLESHOOTING
---------------------------------------------------------------------
  * "undefined reference to vtable for MainWindow":
        make sure Q_OBJECT is in MainWindow.h and CMAKE_AUTOMOC is ON,
        then Build > Run CMake and Rebuild.
  * "multiple definition of main":
        the console main/Menu file of the Core got into the build.
        Check the list(FILTER ...) line in CMakeLists.txt.
  * F5 / F10 do not work on a Mac laptop:
        use Fn+F5 / Fn+F10 or click the buttons.
  * "cannot open source file QApplication" in VS Code:
        this is only an IntelliSense warning. Build from Qt Creator.


---------------------------------------------------------------------
8. LINKS
---------------------------------------------------------------------
  Video 1 (AI design process) : https://drive.google.com/file/d/1ySzV7M7pAOugnU0R71cTkosg6benIeUW/view?usp=drivesdk
  Video 2 (GUI explanation)   : https://drive.google.com/file/d/1AbMk-UsHRBX8BpYA6JzP8OoWoKhBjSh5/view?usp=drivesdk
  GitHub repository           : https://github.com/janayasserhelal22-web/vole-machine
