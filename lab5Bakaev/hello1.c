#include <linux/module.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/printk.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Bakaev Denis IO-32");
MODULE_DESCRIPTION("Module 1 print_hello()");

static LIST_HEAD(events);

void print_hello(void)
{
    struct event_time *ev = kmalloc(sizeof(*ev), GFP_KERNEL);
    if (!ev) {
        pr_err("hello1 failed\n");
        return;
    }

    ev->start  = ktime_get();
    pr_info("Hello from hello1\n");
    ev->finish = ktime_get();

    list_add_tail(&ev->list, &events);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1 loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct event_time *ev, *tmp;

    list_for_each_entry_safe(ev, tmp, &events, list) {
        s64 delta = ktime_to_ns(ktime_sub(ev->finish, ev->start));
        pr_info("hello1: time spent = %lld ns\n", delta);
        list_del(&ev->list);
        kfree(ev);
    }

    pr_info("hello1 unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
