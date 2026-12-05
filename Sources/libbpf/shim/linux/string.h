#if __has_include_next(<linux/string.h>)
#include_next <linux/string.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/string.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/string.h"
#else
#include "../../kernel-headers/generic/include/linux/string.h"
#endif
#endif
