#include "music.h"
#include "synth.h"
#include <stdlib.h>

typedef struct
{
    Chord chord;
    float duration;
    float attack;
    float decay;
    float sustain;
    float release;
} TrackSection;

typedef struct
{
    TrackSection sections[16];
    int sectionCount;
    WaveformType waveformType;
} Track;

static const Track tracks[TRACK_COUNT] = {
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MAJ}},
                                                     }},
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MIN}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_F, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MAJ}},
                                                     }},
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_F, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_MAJ}},
                                                     }},
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MAJ}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_B, .quality = CHORD_MIN}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MAJ}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 0.5f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_B, .quality = CHORD_MIN}},
                                                     }},
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_DSHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_MIN7}},
                                                     }},
    {.sectionCount = 6, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_C, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_F, .quality = CHORD_MAJ7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_GSHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_G, .quality = CHORD_MIN7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_ASHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_F, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 5, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_C, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_DSHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_F, .quality = CHORD_7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_GSHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_G, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 6, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_C, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_G, .quality = CHORD_MIN7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_F, .quality = CHORD_6}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_F, .quality = CHORD_MAJ7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_DSHARP, .quality = CHORD_6}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_DSHARP, .quality = CHORD_MAJ7}},
                                                     }},
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_F, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_6}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 4, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_GSHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_F, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 5, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_D, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_ASHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.485f, .chord = {.note = NOTE_G, .quality = CHORD_MIN7}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_A, .quality = CHORD_SUS4}},
                                                         {.duration = 0.985f, .attack = .0075f, .decay = .25f, .sustain = .5f, .release = 0.5f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_F, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_ASHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_ASHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_SUS2}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_B, .quality = CHORD_MAJ}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_C, .quality = CHORD_MIN7}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MIN7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_ASHARP, .quality = CHORD_MAJ7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_G, .quality = CHORD_MIN}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_7}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_D, .quality = CHORD_MIN}},
                                                     }},
    {.sectionCount = 8, .waveformType = WF_SAWTOOTH, .sections = {
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_B, .quality = CHORD_MIN}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_B, .quality = CHORD_MIN}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_A, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MAJ}},
                                                         {.duration = 1.0f, .attack = .015f, .decay = .5f, .sustain = .5f, .release = 1.0f, .chord = {.note = NOTE_E, .quality = CHORD_MAJ}},
                                                     }},
};
static int trackIndex = 0;
static int sectionIndex = -1;

void SetTrack(int n)
{
    trackIndex = n;
    sectionIndex = -1;
}

void PlayTrack()
{
    if (IsChordPlaying())
        return;

    sectionIndex = (sectionIndex + 1) % tracks[trackIndex].sectionCount;
    PlayChord(
        tracks[trackIndex].sections[sectionIndex].chord,
        tracks[trackIndex].sections[sectionIndex].chord.note < 4 ? 3 : 2,
        tracks[trackIndex].waveformType,
        tracks[trackIndex].sections[sectionIndex].duration,
        tracks[trackIndex].sections[sectionIndex].attack,
        tracks[trackIndex].sections[sectionIndex].decay,
        tracks[trackIndex].sections[sectionIndex].sustain,
        tracks[trackIndex].sections[sectionIndex].release);
}

void PlayRandomNote(WaveformType type, float duration, float attack, float decay, float sustain, float release)
{
    if (sectionIndex < 0)
        return;

    Note notes[4];

    GetChordNotes(tracks[trackIndex].sections[sectionIndex].chord, notes);

    PlayNote(notes[rand() % 4], 3 + (rand() % 3), type, duration, attack, decay, sustain, release);
}