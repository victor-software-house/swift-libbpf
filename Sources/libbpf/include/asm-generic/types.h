#if __has_include_next(<asm-generic/types.h>)
#include_next <asm-generic/types.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/types.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/types.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/types.h"
#endif
#endif
