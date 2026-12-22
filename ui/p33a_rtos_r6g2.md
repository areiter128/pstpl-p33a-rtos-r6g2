The RTOS R6G2 is a cooperative task scheduler with two preemptive priority levels. It covers the boot sequence of the device (oscillator, GPIOs, DSP engine, exception handling), the periodic execution of the application tasks and the capture of exceptions.

- **High-priority tasks** are executed in the interrupt service routine of the scheduler timer, **low-priority tasks** in the main loop.
- Each task can provide *Initialize*, *Start*, *Execute*, *Stop*, *Dispose* and *Exception* functions, all optional: a passive task without *Execute* is initialized and then called directly by other tasks. Its period and offset are multiples of the scheduler period (e.g. 100 µs). The tasks are registered in the task queue of the application (`AppTaskQueue`).
- Optional features: task queue timeout exceptions, execution time statistics, CPU load measurement and task profiling.

The RTOS R6G2 for dsPIC33A supports the dsPIC33AK devices of the MC1, MC2, MC5, MPS2 and MPS5 product groups.

- **Toolchain:** MPLAB® XC-DSC 3.30 or newer
- **Requires:** the dsPIC33A Target Device Abstraction Layer (TDAL) 2.x
- **Scheduler timer:** a timer of the device (Timer1 by default) is used exclusively as time base of the scheduler
- **Configuration:** the configuration header `os.h` is generated from the settings of the configuration page: scheduler timer and its interrupt priority, execution period, queue timeouts, queue exception events, task statistics, CPU load tracking and task profiling
- **Application tasks:** the task configuration `apps.h`/`apps.c` is generated from the task list of the configuration page. Functions of other signatures and custom calls are called by wrapper functions (one file per task); new task modules are created from templates
