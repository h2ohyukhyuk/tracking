#pragma once
#include <stddef.h>
#include <stdint.h>
#if defined(_WIN32) && defined(TRACKING_SHARED)
# if defined(TRACKING_BUILDING_LIBRARY)
#  define TRACKING_API __declspec(dllexport)
# else
#  define TRACKING_API __declspec(dllimport)
# endif
#else
# define TRACKING_API
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct TrackingHandle TrackingHandle;
typedef struct TrackingRect { float x, y, width, height; } TrackingRect;
/* 8-bit interleaved BGR frames; ROI coordinates are source-image pixels.
 * Instances are not thread-safe. Frames must keep the same dimensions.
 * Return: 1 success, 0 lost/not initialized, -1 invalid input/error.
 * On loss select a new ROI and initialize again. No automatic redetection.
 * The library owns its allocations and retains no caller frame pointers. */
TRACKING_API TrackingHandle* tracking_create(void);
TRACKING_API void tracking_destroy(TrackingHandle* tracker);
TRACKING_API int tracking_initialize(TrackingHandle* tracker,
    const uint8_t* bgr, int width, int height, size_t stride, TrackingRect roi);
TRACKING_API int tracking_update(TrackingHandle* tracker,
    const uint8_t* bgr, int width, int height, size_t stride,
    double elapsed_ms, TrackingRect* roi);
/* Valid until the next call on this instance; never free the returned pointer. */
TRACKING_API const char* tracking_error(const TrackingHandle* tracker);
#ifdef __cplusplus
}
#endif
