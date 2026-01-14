# AgendaDeEventos

**AgendaDeEventos** is a C-based application designed for managing personal and professional schedules. Developed as a university project on **Algorithms and Data Structures**, the program utilizes **Abstract Data Types (ADT)** to organize events, managing dates, times, and associated locations (rooms).

## Features

* **Event Management:** Create, remove, and update events with specific dates, durations, and types.
* **Room Management:** Handle room allocation ensuring events have designated locations.
* **Conflict Detection:** Logic to prevent overlapping events in the same time slot or room.
* **Data Sorting:** Includes sorting algorithms to organize events chronologically or by other criteria.
* **Persistence:** Load and save agenda data to ensure information is retained between sessions.

## Operations

**Event Operations:**

* **Add Event:** Schedule a new event with a description, date, time, and assigned room.
* **Remove Event:** Cancel an event and free up the associated time and room resources.
* **Update Event:** Modify details of an existing event.
* **List Events:** Display all scheduled events, potentially filtered by date or type.

**Data Structure Operations:**

* **Linked List Management:** Uses dynamic linked lists to store a variable number of events efficiently.
* **Sorting:** Sorts the list of events to present them in an intuitive order for the user.
* **File I/O:** Reads and writes event data to files for persistent storage.

## Technologies

* C Programming Language
* Abstract Data Types (ADT)
* Dynamic Linked Lists
* File I/O (Binary/Text persistence)
* Sorting Algorithms

## Installation

**Clone the repository:**
```bash
git clone [https://github.com/joaomartinscode/AgendaDeEventos.git](https://github.com/joaomartinscode/AgendaDeEventos.git)
