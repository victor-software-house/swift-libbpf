#if __has_include_next(<asm-generic/errno-base.h>)
#include_next <asm-generic/errno-base.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/errno-base.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/errno-base.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/errno-base.h"
#endif
#endif
