#pragma once

#include "synth.h"

#define TRACK_COUNT 18

void SetTrack(int n);
void PlayTrack();
void PlayRandomNote(WaveformType type, float duration, float attack, float decay, float sustain, float release);