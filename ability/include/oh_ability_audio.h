/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_AUDIO_H
#define OH_ABILITY_AUDIO_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stddef.h>
#include <stdint.h>
typedef struct OHAbility_AudioStream OHAbility_AudioStream;
/* Interleaved float PCM, mono/stereo, 8000..192000 Hz. Writes copy all frames
 * or return QUEUE_FULL (one second capacity); nonfinite samples become silence.
 * Underruns produce silence. Close discards pending audio and must be externally
 * serialized with callers of Write/Close. Host output returns NOT_READY. */
int OHAbility_AudioStreamOpen(int32_t sample_rate, int32_t channels,
                              OHAbility_AudioStream **out_stream);
int OHAbility_AudioStreamWrite(OHAbility_AudioStream *stream, const float *samples, size_t frames);
void OHAbility_AudioStreamClose(OHAbility_AudioStream *stream);
/* Plays a built-in notification (0), warning (1), or error (2) cue asynchronously
 * using the system notification audio route; these are synthesized PCM cues. */
int OHAbility_AudioPlaySystemSound(int32_t kind);
#ifdef __cplusplus
}
#endif
#endif
