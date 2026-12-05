#if __has_include_next(<linux/neighbour.h>)
#include_next <linux/neighbour.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/neighbour.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/neighbour.h"
#else
#include "../../kernel-headers/generic/include/linux/neighbour.h"
#endif
#endif
