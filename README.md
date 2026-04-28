KanBan Board CLI
Name
KanBan Board Clone – Command-Line Task Manager written in C.

Description
This project is a command-line KanBan board clone built entirely in C. It allows users to manage tasks through dynamic workflow stages including To Do, In Progress, and Done. Core features include adding, updating, deleting, and categorizing tasks. The program simulates real-world project tracking and iterative development workflows, making it a practical tool for understanding low-level systems programming. All task data is stored in memory using linked lists, and the application runs entirely in the terminal.

Features
Command-line interface for fast and scriptable task management. Three core workflow stages: To Do, In Progress, and Done. Ability to add, update, delete, and move tasks between stages. Task storage implemented using linked lists and dynamic memory allocation. Efficient data manipulation and real-time updates. Manual memory management with proper resource cleanup. Strengthened understanding of low-level data structures and pointers.

Visuals
The program runs entirely in the terminal. A typical session displays tasks grouped by stage, with each task showing an ID, title, description, and current status. Users navigate using simple text commands such as add, move, delete, and view. No graphical interface is required.

Installation
Clone the repository from GitLab using the following command:

git clone https://csgitlab.ucd.ie/assignment3group/assignment3xiujuntire.git

Navigate into the project directory:

cd assignment3xiujuntire

Compile the program using gcc or clang. For example:

gcc -o kanban main.c task.c kanban.c -Wall -Wextra -Werror

Run the executable:

./kanban

No external libraries or dependencies are required beyond a standard C compiler.

Usage
After launching the program, you will see a menu or command prompt. Typical commands include:

add – Create a new task with a title and description.
list – View all tasks organized by stage.
move [task_id] [stage] – Move a task to To Do, In Progress, or Done.
update [task_id] – Edit an existing task's title or description.
delete [task_id] – Remove a task from the board.
quit – Exit the program and automatically free all allocated memory.

Example workflow:

./kanban

add "Write README" "Create documentation for the project"
Task added to To Do.
move 1 "In Progress"
Task 1 moved to In Progress.
move 1 "Done"
Task 1 completed.
list
To Do: (empty)
In Progress: (empty)
Done: [1] Write README – Create documentation for the project
quit
Memory freed. Goodbye.

Support
For issues or questions, use the GitLab issue tracker for this project. You can also contact the project author directly via UCD email or GitLab messaging.

Roadmap
Future improvements may include persistent storage (saving and loading tasks from a file), support for task deadlines and priorities, color-coded terminal output for different stages, and undo/redo functionality.

Contributing
This project was developed as part of an academic assignment. Contributions are not currently open to external collaborators. However, feedback and suggestions are welcome via the GitLab issue tracker.

Authors and Acknowledgment
Author: Xiujun and  Tire.
Thank you to the teaching staff and peers who provided guidance on linked lists, dynamic memory allocation, and low-level systems programming.

License
This project is for educational purposes only. No explicit license is provided for redistribution or commercial use.

Project Status
Completed as a coursework assignment. No active development is planned, but the code is fully functional and serves as a learning resource for KanBan board implementation in C.
