// https://www.i-programmer.info/programming/cc/13002-applying-c-deadline-scheduling.html?start=1
//

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <linux/sched.h>
#include <pthread.h>
#include <stdint.h>
#include <time.h>

#include <unistd.h>
#include <sys/syscall.h>

//IF 1 -> YES, ELSE -> SCHED_FIFO
//#define SCHED_DEAD 1 
int rt_max_prio;

//define clock
#define MY_CLK CLOCK_REALTIME
//init tv_sec and tv_nsec
static struct timespec rt_clk = {0,0};

struct sched_attr 
{
    uint32_t size;
    uint32_t sched_policy;
    uint64_t sched_flags;
    int32_t sched_nice;
    uint32_t sched_priority;
    uint64_t sched_runtime;
    uint64_t sched_deadline;
    uint64_t sched_period;
};


//sched_runtime <= sched_deadline <= sched_period


int sched_setattr(pid_t pid, const struct sched_attr *attr, unsigned int flags) 
{
    return syscall(__NR_sched_setattr, pid, attr, flags);
}

//
int sched_getattr(pid_t pid, const struct sched_attr *attr, 
                  unsigned int size, unsigned int flags) 
{
    return syscall(__NR_sched_getattr, pid, attr,size, flags);
}

void * threadA(void *p) 
{
    
#ifdef  SCHED_DEAD
    struct sched_attr attr = 
    {
        .size = sizeof (attr),
        .sched_policy = SCHED_DEADLINE,
        .sched_runtime = 10 * 1000 * 1000,
        .sched_period = 2 * 1000 * 1000 * 1000,
        .sched_deadline = 11 * 1000 * 1000
    };
#else
   struct sched_attr attr = 
    {         
        .size = sizeof (attr),
        .sched_priority = rt_max_prio,
        .sched_policy = SCHED_FIFO
    };        
#endif


    sched_setattr(0, &attr, 0);

    for (;;) 
    {
        clock_gettime(MY_CLK, &rt_clk);
        printf("Time is seconds = %ld, msec=%ld, usec=%ld, nsec=%ld\n", 
        rt_clk.tv_sec, rt_clk.tv_nsec/1000000, rt_clk.tv_nsec/1000, rt_clk.tv_nsec);
        //printf("Time is - please fill this in using POSIX clock_gettime\n");
        fflush(0);
        sched_yield();
    };
}


int main(int argc, char** argv) 
{
    //get just in case
    rt_max_prio = sched_get_priority_max(SCHED_FIFO);
    pthread_t pthreadA;
    pthread_create(&pthreadA, NULL, threadA, NULL);
    pthread_exit(0);
    return (EXIT_SUCCESS);
}
