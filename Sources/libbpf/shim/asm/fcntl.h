#if __has_include_next(<asm/fcntl.h>)
#include_next <asm/fcntl.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/fcntl.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/fcntl.h"
#endif
#endif
