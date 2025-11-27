obj-m += hello1.o
obj-m += hello2.o

ccflags-y := -I$(PWD)/inc

KDIR ?= ~/repos/linux-stable

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
