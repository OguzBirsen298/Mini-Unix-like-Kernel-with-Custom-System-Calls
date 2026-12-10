// System call numbers
#define SYS_fork   1
#define SYS_exit   2
#define SYS_wait   3
#define SYS_pipe   4
#define SYS_read   5
#define SYS_kill   6
#define SYS_exec   7
#define SYS_fstat  8
#define SYS_chdir  9
#define SYS_dup    10
#define SYS_getpid 11
#define SYS_sbrk   12
#define SYS_pause  13
#define SYS_uptime 14
#define SYS_open   15
#define SYS_write  16
#define SYS_mknod  17
#define SYS_unlink 18
#define SYS_link   19
#define SYS_mkdir  20
#define SYS_close  21
#define SYS_sync   22

//Newly added system calls

#define SYS_getdate 23
//Returns the current process states in the system
#define SYS_cps 24
//Interpose system call to block specific system calls for the current process
#define SYS_interpose 25
//Shutdown system call to shutdown the system
#define SYS_shutdown 26
//"Returns the current system information (free memory and number of processes)"
#define SYS_sysinfo 27
//Signal alarm system call to set an alarm for the current process
#define SYS_sigalarm 28
//Returns from the signal handler and restores the previous state of the process
#define SYS_sigreturn 29
//Gets the current working directory of the calling process
#define SYS_getcwd 30
//Lseek system call to change the file offset of the open file descriptor
#define SYS_lseek 31
//Reboot system call to reboot the system
#define SYS_reboot 32
//Returns the process ID of the parent of the calling process
#define SYS_getppid 33
//Copies the name of the calling process into a user buffer
#define SYS_getprocname 34
//Changes the name of the calling process
#define SYS_setprocname 35
//Returns the memory size of the calling process in bytes
#define SYS_getmemsize 36
//Returns the number of open file descriptors of the calling process
#define SYS_countfds 37
//Returns the number of child processes of the calling process
#define SYS_getchildren 38
//Gives up the CPU voluntarily so another process can run
#define SYS_yield 39
//Returns the ID of the CPU the calling process is running on
#define SYS_getcpuid 40
//Duplicates a file descriptor onto a specific descriptor number
#define SYS_dup2 41
//Returns a pseudo-random non-negative number
#define SYS_getrandom 42
//Sets the scheduling priority of a process and returns the old one
#define SYS_setpriority 43
//Returns the scheduling priority of a process
#define SYS_getpriority 44



