#if __has_include_next(<asm/sve_context.h>)
#include_next <asm/sve_context.h>
#else
#if defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/sve_context.h"
#endif
#endif
