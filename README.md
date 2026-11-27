# Railway Passenger Record Management System

A simple Railway Passenger Record Management System written in **C**.

This project helps manage passenger bookings using a linked list and a circular queue. It is designed as a beginner-friendly project to practice data structures and basic C programming.

## Features

- Add a passenger
- Display confirmed passengers
- Search for a passenger using their ID
- Cancel a passenger's booking
- Display the waiting list
- Sort passenger records
- Add passengers to the waiting list when all seats are booked
- Give a cancelled seat to the first passenger in the waiting list

## Data Structures Used

### 1. Linked List

The linked list stores passengers who have confirmed bookings.

Each node contains the passenger's:
- ID
- Name
- Age
- Source station
- Destination station
- Pointer to the next node

### 2. Circular Queue

The circular queue stores passengers who are waiting for a seat.

It follows **FIFO**:

**First In, First Out** — the passenger who joins the waiting list first gets the next available seat first.

## How the Program Works

1. Start the program.
2. Choose an option from the menu.
3. Enter passenger details to book a seat.
4. If seats are available, the passenger is added to the confirmed list.
5. If all seats are booked, the passenger is added to the waiting list.
6. If a confirmed passenger cancels and someone is waiting, the first waiting passenger gets the seat.
7. Choose Exit to close the program.

## Requirements

- A C compiler, such as GCC
- A code editor or terminal

## How to Compile and Run

Save the source code as `main.c`.

### Using GCC

```bash
gcc main.c -o railway
```

Run the program:

**Windows:**

```bash
railway.exe
```

**Linux / macOS:**

```bash
./railway
```

## Menu Options

The program provides these menu options:

1. Add Passenger
2. Display Passengers
3. Search Passenger
4. Cancel Passenger
5. Display Waiting Queue
6. Sort Passengers
7. Exit

## Example

If all seats are booked and a new passenger tries to book:

- The passenger is placed in the waiting list.
- When a confirmed passenger cancels, the first waiting passenger gets the available seat.

## Concepts Practiced

- C programming
- Structures (`struct`)
- Pointers
- Dynamic memory allocation (`malloc` and `free`)
- Linked list
- Circular queue
- Searching
- Sorting
- Functions and menu-driven programming

## Project Purpose

This project was created for learning and practice. It demonstrates how linked lists and queues can be used together to manage passenger records and bookings.

---

**Language:** C  
**Project:** Railway Passenger Record Management System
