/* Code written against shine 3.x, through layer3.h, still compiles and
 * encodes; the 3.x names keep their 3.x values. */

#include "layer3.h"

#include <stdio.h>

static int check_values(void) {
  static const struct {
    const char *name;
    int value, expected;
  } names[] = {{"STEREO", STEREO, 0},
               {"JOINT_STEREO", JOINT_STEREO, 1},
               {"DUAL_CHANNEL", DUAL_CHANNEL, 2},
               {"MONO", MONO, 3},
               {"NONE", NONE, 0},
               {"MU50_15", MU50_15, 1},
               {"CITT", CITT, 3},
               {"MPEG_I", MPEG_I, 3},
               {"MPEG_II", MPEG_II, 2},
               {"MPEG_25", MPEG_25, 0},
               {"PCM_MONO", PCM_MONO, 1},
               {"PCM_STEREO", PCM_STEREO, 2},
               {"LAYER_III", LAYER_III, 1}};
  size_t i;
  int ok = 1;

  for (i = 0; i < sizeof(names) / sizeof(names[0]); i++)
    if (names[i].value != names[i].expected) {
      printf("FAIL %s is %d, 3.x had %d\n", names[i].name, names[i].value,
             names[i].expected);
      ok = 0;
    }
  return ok;
}

static int check_encode(int channels) {
  shine_config_t config;
  shine_t encoder;
  int16_t pcm[2 * 1152];
  unsigned char *data;
  int written, samples, pass, i;
  long total = 0;
  int first_byte = -1;

  shine_set_config_mpeg_defaults(&config.mpeg);
  config.wave.channels = channels == 1 ? PCM_MONO : PCM_STEREO;
  config.wave.samplerate = 44100;
  config.mpeg.bitr = 128;
  config.mpeg.emph = NONE;
  config.mpeg.mode = channels == 1 ? MONO : JOINT_STEREO;

  if (shine_check_config(config.wave.samplerate, config.mpeg.bitr) != MPEG_I) {
    printf("FAIL %d channels: 44.1 kHz is not MPEG_I\n", channels);
    return 0;
  }
  encoder = shine_initialise(&config);
  if (!encoder) {
    printf("FAIL %d channels: shine_initialise failed\n", channels);
    return 0;
  }

  samples = shine_samples_per_pass(encoder);
  for (pass = 0; pass < 40; pass++) {
    for (i = 0; i < samples * channels; i++)
      pcm[i] = (int16_t)(((pass * samples + i) * 37 % 2000) - 1000);
    data = shine_encode_buffer_interleaved(encoder, pcm, &written);
    if (written > 0 && first_byte < 0)
      first_byte = data[0];
    total += written;
  }
  shine_flush(encoder, &written);
  total += written;
  shine_close(encoder);

  if (total < 40 * 400 || first_byte != 0xff) {
    printf("FAIL %d channels: %ld bytes, first byte %d\n", channels, total,
           first_byte);
    return 0;
  }
  return 1;
}

int main(void) {
  int ok = check_values() & check_encode(1) & check_encode(2);

  if (ok)
    printf("PASS 13 names, mono and stereo encodes\n");
  return ok ? 0 : 1;
}
