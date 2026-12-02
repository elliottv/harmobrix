#pragma once

#include <stdbool.h>

#define SAMPLE_RATE 44100
#define MAX_VOICES 16

typedef enum
{
    WF_NOISE = 0,
    WF_SINE,
    WF_TRIANGLE,
    WF_SAWTOOTH,
    WF_SQUARE
} WaveformType;

typedef enum
{
    NOTE_C = 0,
    NOTE_CSHARP,
    NOTE_D,
    NOTE_DSHARP,
    NOTE_E,
    NOTE_F,
    NOTE_FSHARP,
    NOTE_G,
    NOTE_GSHARP,
    NOTE_A,
    NOTE_ASHARP,
    NOTE_B
} Note;

typedef enum
{
    CHORD_MIN = 0,
    CHORD_MAJ,
    CHORD_MIN7,
    CHORD_7,
    CHORD_MAJ7,
    CHORD_MIN6,
    CHORD_6,
    CHORD_DIM7,
    CHORD_HALFDIM,
    CHORD_DIM,
    CHORD_AUG,
    CHORD_SUS2,
    CHORD_SUS4,
    CHORD_QUALITY_COUNT
} ChordQuality;

typedef struct
{
    Note note;
    ChordQuality quality;
} Chord;

void GetChordNotes(Chord chord, Note out[4]);
void PlayNote(Note note, int octave, WaveformType type, float duration, float attack, float decay, float sustain, float release);
void PlayChord(Chord chord, int octave, WaveformType type, float duration, float attack, float decay, float sustain, float release);
bool IsChordPlaying();
void InitSynth();
void CloseSynth();