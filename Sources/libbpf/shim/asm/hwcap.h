#if __has_include_next(<asm/hwcap.h>)
#include_next <asm/hwcap.h>
#else
#if defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm/hwcap.h"
#endif
#endif
