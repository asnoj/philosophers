*This project has been created as part of the 42 curriculum by jcrochet.*

<div align="center">

<h1>🍝 PHILOSOPHERS</h1>

**The dining philosophers problem — threads, mutexes, and the art of not dying**

[![42 School](https://img.shields.io/badge/42-School-000000?style=flat-square&logo=42)](https://42lehavre.fr)
[![Language](https://img.shields.io/badge/Language-C-blue?style=flat-square&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Norm](https://img.shields.io/badge/Norm-v3-brightgreen?style=flat-square)](https://github.com/42School/norminette)

</div>

---

## 📖 Description

**philosophers** is a 42 School project based on Dijkstra's classic concurrency problem. `N` philosophers sit around a table, each needing two forks to eat. There is exactly one fork between each pair of neighbours — philosophers must compete for shared resources without causing deadlocks or starvation.

The simulation runs in real time using **POSIX threads** (`pthread`) and **mutexes**, with a dedicated monitor thread watching for deaths and meal completion.

---

## 🍴 The Problem

```
        [Fork]
    P1 ──────── P2
   /                \
[Fork]            [Fork]
   \                /
    P4 ──────── P3
        [Fork]
```

Each philosopher loops through three states: **thinking → eating → sleeping**. To eat, they must acquire both adjacent forks. The challenge: prevent any philosopher from starving while avoiding deadlock.

---

## 🚀 Usage

**Prerequisites:** `gcc`, `make`, `pthread` (included in glibc)

```bash
git clone https://github.com/<your-username>/philosophers.git
cd philosophers
make
```

```bash
./philo <nb_philos> <time_to_die> <time_to_eat> <time_to_sleep> [nb_meals]
```

| Argument | Description |
|---|---|
| `nb_philos` | Number of philosophers (and forks) |
| `time_to_die` | Time in ms before a philosopher dies without eating |
| `time_to_eat` | Time in ms to eat (holds both forks) |
| `time_to_sleep` | Time in ms to sleep after eating |
| `nb_meals` *(optional)* | Simulation ends when all philosophers have eaten this many times |

**Examples:**

```bash
./philo 5 800 200 200        # 5 philos, no meal limit
./philo 5 800 200 200 7      # stops after each philo eats 7 times
./philo 1 800 200 200        # single philo — always dies
./philo 4 410 200 200        # no one should die
```

---

## 🏗️ Architecture

```
philosophers/
├── philo.h              # All structs, enums, prototypes
├── main.c               # Entry point
├── parsing.c            # Argument validation and parsing
├── init.c               # Table, forks and philosophers initialization
├── dinner.c             # Thread creation, simulation loop, dinner_simulation
├── philo.c              # eat(), thinking(), solo_dinner_simulation()
├── arbitrator.c         # Monitor thread — watches for deaths and full philos
├── write.c              # Thread-safe status printing with write_mutex
├── getters_setters.c    # Mutex-wrapped get/set for bool and long values
├── synchro_utils.c      # wait_all_philosophers(), desync_philo()
├── utils.c              # gettime(), precise_usleep(), error_exit()
├── safe.c               # safe_mutex_handle(), safe_thread_handle(), safe_malloc()
└── clear.c              # Destroy all mutexes and free memory
```

**Key structs:**

```c
typedef struct s_table {
    long        philo_nbr;
    long        time_to_die;        // stored in microseconds
    long        time_to_eat;
    long        time_to_sleep;
    long        nbr_limit_meals;    // -1 if no limit
    long        start_simulation;
    bool        end_simulation;
    bool        all_threads_ready;  // synchronization barrier
    long        threads_running_nbr;
    pthread_t   monitor;
    t_mtx       table_mutex;
    t_mtx       write_mutex;
    t_fork      *forks;
    t_philo     *philos;
} t_table;
```

---

## ⚙️ Concurrency design

**Synchronization barrier** — all philosopher threads spin on `all_threads_ready` before starting. The main thread sets this flag only after launching all threads and recording `start_simulation`. This ensures every philosopher starts from the exact same timestamp, making timing comparisons accurate.

```
main thread                   philo threads
    │                              │
    ├── create all threads ──────► spin on all_threads_ready
    ├── record start_simulation    │
    └── set all_threads_ready ──► start simultaneously
```

**Monitor thread** — a dedicated `dinner_arbitrator` thread runs in parallel, checking every 500µs whether any philosopher has exceeded `time_to_die` since their last meal. On detection, it writes the death status and sets `end_simulation`, causing all threads to exit cleanly.

**Fork ordering (deadlock prevention)** — even-indexed philosophers pick up their left fork first; odd-indexed philosophers pick up their right fork first. This asymmetry breaks the circular wait condition that causes classic deadlock.

**`precise_usleep`** — instead of a single `usleep(time_to_eat)` (which overshoots), the function spins in a loop checking elapsed time with `gettimeofday`. It sleeps in halves when far from the target and in 500µs increments near the end, achieving sub-millisecond precision without burning the CPU.

**Getter/setter wrappers** — every shared variable is accessed exclusively through `get_bool`, `set_bool`, `get_long`, `set_long`, which lock and unlock the associated mutex. This eliminates the risk of forgetting a mutex on any read or write.

---

## 📊 Test cases

| Command | Expected result |
|---|---|
| `./philo 1 800 200 200` | Philosopher dies — only one fork available |
| `./philo 5 800 200 200` | No one dies — simulation runs indefinitely |
| `./philo 5 800 200 200 7` | Stops cleanly after each philo eats 7 times |
| `./philo 4 310 200 100` | No one dies |
| `./philo 4 200 205 200` | Philosopher dies |

```bash
# Check for data races
valgrind --tool=helgrind ./philo 5 800 200 200

# Check for memory leaks
valgrind --leak-check=full ./philo 5 800 200 200 5
```

---

## 📚 Resources

- [Dining philosophers problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [`pthread_create` man page](https://man7.org/linux/man-pages/man3/pthread_create.3.html)
- [`pthread_mutex_lock` man page](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
- [`gettimeofday` man page](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [Race conditions — Wikipedia](https://en.wikipedia.org/wiki/Race_condition)

**AI usage:** AI was used exclusively for README writing and formatting. All source code was written manually without AI assistance, in compliance with the 42 AI policy for foundational projects.

---

<div align="center">

Made with ☕ at [42 Le Havre](https://42lehavre.fr) — **jcrochet**

</div>
