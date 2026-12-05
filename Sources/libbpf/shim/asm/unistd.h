#if __has_include_next(<asm/unistd.h>)
#include_next <asm/unistd.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/unistd.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/unistd.h"
#endif
#endif
