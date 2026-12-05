#if __has_include_next(<asm-generic/int-ll64.h>)
#include_next <asm-generic/int-ll64.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/int-ll64.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/int-ll64.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/int-ll64.h"
#endif
#endif
