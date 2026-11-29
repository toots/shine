/* The calling contract of shine.h: the data pointer is never NULL, even when
 * a call writes nothing, and a second `shine_flush` writes nothing.
 *
 * Every quality level, at the input's rate and at the recommended one. */

#include "helpers.h"

#include <stdio.h>
#include <stdlib.h>

static int check_encoder(shine_t encoder, int channels, const char *name) {
  int samples = shine_samples_per_pass(encoder);
  int16_t *pcm = calloc((size_t)samples * channels, sizeof(int16_t));
  unsigned char *data;
  int written, ok = 1;

  for (int pass = 0; pass < 8 && ok; pass++) {
    for (int i = 0; i < samples * channels; i++)
      pcm[i] = (int16_t)((pass * samples + i) * 7919 % 4001 - 2000);
    data = shine_encode_buffer_interleaved(encoder, pcm, &written);
    if (!data || written < 0) {
      printf("FAIL %s: pass %d returned %s, %d written\n", name, pass,
             data ? "data" : "NULL", written);
      ok = 0;
    }
  }
  free(pcm);
  if (!ok)
    return 0;

  data = shine_flush(encoder, &written);
  if (!data || written <= 0) {
    printf("FAIL %s: first flush wrote %d\n", name, written);
    return 0;
  }
  data = shine_flush(encoder, &written);
  if (!data || written != 0) {
    printf("FAIL %s: second flush wrote %d\n", name, written);
    return 0;
  }
  return 1;
}

static int check_contract(const shine_config_t *config, const char *name) {
  for (int quality = 0; quality <= SHINE_QUALITY_MAX; quality++)
    for (int recommended = 0; recommended <= 1; recommended++) {
      shine_config_t copy = *config;
      char label[128];
      shine_t encoder;
      int ok;

      copy.mpeg.quality = quality;
      snprintf(label, sizeof(label), "%s quality %d%s", name, quality,
               recommended ? " at the recommended rate" : "");
      encoder =
          recommended
              ? shine_initialise_at(&copy, shine_recommended_samplerate(&copy))
              : shine_initialise(&copy);
      if (!encoder) {
        printf("FAIL %s: no encoder\n", label);
        return 0;
      }
      ok = check_encoder(encoder, copy.wave.channels, label);
      shine_close(encoder);
      if (!ok)
        return 0;
    }
  return 1;
}

int main(void) { return run_all_configs(check_contract); }
