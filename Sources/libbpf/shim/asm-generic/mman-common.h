#if __has_include_next(<asm-generic/mman-common.h>)
#include_next <asm-generic/mman-common.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/mman-common.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/mman-common.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/mman-common.h"
#endif
#endif
