/* Flat memory map for the trace emulator: 32 MiB at address 0. */
ENTRY(_start)
SECTIONS
{
  . = 0x1000;
  .text : { *(.text.start) *(.text .text.*) }
  .rodata : { *(.rodata .rodata.* .srodata .srodata.*) }
  . = ALIGN(16);
  .data : { __global_pointer$ = . + 0x800; *(.sdata .sdata.*) *(.data .data.*) }
  . = ALIGN(16);
  __bss_start = .;
  .bss : { *(.sbss .sbss.*) *(.bss .bss.*) *(COMMON) }
  . = ALIGN(16);
  __bss_end = .;
  __heap_start = .;
  __heap_end = 0x01E00000;
  __stack_top = 0x01FFFFF0;
  /DISCARD/ : { *(.comment) *(.riscv.attributes) }
}
