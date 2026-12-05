#if __has_include_next(<asm/unistd_x32.h>)
#include_next <asm/unistd_x32.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm/unistd_x32.h"
#endif
#endif
