#if __has_include_next(<linux/version.h>)
#include_next <linux/version.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/version.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/version.h"
#else
#include "../../kernel-headers/generic/include/linux/version.h"
#endif
#endif
