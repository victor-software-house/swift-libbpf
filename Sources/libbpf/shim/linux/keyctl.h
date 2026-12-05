#if __has_include_next(<linux/keyctl.h>)
#include_next <linux/keyctl.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/keyctl.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/keyctl.h"
#else
#include "../../kernel-headers/generic/include/linux/keyctl.h"
#endif
#endif
