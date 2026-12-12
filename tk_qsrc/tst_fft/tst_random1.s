.section .text

__text_start:

main:
  ADD          R1, RQ0, R7
  ADD          R3, RQ0, R6
  ADD          R2, -16, R2
  MOV.Q        R7, (R2, 8)
  MOV.Q        R6, (R2, 0)
  MOV.Q        __global_ptr, RQ5
  ADD          RQ5, RQ0, R3
  ADD          R2, -352, R2
// tst_random1.c:11   {
  BSR          SATD

.L00C000F8:
  ADD          R2, 352, R2
  MOV.Q        (R2, 8), RQ1
  MOV.Q        (R2, 0), RQ6
  ADD          R2, 16, R2
  ADD          RQ6, RQ0, R3
  JSR          RQ1, 0, R0
  MOV.Q        (R2, 360), RQ6
  MOV.Q        RQ6, (RQ4, 64)
  MOV.Q        RQ10, (R2, 360)
  BSR          .L00C000F8, R0

SATD:
// tst_random1.c:2   int SATD (void) {
  ADD          RD0, RQ0, RD13
// tst_random1.c:4   for (dd=d[k=0]; k<16; dd=d[++k]) {
  ADD          RD0, RQ0, RD12
  MOV          d, RQ11
  MOV.L        (RQ11, 0), RD10

.L00800000:
  MOV          16, RD11
  BRGE.L       RD11, RD12, .L00800002
  BRGE.L       R0, RD10, .L00800003
  RSUBS.L      RD10, 0, RQ11
  ADD          RQ11, RQ0, RQ17
  BSR          .L00800004, R0

.L00800003:
  ADD          RD10, RQ0, RQ17

.L00800004:
  ADDS.L       RD13, RQ17, RD13
  ADDS.L       RD12, 1, RD12
  MOV          d, RQ16
  MOV.L        (RQ16, RD12), RD10
  BSR          .L00800000, R0

.L00800002:
// tst_random1.c:6   }
  ADDS.L       RD13, RQ0, RD10

.L00C000F9:
  JSR          R1, 0, R0
  MOV.Q        (R2, 312), RQ6
  MOV.Q        RQ6, (RQ4, 64)
  MOV.Q        RQ10, (R2, 312)
  BSR          .L00C000F9, R0
  .balign 8

__start_init:
  ADD          R2, -8, R2
  ADD          R1, RQ0, R1
  MOV.Q        R1, (R2, 0)
  MOV.Q        (R2, 0), R1
  ADD          R2, 8, R2
  JSR          R1, 0, R0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0
  ADD          RQ0, RQ0, RQ0

__text_end:
  .balign 16
.section .strtab

__strtab_start:

__strtab_end:
.section .rodata

__rodata_start:

__rodata_end:
.section .utext

__utext_start:

__utext_end:
.section .udata

__udata_start:

__udata_end:
.section .data

__data_start:

__global_ptr:
  .qword __global_ptr

__data_end:
.section .bss

__bss_start:

d:
  .resb 64
  .comm 64

_end:

__bss_end:
.section .pdata
  .dword 0x00000000
  .dword 0x00002214
  .dword 0x00000000
  .dword 0x00002800
