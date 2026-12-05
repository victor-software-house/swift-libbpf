#if __has_include_next(<asm/ptrace.h>)
#include_next <asm/ptrace.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/ptrace.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/ptrace.h"
#endif
#endif
