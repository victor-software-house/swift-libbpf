#if __has_include_next(<asm/bitsperlong.h>)
#include_next <asm/bitsperlong.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/bitsperlong.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/bitsperlong.h"
#endif
#endif
