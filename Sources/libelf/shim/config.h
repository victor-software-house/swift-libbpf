#ifndef ELFUTILS_SWIFT_CONFIG_H
#define ELFUTILS_SWIFT_CONFIG_H

#define PACKAGE_NAME "elfutils"
#define PACKAGE_VERSION "0.191"
#define HAVE_VISIBILITY 1
#define HAVE_FALLTHROUGH 1
#define HAVE_STDATOMIC_H 1
#define HAVE_DECL_POWEROF2 1
#define HAVE_DECL_REALLOCARRAY 1
#define HAVE_DECL_STRERROR_R 1
#define USE_LOCKS 1

#if defined(__GLIBC__)
#define HAVE_ERROR_H 1
#define HAVE_DECL_MEMPCPY 1
#else
#define HAVE_ERR_H 1
#define HAVE_DECL_MEMPCPY 0
#include <assert.h>
#ifndef assert_perror
#define assert_perror(errnum) assert((errnum) == 0)
#endif
#endif

#include "eu-config.h"

#endif
