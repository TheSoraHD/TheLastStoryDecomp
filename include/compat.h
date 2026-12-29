/**
 * Compatability macros for language parsers such as Clangd and Intellisense
 */

#ifndef COMPAT_H
#define COMPAT_H

/******************************************************************************
 *
 * Detect language parsers
 *
 ******************************************************************************/

// Detect Visual Studio Intellisense
#if defined(__INTELLISENSE__)
#define COMPAT_INTELLISENSE
#endif

// Detect Clangd
#if defined(__clang__)
#define COMPAT_CLANGD
#endif

// Define macro to test for ANY language parser
#if defined(COMPAT_INTELLISENSE) || defined(COMPAT_CLANGD)
#define COMPAT_ANY
#endif

/******************************************************************************
 *
 * Common parser fixes
 *
 ******************************************************************************/

#if defined(COMPAT_ANY)

// Hide assembly keywords
#define register
#define asm

// Hide inline assembly
#define ASM(...)
#define ASM_VOLATILE(...)

// Hide attributes
#define __attribute__(...)
#define __declspec(...)

// Fix decltype
#define DECLTYPE(x) __decltype(x)

// Hide memory-mapped symbols
#define DECL_ADDRESS(...)

// Hide flexible arrays
#define FLEXIBLE_ARRAY(NAME) NAME[0]

// Fix __vec2x32float__
typedef int __vec2x32float__;

#else

// Keep inline assembly
#define ASM asm
#define ASM_VOLATILE asm volatile

// decltype
#define DECLTYPE(x) __decltype__(x)

// Place a symbol at a specific address
#define DECL_ADDRESS(addr) : addr

// Allow flexible arrays
#define FLEXIBLE_ARRAY(NAME) NAME[]

#endif

/******************************************************************************
 *
 * Intellisense fixes
 *
 ******************************************************************************/

#if defined(COMPAT_INTELLISENSE)

// Redirect compiler intrinsics
#define __alloca(...)
#define __memclr(...)

#endif

/******************************************************************************
 *
 * Clangd fixes
 *
 ******************************************************************************/

#if defined(COMPAT_CLANGD)

// Redirect compiler intrinsics
#define __alloca __builtin_alloca
#define __memclr(var, size) __builtin_memset((var), 0, size)
#define offsetof __builtin_offsetof

// Fix variadic argument macros
// TODO(kiwi) gotta be a less intrusive way
#undef va_start
#define va_start(...)
#undef va_arg
#define va_arg(v, t) t()

#endif

/******************************************************************************
 *
 * PowerPC compiler intrinsics
 *
 ******************************************************************************/

#if defined(COMPAT_CLANGD)

// PowerPC intrinsics written in C. clang does not only parse the source, it also builds it for other machines, so each
// one gives the value of the instruction: a 0 here would compile without a warning and give a wrong result (the AES of
// NETAES.c rotates with __rlwinm). Bits are numbered as in the PowerPC manuals (0 is the most significant).
static __inline__ unsigned int compat_rotl(unsigned int x, unsigned int n) {
    n &= 31;
    return n ? (x << n) | (x >> (32 - n)) : x;
}
static __inline__ unsigned int compat_mask(unsigned int mb, unsigned int me) {
    unsigned int from = 0xFFFFFFFFu >> (mb & 31);
    unsigned int to = 0xFFFFFFFFu << (31 - (me & 31));
    return (mb & 31) <= (me & 31) ? from & to : from | to;
}
static __inline__ unsigned int compat_lwbrx(const void* base, int offset) {
    const unsigned char* p = (const unsigned char*)base + offset;
    return p[0] | (unsigned int)p[1] << 8 | (unsigned int)p[2] << 16 | (unsigned int)p[3] << 24;
}
static __inline__ unsigned int compat_lhbrx(const void* base, int offset) {
    const unsigned char* p = (const unsigned char*)base + offset;
    return p[0] | (unsigned int)p[1] << 8;
}
static __inline__ void compat_sthbrx(unsigned int x, void* base, int offset) {
    unsigned char* p = (unsigned char*)base + offset;
    p[0] = (unsigned char)x;
    p[1] = (unsigned char)(x >> 8);
}
static __inline__ void compat_stwbrx(unsigned int x, void* base, int offset) {
    compat_sthbrx(x, base, offset);
    compat_sthbrx(x >> 16, base, offset + 2);
}

#define __rlwinm(x, n, mb, me) (compat_rotl((x), (n)) & compat_mask((mb), (me)))
#define __rlwnm(x, n, mb, me) (compat_rotl((x), (n)) & compat_mask((mb), (me)))
#define __rlwimi(to, x, n, mb, me)                                             \
    (((to) & ~compat_mask((mb), (me))) |                                       \
     (compat_rotl((x), (n)) & compat_mask((mb), (me))))
#define __cntlzw(x) ((x) ? __builtin_clz((unsigned int)(x)) : 32)
#define __abs(x) __builtin_abs(x)
#define __labs(x) __builtin_labs(x)
#define __divw(a, b) ((int)(a) / (int)(b))
#define __divwu(a, b) ((unsigned int)(a) / (unsigned int)(b))
#define __mulhw(a, b) ((int)(((long long)(int)(a) * (int)(b)) >> 32))
#define __mulhwu(a, b)                                                         \
    ((unsigned int)(((unsigned long long)(unsigned int)(a) * (unsigned int)(b)) >> 32))
#define __lhbrx(p, offset) compat_lhbrx((p), (offset))
#define __lwbrx(p, offset) compat_lwbrx((p), (offset))
#define __sthbrx(x, p, offset) compat_sthbrx((x), (p), (offset))
#define __stwbrx(x, p, offset) compat_stwbrx((x), (p), (offset))
#define __strcpy(to, from) __builtin_strcpy((to), (from))

#define __fabs(x) __builtin_fabs(x)
#define __fabsf(x) __builtin_fabsf(x)
#define __fnabs(x) (-__builtin_fabs(x))
#define __fnabsf(x) (-__builtin_fabsf(x))
#define __fmadd(a, c, b) __builtin_fma((a), (c), (b))
#define __fmadds(a, c, b) __builtin_fmaf((a), (c), (b))
#define __fmsub(a, c, b) __builtin_fma((a), (c), -(b))
#define __fmsubs(a, c, b) __builtin_fmaf((a), (c), -(b))
#define __fnmadd(a, c, b) (-__builtin_fma((a), (c), (b)))
#define __fnmadds(a, c, b) (-__builtin_fmaf((a), (c), (b)))
#define __fnmsub(a, c, b) (-__builtin_fma((a), (c), -(b)))
#define __fnmsubs(a, c, b) (-__builtin_fmaf((a), (c), -(b)))
#define __fsel(a, c, b) ((a) >= 0.0 ? (c) : (b))
// Exact values: the hardware gives an estimate of a few bits, which the callers refine
#define __fres(x) (1.0f / (float)(x))
#define __frsqrte(x) (1.0 / __builtin_sqrt(x))

// Cache and ordering: nothing to do outside of the console, except dcbz, which clears its line of 32 bytes
#define __dcbf(...)
#define __dcbst(...)
#define __dcbt(...)
#define __dcbtst(...)
#define __dcbz(p, offset)                                                      \
    ((void)__builtin_memset((void*)(((__UINTPTR_TYPE__)(p) + (offset)) & ~(__UINTPTR_TYPE__)31), 0, 32))
#define __eieio(...)
#define __isync(...)
#define __sync(...)

// The FPSCR has no equivalent: using these two outside of MWCC is an error
#define __mffs(...) compat_no_equivalent_of_mffs
#define __setflm(...) compat_no_equivalent_of_setflm

#elif defined(COMPAT_INTELLISENSE)

// Hide PowerPC intrinsics (Intellisense only parses the source; it never runs it)
#define __abs(...) 0
#define __cntlzw(...) 0
#define __dcbf(...)
#define __dcbst(...)
#define __dcbt(...)
#define __dcbtst(...)
#define __dcbz(...)
#define __divw(...) 0
#define __divwu(...) 0
#define __eieio(...)
#define __fabs(...) 0
#define __fabsf(...) 0
#define __fmadd(...) 0
#define __fmadds(...) 0
#define __fmsub(...) 0
#define __fmsubs(...) 0
#define __fnabs(...) 0
#define __fnabsf(...) 0
#define __fnmadd(...) 0
#define __fnmadds(...) 0
#define __fnmsub(...) 0
#define __fnmsubs(...) 0
#define __fres(...) 0
#define __frsqrte(...) 0
#define __fsel(...) 0
#define __isync(...)
#define __labs(...) 0
#define __lhbrx(...) 0
#define __lwbrx(...) 0
#define __mffs(...) 0
#define __mulhw(...) 0
#define __mulhwu(...) 0
#define __rlwimi(...) 0
#define __rlwinm(...) 0
#define __rlwnm(...) 0
#define __setflm(...)
#define __sthbrx(...)
#define __strcpy(...)
#define __stwbrx(...)
#define __sync(...)

#endif

#endif
