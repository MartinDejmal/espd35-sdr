#pragma once
#include "spectrum.h"
void espd_run(spectrum_acquire_fn acquire, void (*radio)(unsigned, int, unsigned), void (*command)(char *));
