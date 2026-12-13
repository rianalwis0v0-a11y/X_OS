#ifndef TITAN_SYSCALL_MEMORY_H
#define TITAN_SYSCALL_MEMORY_H


void* sys_alloc(unsigned long size);

void sys_free(void* ptr);


#endif
