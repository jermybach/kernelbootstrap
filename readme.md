# uPolymer - Building a cross platform POSIX compliant operating system

Because I can.

The goal is to build every single userspace tool from scratch, and to be as
minimal as possible.

## Building
See docs/building for more info.

To get started, you need atleast `make`, `nasm`, and `clang` installed.

In the base directory of upolymer, run `make kernel` to build the kernel and 
all of the kernels dependencies.  The kernel should be built as 
'upolymer.kernel' in the projects root directory.

To build the c library for userspace, run `make c`.

To build any binary tool located in /bin, or /usr/bin, run `make bin-NAME` or 
`make usr-bin-NAME`, respectively to the location of the tool.