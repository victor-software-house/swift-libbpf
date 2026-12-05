#if __has_include_next(<linux/limits.h>)
#include_next <linux/limits.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/limits.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/limits.h"
#else
#include "../../kernel-headers/generic/include/linux/limits.h"
#endif
#endif
