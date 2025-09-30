---
title: "Shared Memory"
author: [JAC Hermocilla and PB Dionisio]
date: "2023"
subject: "Shared Memory"
header-left: "CMSC 125 | Operating Systems (Laboratory)"
header-center: ""
header-right: "Shared Memory"
footer-left: "Revision: \\today "
footer-center: "\\thepage"
footer-right: "\\theauthor | ICS-UPLB"
titlepage: true
...


# Shared Memory


## Learning Outcomes
At the end of this lab session, you should be able to:

1. explain how shared memory works; and
2. implement a program C that uses shared memory.


## Overview

Recall that processes have their own address space, and the operating system is strict in enforcing security and protection. This means that a process cannot just access a memory region they don’t own or is not publicly accessible. 

However there are scenarios where processes may need to communicate. Operating systems provide mechanisms for this in the form of *InterProcess Communication (IPC)* mechanisms. *Shared memory* is one such mechanism. There are other IPC mechanisms like *Sockets* and *Message Queues*.

To share data among processes using shared memory, one process need to explicitly create a shared memory area where shared variables can be placed. Another process then maps the shared memory area to its own process address space. See Figure 1.

![Sharing memory pages/segments](./figures/sharedpages.png)

## Unix System V Shared Memory

The Unix System V shared memory IPC mechanism provides a set of system calls to support the read and write of data stored in the shared memory. Aside from the Unix System V shared-memory, there are also other shared memory IPC mechanism implementations that are supported in Linux.

Steps in using a shared memory:

1. **Allocate/ create a shared memory page**
   
   `int shmget(key_t key, size_t size, int shmflg);`

   where,

    `key` is the key for the shared-memory segment,

    `size` is the size in bytes of the requested shared memory, and

    `shmflg` specifies the access permissions and creation control flags.
    
    This function returns an integer which identifies the id of the shared memory page. *Note:* You need to pass `IPC_CREAT` on the `shmflg` if you want the process to create its own segment. If `IPC_CREAT` is not passed, `shmget` will look for a page identified by the given key.

2. **Attach the shared memory page to the address space of the calling process**
   
    `void *shmat(int shmid, const void *shmaddr, int mode);`

    where,

    `shmid` is the value returned by shmget,

    `shmaddr` is the address where the process will be attached, and

    `mode` specifies how the shared segment will be used.

    This function returns a pointer for locating where the segment has been mapped. *Note:* if `NULL` is passed on `shmaddr`, the system will choose a suitable, unused address to attach the
    segment.

3. **After completion, detach the shared memory page**
    
    `int shmdt(const void* addr);`

    where,

    `addr` is the address where the shared-memory segment is mapped.

    This function returns an integer indicating the status of the detachment.

4. **Unallocate the shared memory**
    
    `int shmctl(int shmid, int cmd, struct shmid_ds *buf);`

    where,

    `shmid` is the shared mem id,

    `cmd` is the command that must be executed (in this case, `IPC_RMID`), and
    
    `buf` is the segment data structure (`NULL).


## Example

In the `examples` folder, build the given C sources.

```console
$ gcc -o server.elf server.c
$ gcc -o client.elf client.c
```

Run `server.elf` first on one terminal then `client.elf` on another terminal. 

Figure 2 shows `server.elf` and `client.elf` running with an active shared memory page. 

![Server and client sharing a 4K page using shared memory.](./figures/shmem-before.png)


Figure 3 shows the address space of the process after the clean up.


![Address space after cleanup.](./figures/shmem-after.png)


## Linux commands useful for Shared Memory

```Bash
# Show info about currently active shared memory pages
$ cat /proc/sysvipc/shm

# More user friendly shared mem info
$ ipcs -m  
$ ipcs -m -c -p 

#Show address space/memory map of process
$ cat /proc/`pidof server.elf`/maps
$ pmap `pidof server.elf`

#to remove a shared memory page using the key
$ ipcrm -M 0xC0FFEE

```

## References
[1] Silberschatz, A., Galvin, P. B., & Gagne, G. (n.d.). Virtual Memory. In Operating System Concepts (9th ed., pp. 397-461). John Wiley & Sons, Inc.


## Acknowledgment

This material builds on top of the contributions by former CMSC 125 instructors: Joman Encinas, Chris Templado, Betel de Robles, Zenith Arnejo, Berna Pelaez 


## License

This document is licensed under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)
