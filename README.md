# C String Comparator & Prefix Verifier

A procedural C application designed to perform custom lexicographical comparison and recursive prefix verification between strings, complete with dynamic memory management, a custom ASCII art output renderer, and formal logic verification.

## Overview

This project was developed for the **Procedural Programming** course at the *University of Urbino Carlo Bo* (Winter Session 2024/2025). 

Instead of relying on standard library functions like `strcmp`, the program implements manual pointer-based comparison algorithms and recursive prefix evaluation. Results are outputted using a custom 5x5 matrix ASCII font.

## Key Features

* **Manual Lexicographical Comparison**: Compares two lowercase strings without using `strcmp`.
* **Recursive Prefix Checking**: Determines recursively whether string A is a prefix of string B and vice-versa.
* **Dynamic Memory Management**: Uses `realloc` and `malloc` to handle strings of arbitrary length without buffer overflow risks.
* **Input Validation**: Ensures strict adherence to lowercase character bounds (`a-z`) without spaces.
* **Custom ASCII Art Output**: Renders numerical and textual results using a 5x5 grid of asterisks (`*`).
* **Formal Verification**: Accompanied by full formal logic analysis using Hoare triples and Dijkstra's Weakest Precondition rule.

## Technologies Used

* **Language**: C (ANSI C standard)
* **Compiler**: `gcc` with strict flags (`-ansi -Wall -O`)
* **Build System**: GNU Make
* **Theory**: Dynamic Memory, Recursion, Hoare Logic Verification

## Project Structure

```text
├── confronto_tra_stringhe.c   # Main C source code
├── Makefile                   # Build and clean operations
└── relazione.pdf              # Comprehensive technical report and test suite
