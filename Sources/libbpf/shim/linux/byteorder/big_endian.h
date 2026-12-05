#if __has_include_next(<linux/byteorder/big_endian.h>)
#include_next <linux/byteorder/big_endian.h>
#else
#if defined(__x86_64__)
#include "../../../kernel-headers/x86_64/include/linux/byteorder/big_endian.h"
#elif defined(__aarch64__)
#include "../../../kernel-headers/aarch64/include/linux/byteorder/big_endian.h"
#else
#include "../../../kernel-headers/generic/include/linux/byteorder/big_endian.h"
#endif
#endif
