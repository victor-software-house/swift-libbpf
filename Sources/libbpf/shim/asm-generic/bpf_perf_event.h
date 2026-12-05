#if __has_include_next(<asm-generic/bpf_perf_event.h>)
#include_next <asm-generic/bpf_perf_event.h>
#else
#if defined(__x86_64__)
#include "../../kernel-headers/x86_64/include/asm-generic/bpf_perf_event.h"
#elif defined(__aarch64__)
#include "../../kernel-headers/aarch64/include/asm-generic/bpf_perf_event.h"
#else
#include "../../kernel-headers/generic/include/asm-generic/bpf_perf_event.h"
#endif
#endif
