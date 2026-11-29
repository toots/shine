/* The shine 3.x names, deprecated, for code written against 3.x; new code
 * includes shine.h.
 *
 * Each name is a macro for its replacement, warning at each use under GCC and
 * clang, so `bitr` and `emph` rename every identifier spelled that way and the
 * 3.x enum tags (`enum modes`, `enum emph`, ...) are not provided. */

#ifndef LAYER3_H
#define LAYER3_H

#include "shine.h"

#if defined(__clang__) || defined(__GNUC__)
#define SHINE_3X_WARN(message) _Pragma(#message)
#else
#define SHINE_3X_WARN(message)
#endif

/* clang-format off */
#define STEREO       SHINE_3X_WARN(GCC warning "STEREO is deprecated: use SHINE_STEREO") SHINE_STEREO
#define JOINT_STEREO SHINE_3X_WARN(GCC warning "JOINT_STEREO is deprecated: use SHINE_JOINT_STEREO") SHINE_JOINT_STEREO
#define DUAL_CHANNEL SHINE_3X_WARN(GCC warning "DUAL_CHANNEL is deprecated: use SHINE_DUAL_CHANNEL") SHINE_DUAL_CHANNEL
#define MONO         SHINE_3X_WARN(GCC warning "MONO is deprecated: use SHINE_MONO") SHINE_MONO

#define NONE    SHINE_3X_WARN(GCC warning "NONE is deprecated: use SHINE_EMPHASIS_NONE") SHINE_EMPHASIS_NONE
#define MU50_15 SHINE_3X_WARN(GCC warning "MU50_15 is deprecated: use SHINE_EMPHASIS_50_15") SHINE_EMPHASIS_50_15
#define CITT    SHINE_3X_WARN(GCC warning "CITT is deprecated: use SHINE_EMPHASIS_CCITT") SHINE_EMPHASIS_CCITT

#define MPEG_I  SHINE_3X_WARN(GCC warning "MPEG_I is deprecated: use SHINE_MPEG_I") SHINE_MPEG_I
#define MPEG_II SHINE_3X_WARN(GCC warning "MPEG_II is deprecated: use SHINE_MPEG_II") SHINE_MPEG_II
#define MPEG_25 SHINE_3X_WARN(GCC warning "MPEG_25 is deprecated: use SHINE_MPEG_25") SHINE_MPEG_25

#define PCM_MONO   SHINE_3X_WARN(GCC warning "PCM_MONO is deprecated: use 1") 1
#define PCM_STEREO SHINE_3X_WARN(GCC warning "PCM_STEREO is deprecated: use 2") 2
#define LAYER_III  SHINE_3X_WARN(GCC warning "LAYER_III is deprecated: Layer III is the only layer") 1

#define bitr SHINE_3X_WARN(GCC warning "bitr is deprecated: use bitrate") bitrate
#define emph SHINE_3X_WARN(GCC warning "emph is deprecated: use emphasis") emphasis
/* clang-format on */

#endif
