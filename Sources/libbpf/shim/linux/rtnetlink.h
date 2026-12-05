#if __has_include_next(<linux/rtnetlink.h>)
#include_next <linux/rtnetlink.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/rtnetlink.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/rtnetlink.h"
#else
#include "../../kernel-headers/generic/include/linux/rtnetlink.h"
#endif
#endif
