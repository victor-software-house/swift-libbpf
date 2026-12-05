#if __has_include_next(<asm-generic/bitsperlong.h>)
#include_next <asm-generic/bitsperlong.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/bitsperlong.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/bitsperlong.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/bitsperlong.h"
#endif
#endif
