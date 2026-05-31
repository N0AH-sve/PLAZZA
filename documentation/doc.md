# Plazza — Technical & Functional Documentation

## 1. Project Overview

### 1.1. Introduction
**Plazza** is a concurrent software simulation of an automated pizzeria system, developed in C++20. The primary goal of this project is to implement a highly scalable, multi-processed, and multi-threaded architecture capable of receiving customer orders, dynamically balancing the production workload, and ensuring real-time synchronization and communication between various systemic entities.

### 1.2. Core Challenges
This project acts as a practical implementation of advanced systems programming and software engineering paradigms:
* **Multiprocessing:** Isolating systemic boundaries by separating the main user interface from production units (Kitchens) using dedicated runtime processes generated via `fork`.
* **Multithreading:** Implementing a robust thread pool pattern (`std::thread`) inside each kitchen to emulate autonomous cooks executing concurrent cooking tasks.
* **Inter-Process Communication (IPC):** Ensuring reliable, message-based communication between the Reception and active Kitchens using POSIX message queues (`MessageQueue`).
* **Synchronization & Concurrency:** Designing thread-safe operations with mutexes (`std::mutex`) and condition variables (`std::condition_variable`) to prevent data corruption, race conditions, and deadlocks.

### 1.3. Global Architecture
The architecture comprises three major distinct components working asynchronously:
1. **The Reception:** The master process hosting the Command Line Interface (CLI). It parses and validates user strings (e.g., `regina XL x2; margarita S x1`), dynamically spawns new kitchens when existing ones reach full capacity, and handles top-level load balancing.
2. **The Kitchens (Kitchens):** Autonomous child processes managed by the Reception. Each kitchen holds its own ingredient inventory that replenishes at fixed intervals, hosts its individual pool of cooks, and safely self-terminates after a continuous 5-second period of total inactivity.
3. **The Cooks (Cooks):** Worker threads running within a kitchen process. They block on a task queue, safely claim required assets from the shared kitchen inventory, and simulate baking times based on pizza specific modifiers and global time multipliers.

---

# 2 User & Installation Guide

This section describes how to build, configure, and operate the Plazza pizzeria simulation engine.

---

### 2.1. Prerequisites & Environment Tooling
To compile and execute this project, your system must meet the following software requirements:
* **Operating System:** Linux (Ubuntu 20.04 LTS or newer recommended for stable POSIX Message Queue support).
* **Compiler:** A modern C++ compiler supporting **C++20** standard features (`g++ >= 10` or `clang >= 11`).
* **Build System:** `CMake` (version 3.16 or higher) or a standard UNIX system utility (`GNU Make`).

#### Compilation Steps
You can compile the project using either CMake or the provided root Makefile.

**Using CMake:**

### 2.2. Command Line Arguments Definition

The plazza binary requires exactly three parameters to initialize the simulation environment. Failing to provide these arguments or inputting invalid formats will cause the program to safely terminate with a usage error display.
```bash
$> ./plazza [time_multiplier] [cooks_per_kitchen] [regeneration_time]
```

#### Example Production Start:

````bash
$> ./plazza 2 5 2000
````
In this scenario, a Margarita pizza (normally taking 1 second to bake) will require 1 * 2 = 2 seconds to cook. Each kitchen will host 5 autonomous cooks, and the pantry stock refreshes every 2000ms.

---

# 3 Add a new kind of pizza
This section is a guide to help you to add a new pizza.

---

### Choose a name
your pizza have to be named. To do so, open the `Ipizza.hpp`, add the name in the enum `PizzaType` list, choose it an id too.

for example, I want to add the Epizza :
```c++
enum PizzaType { Regina = 1, Margarita = 2, Americana = 4, Fantasia = 8 , Epizza = 42};
```
### Choose a coefficient
Your pizza have a coefficient will be a multiplier to cook time it.
To do so, open the `Ipizza.hpp`, add the name in the enum `PizzaCoefficient`

for example, I want to add the Epizza :
```c++
enum PizzaCoefficient {
    ReginaCoefficient = 1,
    MargaritaCoefficient = 2,
    AmericanaCoefficient = 2,
    FantasiaCoefficient = 4,
    EpizzaCoefficient = 1,
};
```

### Create it !
create a C++ class in the `PizzaKind` folder (add it immidiatly in the CMakeList).

the .hpp should be liked that :

```c++
#pragma once

#include <vector>

#include "../APizza.hpp"

namespace plazza::pizza::pizzaName {

class PizzaName : public APizza {
  public:
    PizzaName();
    explicit pizzaName(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza::pizzaname
```

the .cpp should be liked that :

```c++
#include "PizzaName.hpp"

namespace plazza::pizza::pizzaname {

#include "../APizza.hpp"


PizzaName::PizzaName() {
    setPizzaType(PizzaType::pizzaName);
    setPizzaSize(S);
    setPizzaCoefficient(PizzaNameCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Steak});
}

PizzaName::PizzaName(const PizzaSize pizzaSize) {
    setPizzaType(PizzaType::pizzaname);
    setPizzaSize(pizzaSize);
    setPizzaCoefficient(pizzanameCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Steak});
}
}  // namespace plazza::pizza::americana

```

