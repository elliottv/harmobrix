#include "raylib.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "synth.h"

typedef struct
{
    WaveformType type;
    bool active;
    float frequency;
    float phase;
    float envelopeTime;
    float duration;
    float attack, decay, sustain, release;
} SynthVoice;

static SynthVoice voices[MAX_VOICES] = {0};
static AudioStream synthStream;
static const int ChordIntervals[CHORD_QUALITY_COUNT][4] = {
    {0, 3, 7, 12},
    {0, 4, 7, 12},
    {0, 3, 7, 10},
    {0, 4, 7, 10},
    {0, 4, 7, 11},
    {0, 3, 7, 9},
    {0, 4, 7, 9},
    {0, 3, 6, 10},
    {0, 3, 6, 9},
    {0, 3, 6, 12},
    {0, 4, 8, 12},
    {0, 2, 7, 12},
    {0, 5, 7, 12}};

double GetNoteFrequency(Note note, int octave)
{
    return 440.0 * pow(2.0, (((octave + 1) * 12 + (int)note) - 69) / 12.0);
}

void AudioStreamCallback(void *buffer, unsigned int frames)
{
    float *out = (float *)buffer;
    float dt = 1.0f / SAMPLE_RATE;

    for (unsigned int i = 0; i < frames; i++)
    {
        float mixedSample = 0.0f;

        for (int v = 0; v < MAX_VOICES; v++)
        {
            if (!voices[v].active)
                continue;

            float rawSample;

            switch (voices[v].type)
            {
            case WF_NOISE:
                rawSample = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
                break;
            case WF_SINE:
                rawSample = sinf(2.0f * PI * voices[v].phase);
                break;
            case WF_TRIANGLE:
                rawSample = 4.0f * fabsf(voices[v].phase - 0.5f) - 1.0f;
                break;
            case WF_SAWTOOTH:
                rawSample = 2.0f * voices[v].phase - 1.0f;
                break;
            case WF_SQUARE:
                rawSample = voices[v].phase < 0.5f ? 1.0f : -1.0f;
                break;
            }

            voices[v].phase += voices[v].frequency * dt;

            if (voices[v].phase >= 1.0f)
                voices[v].phase -= 1.0f;

            float amp = 0.0f;
            float t = voices[v].envelopeTime;

            if (t < voices[v].attack)
                amp = t / voices[v].attack;
            else if (t < voices[v].attack + voices[v].decay)
                amp = (1.0f - (1.0f - voices[v].sustain) * ((t - voices[v].attack) / voices[v].decay));
            else if (t < voices[v].duration)
                amp = voices[v].sustain;
            else
            {
                float release_time = t - voices[v].duration;

                if (release_time >= voices[v].release)
                {
                    amp = 0.0f;
                    voices[v].active = false;
                }
                else
                    amp = voices[v].sustain * (1.0f - (release_time / voices[v].release));
            }

            voices[v].envelopeTime += dt;
            mixedSample += rawSample * amp * (v < 4 ? 0.15f : 0.2f);
        }

        if (mixedSample > 1.0f)
            mixedSample = 1.0f;
        if (mixedSample < -1.0f)
            mixedSample = -1.0f;

        out[i] = mixedSample;
    }
}

void GetChordNotes(Chord chord, Note out[4])
{
    for (int i = 0; i < 4; i++)
        out[i] = (Note)(((int)chord.note + ChordIntervals[chord.quality][i]) % 12);
}

void PlayNote(Note note, int octave, WaveformType type, float duration, float attack, float decay, float sustain, float release)
{
    for (int i = 4; i < MAX_VOICES; i++)
    {
        if (voices[i].active)
            continue;

        voices[i].active = true;
        voices[i].attack = attack;
        voices[i].decay = decay;
        voices[i].duration = duration;
        voices[i].envelopeTime = 0;
        voices[i].frequency = GetNoteFrequency(note, octave);
        voices[i].phase = 0;
        voices[i].release = release;
        voices[i].sustain = sustain;
        voices[i].type = type;

        break;
    }
}

void PlayChord(Chord chord, int octave, WaveformType type, float duration, float attack, float decay, float sustain, float release)
{
    for (int i = 0; i < 4; i++)
    {
        voices[i].active = true;
        voices[i].attack = attack;
        voices[i].decay = decay;
        voices[i].duration = duration;
        voices[i].envelopeTime = 0;
        voices[i].frequency = GetNoteFrequency((chord.note + ChordIntervals[chord.quality][i]) % 12, octave + (chord.note + ChordIntervals[chord.quality][i]) / 12);
        voices[i].phase = 0;
        voices[i].release = release;
        voices[i].sustain = sustain;
        voices[i].type = type;
    }
}

bool IsChordPlaying()
{
    return voices[0].active || voices[1].active || voices[2].active || voices[3].active;
}

void InitSynth()
{
    InitAudioDevice();
    synthStream = LoadAudioStream(SAMPLE_RATE, 32, 1);
    SetAudioStreamCallback(synthStream, AudioStreamCallback);
    PlayAudioStream(synthStream);
}

void CloseSynth()
{
    UnloadAudioStream(synthStream);
    CloseAudioDevice();
}