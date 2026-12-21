// host/wait.h on SDL3. Included by host/wait.h only; the work is in host/sdl3/wait.c.
#pragma once
#include <sched.h>

void host_sdl_wait_on_address(_Atomic uint32_t *word, uint32_t expected);
void host_sdl_wake(_Atomic uint32_t *word);

static inline void host_wait_on_address(_Atomic uint32_t *word, uint32_t expected) {
    host_sdl_wait_on_address(word, expected);
}

static inline void host_wait_on_address_for(_Atomic uint32_t *word, uint32_t expected, uint64_t ns) {
    (void)word; (void)expected; (void)ns;   // no timed wait here: returning at once is allowed (the caller checks again)
    sched_yield();
}

static inline void host_wake_one(_Atomic uint32_t *word) {
    host_sdl_wake(word);
}

static inline void host_wake_all(_Atomic uint32_t *word) {
    host_sdl_wake(word);   // (it wakes every sleeper of the word's bucket: see wait.c)
}
