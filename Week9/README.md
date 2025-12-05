# Computer Database Management System

A simple command-line database for managing computer inventory records written in C.

---

## Table of Contents
1. [Quick Start](#quick-start)
2. [Compilation](#compilation)
3. [Programs & Examples](#programs--examples)
4. [Complete Workflow](#complete-workflow)
5. [Command Reference](#command-reference)
6. [Database Structure](#database-structure)
7. [File Locking](#file-locking)
8. [Troubleshooting](#troubleshooting)

---

## Quick Start

```bash
# Compile all programs
gcc ccadd.c -o ccadd
gcc cclist.c -o cclist
gcc ccitem.c -o ccitem
gcc ccedit.c -o ccedit
gcc ccdel.c -o ccdel
gcc ccmatch.c -o ccmatch
gcc ccyear.c -o ccyear
gcc ccstat.c -o ccstat

# Add your first computer
./ccadd -a "MacBook-Air" "Apple" "M2" "8GB" 2023 "Lightweight laptop"

# List all computers
./cclist

# Get single item with id
./ccitem [id]

# Search for computer by name, make or cpu
./ccmatch Apple  
./ccmatch Intel
./ccmatch 32GB



