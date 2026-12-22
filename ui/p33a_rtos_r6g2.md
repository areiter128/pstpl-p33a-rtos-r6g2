The RTOS R6G2 is a cooperative task scheduler with two preemptive priority levels. It covers the boot sequence of the device (oscillator, GPIOs, DSP engine, exception handling), the periodic execution of the application tasks and the capture of exceptions.

- **High-priority tasks** are executed in the interrupt service routine of the scheduler timer, **low-priority tasks** in the main loop.
- Each task provides an *Execute* function and optional *Initialize*, *Start*, *Stop*, *Dispose* and *Exception* functions; its period and offset are defined in scheduler ticks (e.g. 100 µs). The tasks are registered in the task queue of the application (`AppTaskQueue`).
- Optional features: task queue timeout exceptions, execution time statistics, CPU load measurement and task profiling.

The RTOS R6G2 for dsPIC33A supports the dsPIC33AK devices of the MC1, MC2, MC5, MPS2 and MPS5 product groups.

- **Toolchain:** MPLAB® XC-DSC 3.30 or newer
- **Requires:** the dsPIC33A Target Device Abstraction Layer (TDAL) 2.x
- **Scheduler timer:** a timer of the device (Timer1 by default) is used exclusively as time base of the scheduler
- **Configuration:** the configuration header `os.h` is generated from the settings of the configuration page: scheduler timer and its interrupt priority, execution period, queue timeouts, queue exception events, task statistics, CPU load tracking and task profiling
