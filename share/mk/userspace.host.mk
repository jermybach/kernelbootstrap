# This is a special makefile, to build and test the application on the host
# machine.
#
# Since the goal of the OS is to be POSIX compatible, all applictions should
# be capable of running on other systems, (Linux, *BSD)

userspace: userspace_preconf userspace_bin_sh

userspace_bin_sh:
	gcc bin/sh/*.c -o .obj/host/bin/sh

userspace_preconf:
	mkdir -p .obj/host/bin