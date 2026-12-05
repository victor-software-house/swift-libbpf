#if __has_include_next(<linux/ptrace.h>)
#include_next <linux/ptrace.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/ptrace.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/ptrace.h"
#else
#include "../../kernel-headers/generic/include/linux/ptrace.h"
#endif
#endif
