#ifndef OVERSEAS_INCLUDE_OVERSEAS_EXPORT_H
#define OVERSEAS_INCLUDE_OVERSEAS_EXPORT_H

#if defined(_WIN32) && defined(OVERSEAS_SHARED_LIBRARY)
#if defined(OVERSEAS_BUILDING_LIBRARY)
#define OVERSEAS_API __declspec(dllexport)
#else
#define OVERSEAS_API __declspec(dllimport)
#endif
#elif defined(__GNUC__) && defined(OVERSEAS_SHARED_LIBRARY)
#define OVERSEAS_API __attribute__((visibility("default")))
#else
#define OVERSEAS_API
#endif

#endif
