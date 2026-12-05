#if __has_include_next(<linux/socket.h>)
#include_next <linux/socket.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/socket.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/socket.h"
#else
#include "../../kernel-headers/generic/include/linux/socket.h"
#endif
#endif
