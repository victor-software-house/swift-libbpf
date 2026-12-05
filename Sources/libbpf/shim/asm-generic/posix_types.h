#if __has_include_next(<asm-generic/posix_types.h>)
#include_next <asm-generic/posix_types.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/posix_types.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/posix_types.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/posix_types.h"
#endif
#endif
