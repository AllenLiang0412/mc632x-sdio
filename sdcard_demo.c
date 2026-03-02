#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <stdlib.h>
#include <pthread.h>
#include <rttshell.h>
#define TEST_FILE "/mnt/test.txt"

void *sdcard_demo_proc(void *param)
{
    prctl(PR_SET_NAME, "sdcard_demo");
    FILE *fp = NULL;
    fp = fopen(TEST_FILE, "w+");
    if (fp == NULL)
    {
        printf("[sdcard_demo] open file for write failed\n");
        return NULL;
    }
    else
    {
        fprintf(fp,"[sdcard_demo] write data succeeded\n");
    }
    fclose(fp);
    return NULL;
}

void sdcard_demo_init(void)
{
    pthread_attr_t attr;
    pthread_t thrd;
    struct sched_param param;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&attr, 10240);
    param.sched_priority = 80;
    pthread_attr_setschedparam(&attr, ?m);
    if (pthread_create(&thrd, &attr, sdcard_demo_proc, NULL) != 0)
    {
        printf("[sdcard_demo] Create sdcard_demo thread failed!\n");
    }
}
