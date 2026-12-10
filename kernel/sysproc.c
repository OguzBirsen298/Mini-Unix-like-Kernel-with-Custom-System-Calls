#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "date.h"
#include "sysinfo.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

//returns the current date
static int
is_leap(int year)
{
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

uint64
sys_getdate(void)
{
  uint64 addr;
  struct rtcdate d;

  argaddr(0, &addr);

  // Read Goldfish RTC: MUST read low 32 bits before high 32 bits
  volatile uint32 *rtc = (volatile uint32 *)RTC;
  uint32 low = rtc[0];
  uint32 high = rtc[1];
  uint64 ns = ((uint64)high << 32) | low;
  uint64 days = (ns / 1000000000ULL) / 86400ULL;

  // Convert days since 1970-01-01 to year/month/day (UTC)
  int year = 1970;
  while(1) {
    int diy = is_leap(year) ? 366 : 365;
    if(days >= diy) {
      days -= diy;
      year++;
    } else {
      break;
    }
  }

  int dim[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if(is_leap(year))
    dim[1] = 29;

  int month = 0;
  while(days >= dim[month]) {
    days -= dim[month];
    month++;
  }

  d.year = year;
  d.month = month + 1;
  d.day = days + 1;

  struct proc *p = myproc();
  if(copyout(p->pagetable, p->sz, addr, (char *)&d, sizeof(d)) < 0)
    return -1;

  return 0;
}
uint64
sys_cps(void)
{
  return cps();
}
uint64
sys_interpose(void)
{
  uint64 mask;
  argaddr(0, &mask);
  myproc()->interpose_mask |= mask;
  return 0;
}
uint64
sys_shutdown(void){
  *(volatile uint32 *)VIRT_TEST = 0x5555;
  return 0;
}
uint64
sys_sysinfo(void){
  uint64 addr;
  struct sysinfo info;
  struct proc *p = myproc();

  argaddr(0, &addr);

  info.freemem = kfreemem();
  info.nproc = nproc();

  if(copyout(p->pagetable, p->sz, addr, (char *)&info, sizeof(info)) < 0)
    return -1;
  return 0;
}

uint64
sys_sigalarm(void)
{
  int interval;
  uint64 handler;

  argint(0, &interval);
  argaddr(1, &handler);

  struct proc *p = myproc();
  p->alarm_interval = interval;
  p->alarm_handler = handler;
  p->alarm_ticks = 0;
  return 0;
}

uint64
sys_sigreturn(void)
{
  struct proc *p = myproc();
  *(p->trapframe) = *(p->alarm_tf);
  p->alarm_active = 0;
  return p->trapframe->a0;
}
uint64
sys_reboot(void)
{
  *(volatile uint32 *)0x100000 = 0x7777;
  return 0;
}

extern struct spinlock wait_lock;

// Returns the PID of the parent of the calling process (0 if it has none)
uint64
sys_getppid(void)
{
  struct proc *p = myproc();
  int ppid = 0;

  acquire(&wait_lock);
  if(p->parent)
    ppid = p->parent->pid;
  release(&wait_lock);
  return ppid;
}

// Copies the name of the calling process into a user buffer
uint64
sys_getprocname(void)
{
  struct proc *p = myproc();
  uint64 buf;
  int n;

  argaddr(0, &buf);
  argint(1, &n);

  int len = strlen(p->name) + 1;
  if(n < len)
    return -1;
  if(copyout(p->pagetable, p->sz, buf, p->name, len) < 0)
    return -1;
  return 0;
}

// Changes the name of the calling process (max 15 characters)
uint64
sys_setprocname(void)
{
  struct proc *p = myproc();
  char name[sizeof(p->name)];

  if(argstr(0, name, sizeof(name)) < 0)
    return -1;
  if(name[0] == 0)
    return -1;

  acquire(&p->lock);
  safestrcpy(p->name, name, sizeof(p->name));
  release(&p->lock);
  return 0;
}

// Returns the size of the calling process's user memory in bytes
uint64
sys_getmemsize(void)
{
  return myproc()->sz;
}

// Returns the number of open file descriptors of the calling process
uint64
sys_countfds(void)
{
  struct proc *p = myproc();
  int count = 0;

  for(int fd = 0; fd < NOFILE; fd++)
    if(p->ofile[fd])
      count++;
  return count;
}

extern struct proc proc[NPROC];

// Returns the number of child processes of the calling process
// (children that exited but were not waited for are counted too)
uint64
sys_getchildren(void)
{
  struct proc *me = myproc();
  struct proc *pp;
  int count = 0;

  acquire(&wait_lock);
  for(pp = proc; pp < &proc[NPROC]; pp++)
    if(pp->parent == me)
      count++;
  release(&wait_lock);
  return count;
}

// Gives up the CPU so the scheduler can run another process
uint64
sys_yield(void)
{
  yield();
  return 0;
}

// Returns the id of the CPU (hart) the calling process is running on
uint64
sys_getcpuid(void)
{
  push_off();
  int id = cpuid();
  pop_off();
  return id;
}

static struct spinlock rand_lock = { 0, "rand", 0 };
static uint64 rand_state;

// Returns a pseudo-random non-negative number (xorshift64)
uint64
sys_getrandom(void)
{
  uint64 x;

  acquire(&rand_lock);
  if(rand_state == 0)
    rand_state = r_time() | 1;
  x = rand_state;
  x ^= x << 13;
  x ^= x >> 7;
  x ^= x << 17;
  rand_state = x;
  release(&rand_lock);
  return x & 0x7fffffff;
}

// Sets the scheduling priority (0 = highest, MAXPRIO = lowest) of the
// process with the given pid (0 = calling process).
// Returns the old priority, or -1 on error.
uint64
sys_setpriority(void)
{
  int pid, prio;
  struct proc *pp;

  argint(0, &pid);
  argint(1, &prio);
  if(prio < 0 || prio > MAXPRIO)
    return -1;
  if(pid == 0)
    pid = myproc()->pid;

  for(pp = proc; pp < &proc[NPROC]; pp++) {
    acquire(&pp->lock);
    if(pp->pid == pid && pp->state != UNUSED) {
      int old = pp->priority;
      pp->priority = prio;
      pp->wait_ticks = 0;
      release(&pp->lock);
      return old;
    }
    release(&pp->lock);
  }
  return -1;
}

// Returns the scheduling priority of the process with the given pid
// (0 = calling process), or -1 if there is no such process.
uint64
sys_getpriority(void)
{
  int pid;
  struct proc *pp;

  argint(0, &pid);
  if(pid == 0)
    pid = myproc()->pid;

  for(pp = proc; pp < &proc[NPROC]; pp++) {
    acquire(&pp->lock);
    if(pp->pid == pid && pp->state != UNUSED) {
      int prio = pp->priority;
      release(&pp->lock);
      return prio;
    }
    release(&pp->lock);
  }
  return -1;
}
