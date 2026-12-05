#if __has_include_next(<linux/const.h>)
#include_next <linux/const.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/const.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/const.h"
#else
#include "../../kernel-headers/generic/include/linux/const.h"
#endif
#endif
