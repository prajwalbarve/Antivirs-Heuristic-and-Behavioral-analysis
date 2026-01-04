# Windows Antivirus Scanner - Proof of Concept

This project is a proof-of-concept antivirus scanner for a Windows 11 environment. It is built in C using the native Win32 API for the user interface.

## Goal

The application will provide a basic GUI to allow a user to select a directory. It will then scan the files within that directory using heuristic methods to identify potentially suspicious files.

**Disclaimer:** This is an educational tool and not a real-world security solution. It should not be used for actual protection.

## Development Steps

1.  **Project Scaffolding**
    *   [x] Create `Antivirus` project directory.
    *   [x] Create `Antivirus/src` for source code.
    *   [x] Create `Readme.md` for documentation.

2.  **Environment Verification**
    *   [ ] Check for a suitable C compiler (MSVC `cl.exe` or MinGW `gcc`) on the Windows system.

3.  **GUI Implementation (Win32 API)**
    *   [ ] Write boilerplate for a basic window.
    *   [ ] Add UI controls: a "Scan Directory" button and a list to display results.

4.  **Heuristic Engine Implementation**
    *   [ ] Implement directory traversal logic.
    *   [ ] Implement static analysis rules (e.g., suspicious string detection, file entropy calculation).

5.  **Build System**
    *   [ ] Create a build script (`build.bat` or `Makefile`) to compile the source code into an executable.

6.  **Integration**
    *   [ ] Connect the GUI actions to the backend scanning logic.
    *   [ ] Display scan results in the UI.

---

## How to Build

This project is designed to be cross-compiled from a Linux environment into a Windows executable.

### 1. Prerequisite: Install Compiler

You must have the MinGW-w64 toolchain installed. On Arch Linux, you can install it by running:

```bash
sudo pacman -S mingw-w64-gcc
```

### 2. Build the Application

Once the compiler is installed, navigate to the `Antivirus` project directory in your terminal and simply run the `make` command:

```bash
make
```

This will compile all the source files and create the final executable: `antivirus.exe`. You can then copy this file to your Windows 11 VM and run it.
