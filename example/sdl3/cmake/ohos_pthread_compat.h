/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* OHOS declares the cancellation constant but does not export pthread_setcanceltype.
 * SDL main already skips this block for SDL_PLATFORM_OPENHARMONY. Apply the same
 * behavior only to stable SDL's pthread source; retain real pthread/TLS support.
 * https://github.com/libsdl-org/SDL/blob/7080301cf85a06dc0936ed63b5844b6371e47d2e/src/thread/pthread/SDL_systhread.c
 */
#include <pthread.h>
#undef PTHREAD_CANCEL_ASYNCHRONOUS
