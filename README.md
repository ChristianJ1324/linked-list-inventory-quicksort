# Doubly-Linked List Inventory & QuickSort System

A C++ console-based inventory management system backed by a custom **doubly linked list** and **Lomuto QuickSort**, with persistent `.txt` file serialization.

## Features
- **Custom Doubly Linked List:** Supports insertion at head, tail, or arbitrary index, deletion, and traversal.
- **Multi-Field QuickSort:** Sorts inventory items ascending or descending by **Name**, **Type**, **Price**, or **Quantity** using a Lomuto partition scheme adapted for doubly linked nodes.
- **File I/O:** Loads and saves inventory records to plain-text files.
- **Interactive Console Menu:** Input-validated menu for managing and sorting items.

## Architecture
- `Item` — Data model (name, type, price, quantity)
- `Node` — Doubly linked list node (`prev` / `next` pointers)
- `InventoryList` — Linked list operations and QuickSort implementation
- `InventoryFile` — Text file parsing and serialization
- `InventoryMenu` — Console UI and input handling

## Building & Running
Open `Sorting_System.sln` in **Visual Studio** (C++ / MSVC) and build & run (`F5` or `Ctrl+F5`).
