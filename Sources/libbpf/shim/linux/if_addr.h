#if __has_include_next(<linux/if_addr.h>)
#include_next <linux/if_addr.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/if_addr.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/if_addr.h"
#else
#include "../../kernel-headers/generic/include/linux/if_addr.h"
#endif
#endif
