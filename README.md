*This project has been created as part of the 42 curriculum by febraga-.*

## Description

Codexion is a multithreaded simulation of a shared coding workspace. Several coders compete for a limited set of USB dongles in order to compile, debug, and refactor their code without burning out.

The goal is to coordinate access to shared resources safely and fairly. Each coder must acquire two dongles before compiling, then release them and continue through the rest of the workflow. The simulation ends either when a coder burns out or when every coder completes the required number of compilations.

## Instructions

### Compilation

Build the project with:

```bash
make
```

### Execution

Run the program with the mandatory arguments below:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

The `scheduler` argument must be either `fifo` or `edf`.

Example:

```bash
./codexion 5 800 200 200 200 3 50 fifo
```

### Memory Check

You can verify memory handling with Valgrind:

```bash
valgrind --leak-check=full ./codexion <args>
```

## Blocking Cases Handled

- Deadlock prevention: dongles are always requested in a deterministic order based on their IDs, which avoids circular wait.
- Starvation prevention: the custom heap supports fair arbitration through `fifo` and `edf` scheduling policies.
- Cooldown handling: each dongle stores its last release time and cannot be reused until the cooldown period has elapsed.
- Precise burnout detection: a dedicated monitor thread checks coder deadlines continuously and reports burnout with minimal delay.
- Log serialization: a dedicated print mutex ensures that status messages never interleave on the same line.
- Memory management: all allocated memory is released through a centralized cleanup routine, including coder arrays, dongles, heaps, mutexes, and condition variables.

## Thread Synchronization Mechanisms

- `pthread_mutex_t` protects shared state such as dongle availability, simulation status, and printed output.
- `pthread_cond_t` coordinates the waiting queue for each dongle so coders can sleep efficiently until they are allowed to proceed.
- The monitor thread reads shared timestamps under synchronization to detect burnout consistently.
- The coder threads update their own state while holding the appropriate locks, which prevents race conditions when multiple coders request the same dongle.

Example of how synchronization is used:

- A coder locks a dongle, inserts itself into the heap, and waits on the condition variable if it is not the current priority owner.
- When a dongle is released, the condition variable wakes the waiting coders so the heap can be checked again.
- The monitor thread can stop the full simulation by changing the shared running flag under lock.

## Resources

- [POSIX Threads overview](https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutex_lock.html)
- [gettimeofday manual](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [Pthreads reference](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [POSIX condition variables](https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_cond_wait.html)
- AI was used to help draft and structure this README, summarize synchronization concepts, and translate project notes into clear English. The code and final technical choices were reviewed manually.