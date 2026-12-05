#if __has_include_next(<linux/genetlink.h>)
#include_next <linux/genetlink.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/genetlink.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/genetlink.h"
#else
#include "../../kernel-headers/generic/include/linux/genetlink.h"
#endif
#endif
