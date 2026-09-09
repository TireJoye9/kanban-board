# KanBan Board CLI

![C Version](https://img.shields.io/badge/C-99-blue.svg)
![Build](https://img.shields.io/badge/build-passing-brightgreen.svg)
![License](https://img.shields.io/badge/license-educational-lightgrey.svg)

---

## Quick Start

```bash
git clone https://csgitlab.ucd.ie/assignment3group/assignment3xiujuntire.git
cd assignment3xiujuntire
gcc -o kanban main.c task.c kanban.c -Wall -Wextra -Werror
./kanban
```

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Usage](#usage)
- [Installation](#installation)
- [Project Structure](#project-structure)
- [Contributing](#contributing)
- [License](#license)

---

## Overview

KanBan Board CLI is a command-line task management application written in C. It implements a digital KanBan board with three workflow stages: **To Do**, **In Progress**, and **Done**. The application demonstrates low-level systems programming concepts including dynamic memory allocation, linked lists, and manual resource management.

---

## Features

- **Command-line interface**: Fast and scriptable task management
- **Three workflow stages**: To Do, In Progress, and Done
- **Task operations**: Add, update, delete, and move tasks between stages
- **Data structures**: Linked lists with dynamic memory allocation
- **Memory management**: Manual allocation and cleanup with no memory leaks
- **Real-time updates**: Immediate reflection of task changes

---

## Usage

### Commands

| Command | Description |
|---------|-------------|
| `add "title" "description"` | Create a new task in To Do |
| `list` | View all tasks by stage |
| `move [id] [stage]` | Move task to To Do, In Progress, or Done |
| `update [id]` | Edit task title or description |
| `delete [id]` | Remove a task |
| `quit` | Exit and free memory |

### Example Session

```bash
./kanban

add "Write README" "Create documentation"
Task added to To Do.

move 1 "In Progress"
Task 1 moved to In Progress.

move 1 "Done"
Task 1 completed.

list
To Do: (empty)
In Progress: (empty)
Done: [1] Write README – Create documentation

quit
Memory freed. Goodbye.
```

---

## Installation

### Prerequisites

- C compiler (gcc or clang)
- Make (optional)

### Build Instructions

```bash
# Clone repository
git clone https://csgitlab.ucd.ie/assignment3group/assignment3xiujuntire.git
cd assignment3xiujuntire

# Compile
gcc -o kanban main.c task.c kanban.c -Wall -Wextra -Werror

# Run
./kanban
```

No external libraries or dependencies are required.

---

## Project Structure

```
assignment3xiujuntire/
├── main.c          # Entry point and CLI loop
├── task.c          # Task operations (create, delete, update)
├── task.h          # Task data structure definitions
├── kanban.c        # Stage management and board logic
└── kanban.h        # Board structure and function prototypes
```

---

## Support

- **Issue Tracker**: [GitLab Issues](https://csgitlab.ucd.ie/assignment3group/assignment3xiujuntire/-/issues)
- **Contact**: Via UCD email or GitLab messaging

---

## Roadmap

Future improvements may include:

- Persistent storage (save/load from file)
- Task deadlines and priorities
- Color-coded terminal output
- Undo/redo functionality

---

## Authors

- **Xiujun**
- **Tire**


*Last Updated: September 2026*
