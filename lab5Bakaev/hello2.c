#include <linux/module.h>
#include <linux/printk.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Bakaev Denis IO-32");
MODULE_DESCRIPTION("Module 2 print_hello() from hello1");

static uint count = 1;
module_param(count, uint, 0);
MODULE_PARM_DESC(count, "How many times to call print_hello()");

static int __init hello2_init(void)
{
    int i;

    if (!print_hello) {
        pr_err("hello2 print_hello not available! Load hello1 first!\n");
        return -EINVAL;
    }

    if (count == 0 || (count >= 5 && count <= 10))
        pr_warn("hello2: strange count value = %u\n", count);

    if (count > 10) {
        pr_err("hello2: count too large = %u\n", count);
        return -EINVAL;
    }

    for (i = 0; i < count; i++)
        print_hello();

    pr_info("hello2 loaded\n");
    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2 unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
