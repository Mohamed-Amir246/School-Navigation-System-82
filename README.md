[ReadMe.md](https://github.com/user-attachments/files/36148317/ReadMe.md)
# Campus Navigation Explorer

Final project for **CS212 – Data Structures** (Fall 2026–2027).  
**Group:** 82 | **Practical Section:** 7204 (G1)

### Team Members
- Mohamed Amir Mohamed Taha Atalh (200076381)
- Taha Ali Taha Abdulaziz Abdelsalam (200080954)
- Youssef Khaled Ibrahim Elsayed Hussein (200068557)
- Ali Mostafa Ali Mohamed Ali Mahgob (200077106)
- Ali Wessam Ali Masoud Abdelmagid Qotb (200078195)

---

### 1. Project Setup
No external libraries or dependencies are needed. The project is written in standard C++ (`main.cpp`) with manual implementations for the BST, Singly Linked List, Array Stack, and Array Queue.

- **Using an IDE (Visual Studio / Code::Blocks):** Create a new C++ Console Project, add `main.cpp` to the source files, and build the project.
- **Using GCC / MinGW:** Make sure `g++` is installed and open the terminal inside the project folder.

### 2. How to Compile
If you are compiling from the terminal/command prompt, run:
```bash
g++ main.cpp -o campus
```

### 3. How to Run
- **From IDE:** Click **Run** (or press `F5` in Visual Studio / `F9` in Code::Blocks).
- **From Windows Command Prompt:** Type `campus.exe` and press Enter (or double-click the generated `campus.exe` file).
- **From Linux / macOS Terminal:** Type `./campus` and press Enter.

### 4. How to Use the Application
Once the program runs, it automatically loads 5 starter campus buildings (`20: SS`, `10: Main Gate`, `30: Central Library`, `25: PH`, `40: MC`) and 6 one-way roads so you can test the features right away.

Use the console menu by entering a number from `0` to `11`:
- **1:** Add a new building (unique ID and name) to the BST.
- **2:** Search for a building by ID and view its outgoing roads.
- **3:** Update an existing building's name.
- **4:** Delete a building (also removes incoming roads to it from all other buildings).
- **5:** Add a one-way road between two buildings.
- **6:** Remove an existing one-way road.
- **7:** Sort a building's outgoing roads in ascending order (Selection Sort).
- **8:** Display all buildings sorted by ID (Inorder Traversal).
- **9:** Display the BST structure (Preorder Traversal).
- **10:** Run Depth-First Search (DFS) from a starting building using the manual Stack.
- **11:** Run Breadth-First Search (BFS) from a starting building using the manual Queue.
- **0:** Exit the program.
