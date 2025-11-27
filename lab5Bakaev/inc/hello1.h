#ifndef HELLO1_H
#define HELLO1_H

#include <linux/list.h>
#include <linux/ktime.h>

struct event_time {
    struct list_head list;
    ktime_t start;
    ktime_t finish;
};

void print_hello(void);

#endif
