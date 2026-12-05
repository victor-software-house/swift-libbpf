#if __has_include_next(<asm/processor-flags.h>)
#include_next <asm/processor-flags.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/processor-flags.h"
#endif
#endif
