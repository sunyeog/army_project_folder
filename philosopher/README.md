*This project has been created as part of the 42 curriculum by sunhnoh.*

# Philosophers

## Description

**Philosophers** is a simulation of the classic *dining philosophers problem*, written in C with POSIX threads and mutexes.

One or more philosophers sit at a round table with one fork between each pair of neighbours. Each philosopher repeatedly **eats, sleeps and thinks**, and needs both the left and the right fork to eat. If a philosopher does not start eating within `time_to_die` milliseconds after the start of their last meal (or the start of the simulation), they die and the simulation stops.

The goal of the project is to learn the basics of multithreading: creating and joining threads, protecting shared data with mutexes, and avoiding data races and deadlocks.

### Overview of the implementation

- **One thread per philosopher.** The main thread creates every philosopher thread, then acts as the **monitor**, and finally joins all threads.
- **One mutex per fork.** Forks are stored in an array of `pthread_mutex_t`.
- **Deadlock prevention.** Odd-numbered philosophers take their left fork first, even-numbered philosophers take their right fork first. This breaks the circular wait.
- **Death detection.** Each philosopher has its own mutex protecting `last_meal`. The monitor checks every philosopher in a loop and prints `died` as soon as `current_time - last_meal > time_to_die`.
- **Stop flag.** A shared flag (`if_end`, protected by `mutex_end`) tells every thread that the simulation is over, either because someone died or because everyone has eaten `number_of_times_each_philosopher_must_eat` times. The same mutex protects each philosopher's meal counter.
- **Output protection.** A dedicated print mutex (`mutex_prt`) makes sure messages never overlap. The "is the simulation over?" check and the `printf` happen inside the same lock, so no message is printed after `died`.
- **Fairness.** After sleeping, a philosopher thinks for a calculated amount of time before trying to take forks again, so that a philosopher who just ate does not grab the forks back before a hungrier neighbour:
  - even number of philosophers: `think = time_to_eat * 2 - (time_to_eat + time_to_sleep)`
  - odd number of philosophers: `think = time_to_eat * 3 - (time_to_eat + time_to_sleep)`
  - negative values are treated as `0`.
- **Single philosopher.** With only one fork available, the philosopher takes it, waits until the monitor declares the death, releases the fork and exits.

## Instructions

### Compilation

```sh
cd philo
make
```

The Makefile compiles with `cc -Wall -Wextra -Werror` and provides the rules `all`, `clean`, `fclean` and `re`.

### Execution

```sh
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

- All arguments must be positive integers (digits only, no sign), and `number_of_philosophers` must be at least 1.
- Times are in milliseconds.
- The last argument is optional. If it is given, the simulation stops when every philosopher has eaten at least that many times.
- With invalid arguments, the program prints nothing and exits.

### Examples

```sh
./philo 1 800 200 200       # the philosopher cannot eat and dies
./philo 5 800 200 200       # no philosopher should die
./philo 5 800 200 200 7     # stops after everyone has eaten 7 times
./philo 4 410 200 200       # no philosopher should die
./philo 4 310 200 100       # one philosopher dies
```

### Output format

```
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```

## Resources

### References
- Philosophers subject, version 13.0 (42 curriculum)
- Philosophers evaluation sheet (42 curriculum)

### Use of AI

An AI assistant (Claude) was used during this project as a tutor and a testing helper, as follows.

- **Learning concepts:** explanations of threads, mutexes, race conditions, deadlocks (Coffman conditions), and starvation/fairness.
- **Guided debugging:** the AI asked questions and pointed to the faulty lines instead of giving solutions, for example for the deadlock between forks, a missing/double `pthread_mutex_unlock`, and the single-philosopher case that never terminated.
- **Testing and verification:** running test cases, `valgrind --tool=helgrind`, `--tool=drd` and leak checks, and comparing the results with the evaluation sheet.
