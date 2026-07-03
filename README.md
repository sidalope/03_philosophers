*This project has been created as part of the 42 curriculum by abisiani.*

# Philosophers

## Description

A multithreaded simulation of the classic Dining Philosophers problem. Philosophers sit at a round table with a bowl of spaghetti, alternating between eating, thinking, and sleeping. Each philosopher needs two forks to eat, but there's only one fork between each pair.

**Goal:** Implement thread synchronization using mutexes to prevent deadlocks and data races while ensuring no philosopher starves.

## Instructions

### Compilation

```bash
cd philo
make
```

### Usage

```bash
./philo <num_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [<num_times_each_must_eat>]
```

| Argument | Description |
|----------|-------------|
| `num_philosophers` | Number of philosophers and forks |
| `time_to_die` | Milliseconds before starvation |
| `time_to_eat` | Milliseconds spent eating |
| `time_to_sleep` | Milliseconds spent sleeping |
| `num_times_each_must_eat` | Optional: the simulation stops once every philosopher has eaten at least this many times |

### Example

```bash
./philo 5 800 200 200      # 5 philosophers, should run indefinitely
./philo 5 800 200 200 7    # Stops after each eats 7 times
```

## Resources

- [Wikipedia: Dining Philosophers](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Gary Explains - Dining Philosophers (Video)](https://www.youtube.com/watch?v=NbwbQQB7xNQ)
- [LLNL POSIX Threads](https://hpc-tutorials.llnl.gov/posix/) - Comprehensive, practical
- [pthread man pages](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [Mutex vs Semaphore Explained](https://blog.feabhas.com/2009/09/mutex-vs-semaphore/)
- [Jacob Sorber - Semaphores (Video)](https://www.youtube.com/watch?v=ukM_zzrIeXs)
- [What is a Race Condition?](https://www.baeldung.com/cs/race-conditions)
- [gettimeofday man page](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [gettimeofday example use](https://stackoverflow.com/questions/5362577/c-gettimeofday-for-computing-time)
- [usleep man page](https://man7.org/linux/man-pages/man3/usleep.3.html)

### AI Usage
- Initial research
- In learner mode:
	- Initial discussion and brainstorming
	- Maintaining a working todo list
	- Generating a readme template and maintaining the working copy
	- Final edge case bug scans
	- Batch edge case test execution
