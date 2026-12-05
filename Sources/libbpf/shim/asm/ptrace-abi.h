#if __has_include_next(<asm/ptrace-abi.h>)
#include_next <asm/ptrace-abi.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/ptrace-abi.h"
#endif
#endif
