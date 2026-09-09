#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/riscv.h"

int
main(void)
{
  char *p;

  printf("===OUC===c2: vmfault test ===\n");

  // Test 1: basic lazy allocation
  printf("[1] basic lazy allocation...\n");

  p = sbrklazy(PGSIZE);

  if(p == SBRK_ERROR){
    printf("    FAIL: sbrklazy\n");
    exit(1);
  }

  // The first access should trigger a page fault.
  *p = 42;

  if(*p != 42){
    printf("    FAIL: data verification\n");
    exit(1);
  }

  printf("    PASS\n");


  // Test 2: multiple pages
  printf("[2] multiple page faults...\n");

  p = sbrklazy(3 * PGSIZE);

  if(p == SBRK_ERROR){
    printf("    FAIL: sbrklazy\n");
    exit(1);
  }

  p[0]         = 1;
  p[PGSIZE]    = 2;
  p[2*PGSIZE]  = 3;

  if(p[0] != 1 ||
     p[PGSIZE] != 2 ||
     p[2*PGSIZE] != 3){
    printf("    FAIL: data verification\n");
    exit(1);
  }

  printf("    PASS\n");


  // Test 3: cross-page access
  printf("[3] cross-page access...\n");

  p = sbrklazy(2 * PGSIZE);

  if(p == SBRK_ERROR){
    printf("    FAIL: sbrklazy\n");
    exit(1);
  }

  p[PGSIZE - 1] = 11;
  p[PGSIZE]     = 22;

  if(p[PGSIZE - 1] != 11 ||
     p[PGSIZE] != 22){
    printf("    FAIL: cross-page access\n");
    exit(1);
  }

  printf("    PASS\n");

    // Test 4: invalid page fault
  printf("[4] invalid page fault...\n");

  int pid = fork();

  if(pid < 0){
    printf("    FAIL: fork\n");
    exit(1);
  }

  if(pid == 0){
    char *q;

    // Allocate one lazy page.
    q = sbrklazy(PGSIZE);

    if(q == SBRK_ERROR){
      printf("    FAIL: sbrklazy\n");
      exit(1);
    }

    // Access one page beyond the allocated range.
    // This should cause an invalid page fault.
    q[PGSIZE] = 99;

    // If execution reaches here, the kernel
    // incorrectly accepted the invalid access.
    exit(2);
  }

  int status;
  wait(&status);

  if(status == 0){
    printf("    FAIL: invalid access was not killed\n");
    exit(1);
  }

  printf("    PASS\n");

  printf("=== c2 vmfault test finished ===\n");

  exit(0);
}