*This project has been created as part of the 42 curriculum by recan.*

# philosophers

## Description

The philosophers project is a concurrent systems programming exercise that aims to replicate the classical Dining Philosophers problem using multithreading and synchronization primitives in C.

The goal is to simulate a given number of philosophers sitting at a round table, cycling through eating, sleeping, and thinking without experiencing system deadlocks or data races.

This project strengthens your understanding of:

- UNIX threads (pthread_t)
- Mutual exclusion locks (pthread_mutex_t)
- Shared memory management
- Race condition mitigation
- Asynchronous resource allocation
- Operating system scheduling and latency
- Microsecond timing resolution
- Modular concurrent design

The program simulates the following life cycle behavior:

Philosopher (Thinking) -> Takes Forks -> Philosopher (Eating) -> Drops Forks -> Philosopher (Sleeping)

## Mandatory Part

### Program Behavior

The program must behave like:

./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

Equivalent to an isolated multi-threaded simulation matching these arguments.

### Example

./philo 5 800 200 200

Simulation equivalent:

- 5 philosophers sit at a table, surviving indefinitely because their eating cycle comfortably fits within their 800ms death window.

## Bonus Part

### Process Isolation & Multiplexing
The bonus version shifts from a multi-threaded architecture to a robust multi-process design:
`./philo_bonus number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]`

- **True Isolation:** Each philosopher runs inside their own dedicated process using `fork()`. They do not share a memory address space.
- **Immediate Termination:** The parent process coordinates the lifecycle. As soon as any philosopher process or its internal monitor thread detects a death, it prints the status and notifies the system. The parent process then instantly broadcasts a `SIGKILL` signal to all remaining child processes to halt the simulation without overlap.

### Global Resource Counting (POSIX Semaphores)
Instead of individual, tightly-coupled mutex pairs, synchronization is managed globally through named POSIX semaphores (`sem_t`):
- **The Fork Pool:** All available forks are stored in a single, globally accessible counting semaphore (`/philo_forks`). Philosophers lock and unlock forks via `sem_wait()` and `sem_post()`.
- **Global Logging Lock:** A binary semaphore (`/philo_print`) ensures state transitions are logged sequentially without terminal output interleaving or post-death logs.
- **Resource Cleanup:** Upon simulation teardown, `sem_close()` and `sem_unlink()` are strictly invoked by the parent process to return all allocated semaphores back to the OS kernel.

## Allowed Functions

memset

printf

malloc

free

write

usleep

gettimeofday

pthread_create

pthread_detach

pthread_join

pthread_mutex_init

pthread_mutex_destroy

pthread_mutex_lock

pthread_mutex_unlock

(For Bonus: fork, kill, exit, waitpid, sem_open, sem_close, sem_post, sem_wait, sem_unlink)

## Compilation

To compile the mandatory part:

make

To compile the bonus part (multi-process & semaphores):

make bonus

This produces executables:

philo

philo_bonus (for bonus)

## Usage

Mandatory (Multi-threaded):

./philo 5 800 200 200

Bonus (Multi-process with Semaphores):

./philo_bonus 5 800 200 200 7

## Implementation Overview

### 1. Mutex Management

- One mutex is created per physical fork on the table.
- A central print lock is utilized to prevent log output overlapping.
- Independent state locks protect access to shared variables.
- All created mutexes are systematically destroyed upon program exit.

### 2. Thread Handling

- pthread_create is used to launch an independent execution routine for each philosopher.
- Each philosopher thread loops continuously through states until a death condition occurs.
- pthread_join ensures the parent process waits cleanly for threads to conclude.
- Program safely terminates as soon as a death event is triggered.

### 3. Timing and Delays

- Core intervals use microsecond evaluation metrics.
- gettimeofday is utilized to compute highly accurate elapsed timestamps.
- Custom wrapping structures around usleep prevent OS scheduler drift.
- Starvation thresholds are continuously verified down to millisecond precision.

### 4. Synchronization Logic

- Each philosopher accesses their left and right fork concurrently.
- No thread reads or updates values while another thread executes a mutation.
- Locks are only kept shut for the minimum duration required to read/write states.
- System scales smoothly without increasing lock contention bottlenecks.

**Deadlock Prevention**

- Asymmetric resource acquisition safely ensures that circular wait locks are impossible.
- Even-numbered threads acquire their right fork before their left fork.
- Odd-numbered threads acquire their left fork before their right fork.

### 5. Monitoring Logic

- A separate, asynchronous background monitor routinely checks all thread states.
- Checks if current_time - last_meal_time has exceeded the designated time_to_die.
- Tracks global consumption arrays to verify if meal goals have been fulfilled.
- Instantly toggles a shared atomic shutdown flag upon identifying any fatal condition.

### 6. State Tracing
State transitions are logged clearly with relative timestamps:

Timestamp_in_ms X has taken a fork

Timestamp_in_ms X is eating

Timestamp_in_ms X is sleeping

Timestamp_in_ms X is thinking

Timestamp_in_ms X died

**Output restrictions**

- Output messages are strictly sequential.
- No messages can be displayed once a death status is logged.

## Error Handling

The program properly handles:

- Invalid or unparseable input arguments.
- Out-of-bounds or negative constraints.
- System initialization and allocation issues.
- Thread or mutex registration failures.

The program accurately mimics strict system constraints:

- Error inputs: Displays clear descriptions and terminates with exit code 1.
- Immediate Death: Exits correctly at time_to_die under extreme resource configurations.
- Success: Clean, zero-leak exit when target meal quotas are completely cleared.

## Memory Management

- All heap allocations are successfully released.
- Threads are fully synchronized or joined before teardown occurs.
- No memory leaks occur during normal or error-aborted operations.
- Checked and confirmed clean via Valgrind / LeakSanitizer.

The program remains stable even under:

- Large volumes of active threads (e.g., 200 philosophers).
- Long execution timeframes.
- High-stress starvation parameters.

## Design Choices

- Highly modular architecture split into discrete modules (init.c, simulation.c, utils.c).
- Pure, Norm-compliant functions keeping logic brief and human-readable.
- Centralized tracking through a unified reference struct to avoid parameter bloat.
- Isolated monitoring patterns separating computational execution from health checking.

## Why this project matters

philosophers is a foundational project that:

- Introduces real-world concurrent system architecture.
- Establishes vital background knowledge for complex server construction.
- Demystifies asynchronous execution and race condition diagnostics.
- Teaches precision handling of volatile shared application states.

## Resources

- philosophers subject (42 curriculum)
- man pthread_create
- man pthread_mutex_lock
- man gettimeofday
- POSIX Thread Programming documentation

## AI Usage Disclosure

AI assistance was used only for:
- Structuring and formatting this README
- Improving overall grammar, documentation clarity, and readability

AI was not used to implement or debug the philosophers logic.
