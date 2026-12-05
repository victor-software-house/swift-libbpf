#if __has_include_next(<linux/if_ether.h>)
#include_next <linux/if_ether.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/if_ether.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/if_ether.h"
#else
#include "../../kernel-headers/generic/include/linux/if_ether.h"
#endif
#endif
