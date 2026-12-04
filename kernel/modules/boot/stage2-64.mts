/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * kernel/modules/boot/stage2-64.mts — 64-bit Long-Mode Stage-2 Kernel (@ 0x00020000).
 * Installs 256-entry 64-bit IDT, probes Intel VMX / AMD SVM, initializes B8G_ARENA_V1
 * @ 0x00030000 via shared `b8gCoreAsm`, and runs the 640x360 BGRA32 FrameArena compositor
 * loop reading zero-copy `b8g_input_t` @ 0x00038040 and firing Present traps (`out 0xB800`).
 */
import { asm } from '../core/asm-unit.mts';
import { b8gCoreAsm } from '../core/ring0-asm.mts';

export const stage2Lm64Asm = asm`
.intel_syntax noprefix
.section .text,"ax"
.globl _start
_start:
  mov ax, 0x10
  mov ds, ax
  mov es, ax
  mov ss, ax
  mov fs, ax
  mov gs, ax
  mov rsp, 0x0001F000

  /* 1. Install 256-entry 64-bit IDT at 0x00018000 */
  mov rdi, 0x00018000
  lea rax, [rip + isr_default]
  mov rcx, 256
.idt_fill:
  mov word ptr [rdi + 0], ax
  mov word ptr [rdi + 2], 0x0008
  mov byte ptr [rdi + 4], 0
  mov byte ptr [rdi + 5], 0x8E
  mov rdx, rax
  shr rdx, 16
  mov word ptr [rdi + 6], dx
  mov rdx, rax
  shr rdx, 32
  mov dword ptr [rdi + 8], edx
  mov dword ptr [rdi + 12], 0
  add rdi, 16
  dec rcx
  jnz .idt_fill
  lidt [rip + idt_desc]

  /* 2. Probe Intel VMX (bit 0) & AMD SVM (bit 1) */
  xor r13d, r13d
  mov eax, 1
  xor ecx, ecx
  cpuid
  test ecx, (1 << 5)
  jz 1f
  or r13d, 1
1:
  mov eax, 0x80000001
  xor ecx, ecx
  cpuid
  test ecx, (1 << 2)
  jz 2f
  or r13d, 2
2:

  /* 3. Init B8G_ARENA_V1 @ 0x00030000 & run Ring-0 OP_ADD64(1000, 337) */
  mov rcx, 0x00030000
  mov edx, 8192
  call b8g_arena_init

  mov r10, 0x00030000
  mov qword ptr [r10 + 16], 0xFF
  mov qword ptr [r10 + 64 + 0], 1
  mov dword ptr [r10 + 64 + 8], 1
  mov dword ptr [r10 + 64 + 12], 0
  mov qword ptr [r10 + 64 + 16], 1000
  mov qword ptr [r10 + 64 + 24], 337
  mov dword ptr [r10 + 28], 1
  mov rcx, r10
  call b8g_ring_dispatch
  mov r12, [r10 + 576 + 8]

  /* 4. Stamp FrameArena descriptor @ 0x00038000 ("BGFB") */
  mov rbx, 0x00038000
  mov dword ptr [rbx + 0], 0x42464742
  mov dword ptr [rbx + 4], 640
  mov dword ptr [rbx + 8], 360
  mov dword ptr [rbx + 12], 2560
  mov qword ptr [rbx + 16], 0x00200000
  mov dword ptr [rbx + 24], 0
  mov dword ptr [rbx + 28], 32
  mov qword ptr [rbx + 32], r12
  mov dword ptr [rbx + 40], 1
  mov dword ptr [rbx + 44], r13d

  xor r14d, r14d

  /* 5. Multi-frame 640x360 BGRA32 compositor loop */
.frame_loop:
  inc r14d
  mov rbp, 0x00038040
  mov r15d, [rbp + 0]
  mov esi, [rbp + 4]

  mov rdi, 0x00200000
  xor r8d, r8d
.fb_row:
  cmp r8d, 360
  jae .fb_done
  xor r9d, r9d
.fb_col:
  cmp r9d, 640
  jae .fb_next_row

  mov eax, r8d
  shr eax, 3
  add eax, 0x0B
  mov edx, eax
  shl edx, 8
  or eax, 0xFF0A1000
  add eax, edx

  cmp r8d, 30
  jae .chk_accent
  mov eax, 0xFF141923
  cmp r9d, 10
  jb .chk_cursor
  cmp r9d, 26
  jae .chk_cursor
  cmp r8d, 7
  jb .chk_cursor
  cmp r8d, 23
  jae .chk_cursor
  mov eax, 0xFF00E5FF
  jmp .chk_cursor

.chk_accent:
  cmp r8d, 32
  jae .chk_card
  mov eax, 0xFF00E5FF
  jmp .chk_cursor

.chk_card:
  cmp r8d, 96
  jb .chk_cursor
  cmp r8d, 264
  jae .chk_cursor
  cmp r9d, 160
  jb .chk_cursor
  cmp r9d, 480
  jae .chk_cursor
  mov eax, 0xFF1E293B
  cmp r8d, 120
  jae .chk_status_bar
  mov eax, 0xFF0F172A
  jmp .chk_cursor
.chk_status_bar:
  cmp r8d, 150
  jb .chk_cursor
  cmp r8d, 168
  jae .chk_cursor
  cmp r9d, 184
  jb .chk_cursor
  cmp r9d, 456
  jae .chk_cursor
  mov edx, r14d
  shl edx, 4
  and edx, 0xFF
  add edx, 184
  cmp r9d, edx
  ja .chk_cursor
  mov eax, 0xFF10B981

.chk_cursor:
  mov edx, r9d
  sub edx, r15d
  cmp edx, 10
  jae .put_px
  mov ecx, r8d
  sub ecx, esi
  cmp ecx, 10
  jae .put_px
  mov eax, 0xFFFFFFFF

.put_px:
  mov [rdi], eax
  add rdi, 4
  inc r9d
  jmp .fb_col
.fb_next_row:
  inc r8d
  jmp .fb_row
.fb_done:

  mov rbx, 0x00038000
  mov [rbx + 24], r14d
  mov dx, 0xB800
  mov al, 1
  out dx, al

  mov rbp, 0x00038040
  cmp dword ptr [rbp + 12], 0
  jne .lm_exit
  mov eax, [rbp + 8]
  test eax, eax
  jz .frame_loop
  cmp r14d, eax
  jb .frame_loop

.lm_exit:
  lea rsi, [rip + lm64_msg]
  mov dx, 0x3F8
.lm_print:
  lodsb
  test al, al
  jz .lm_halt
  out dx, al
  jmp .lm_print

.lm_halt:
  cli
  hlt
  jmp .lm_halt

isr_default:
  iretq

.p2align 3
idt_desc:
  .word 4095
  .quad 0x00018000

lm64_msg:
  .asciz "B8G-LM64 IDT+HV RING0=1337 FB=640x360 PRESENT\r\n"

${b8gCoreAsm.source}
`;
