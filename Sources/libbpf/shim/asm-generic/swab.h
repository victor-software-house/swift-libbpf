#if __has_include_next(<asm-generic/swab.h>)
#include_next <asm-generic/swab.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/swab.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/swab.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/swab.h"
#endif
#endif
