#pragma once

#include <stdio.h>
#include <stdlib.h>

#ifdef NDEBUG
#define LOG_DEBUG(FMT, ...) (void)0
#else
#define LOG_DEBUG(FMT, ...) fprintf(stderr, "[D:%s:%d] " FMT "\n", __FILE__, __LINE__ __VA_OPT__(,) __VA_ARGS__)
#endif
#define LOG_ERROR(FMT, ...) fprintf(stderr, "[E:%s:%d] " FMT "\n", __FILE__, __LINE__ __VA_OPT__(,) __VA_ARGS__)
