#if __has_include_next(<asm-generic/hugetlb_encode.h>)
#include_next <asm-generic/hugetlb_encode.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/hugetlb_encode.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/hugetlb_encode.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/hugetlb_encode.h"
#endif
#endif
