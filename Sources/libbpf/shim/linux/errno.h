#if __has_include_next(<linux/errno.h>)
#include_next <linux/errno.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/errno.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/errno.h"
#else
#include "../../kernel-headers/generic/include/linux/errno.h"
#endif
#endif
