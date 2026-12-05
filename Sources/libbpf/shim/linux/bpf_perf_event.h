#if __has_include_next(<linux/bpf_perf_event.h>)
#include_next <linux/bpf_perf_event.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/linux/bpf_perf_event.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/linux/bpf_perf_event.h"
#else
#include "../../kernel-headers/generic/include/linux/bpf_perf_event.h"
#endif
#endif
