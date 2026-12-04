/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * The "mode independent" assembler vocabulary that the ppc setjmp family is written in: the
 * doubleword-or-word "g" opcodes and a few call/branch/entry macros. Only the 32-bit mode is
 * needed here (the ppc slice is 32-bit), so the "g" opcodes are the word ones.
 */
#ifndef _PPC_MODE_INDEPENDENT_ASM_H_
#define _PPC_MODE_INDEPENDENT_ASM_H_

#if !defined(__ppc__)
#error the mode independent macros are only defined for 32-bit PowerPC
#endif

#define GPR_BYTES       4

#define lg              lwz
#define stg             stw
#define cmpgi           cmpwi
#define cmpg            cmpw
#define cmplgi          cmplwi
#define cmplg           cmplw
#define clrrgi          clrrwi

/* A global function entry point */
#define MI_ENTRY_POINT(name)    \
	.text                   @\
	.align 2                @\
	.globl name             @\
name:

/* A call or a tail branch to a function in another file or library; the linker routes it through
 * a stub when the target is not in the image. */
#define MI_CALL_EXTERNAL(name)          bl name
#define MI_BRANCH_EXTERNAL(name)        b name

#endif /* _PPC_MODE_INDEPENDENT_ASM_H_ */
