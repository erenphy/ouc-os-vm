#include "kernel/types.h"
#include "user/user.h"

int global_var = 123;

int
main(void)
{
  int local_var = 456;

  // calling vmprint() to print the current process's page table
  printf("\n===OUC===c1: vmprint() ===\n");
  if(vmprint() < 0){
    printf("vmprint failed\n");
    exit(1);
  }
  printf("\n===OUC===c1: vmprint() Done ===\n");


  printf("\n===OUC===c1: address analysis ===\n");

  printf("stack address : 0x%lx\n", (uint64)&local_var);
  uint64 vpn2 = ((uint64)&local_var >> 30) & 0x1ff;
  uint64 vpn1 = ((uint64)&local_var >> 21) & 0x1ff;
  uint64 vpn0 = ((uint64)&local_var >> 12) & 0x1ff;
  uint64 offset = ((uint64)&local_var & 0xfff);

  printf("VPN[2]       : %lu\n", vpn2);
  printf("VPN[1]       : %lu\n", vpn1);
  printf("VPN[0]       : %lu\n", vpn0);
  printf("offset       : 0x%lx\n", offset);
  printf("\n===OUC===c1: address analysis Done ===\n");
  exit(0);
}
