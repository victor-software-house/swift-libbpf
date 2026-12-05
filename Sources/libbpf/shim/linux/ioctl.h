#if __has_include_next(<linux/ioctl.h>)
#include_next <linux/ioctl.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/ioctl.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/ioctl.h"
#else
#include "../../kernel-headers/generic/include/linux/ioctl.h"
#endif
#endif
