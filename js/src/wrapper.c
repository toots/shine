/* Builds an encoder from plain arguments, so that JavaScript need not lay out
 * shine_config_t in memory. */

#include "shine.h"

shine_t shine_js_init(int channels, int samplerate, int mode, int bitrate,
                      int quality, int resample) {
  shine_config_t config;

  shine_set_config_mpeg_defaults(&config.mpeg);
  config.wave.channels = channels;
  config.wave.samplerate = samplerate;
  config.mpeg.mode = mode;
  config.mpeg.bitrate = bitrate;
  config.mpeg.quality = quality;

  return resample ? shine_initialise_at(&config,
                                        shine_recommended_samplerate(&config))
                  : shine_initialise(&config);
}
