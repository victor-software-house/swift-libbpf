#if __has_include_next(<asm-generic/mman.h>)
#include_next <asm-generic/mman.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/mman.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/mman.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/mman.h"
#endif
#endif
