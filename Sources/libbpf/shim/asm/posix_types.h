#if __has_include_next(<asm/posix_types.h>)
#include_next <asm/posix_types.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/posix_types.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/posix_types.h"
#endif
#endif
