#if __has_include_next(<linux/types.h>)
#include_next <linux/types.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/types.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/types.h"
#else
#include "../../kernel-headers/generic/include/linux/types.h"
#endif
#endif
