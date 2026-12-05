#if __has_include_next(<linux/mman.h>)
#include_next <linux/mman.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/mman.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/mman.h"
#else
#include "../../kernel-headers/generic/include/linux/mman.h"
#endif
#endif
