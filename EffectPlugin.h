//
//  EffectPlugin.h
//  MyEffect Plugin Header File
//
//  Used to declare objects and data structures used by the plugin.
//

#pragma once

// Directory scanned by the standalone app's simulated-input file player.
// The harness searches for this directory from the executable and its parents,
// so the same setting works for Visual Studio, Xcode and CMake builds.
inline constexpr const char* standaloneAudioFileDirectory = "Tests";

#include <dsp.h>
using namespace DSP;

#include "EffectExtra.h"

class MyEffect : public DSP::Effect
{
public:
    MyEffect();     // constructor (initialise variables, etc.)
    ~MyEffect();    // destructor (clean up, free memory, etc.)

    void setSampleRate (float sampleRate)
    {
        stk::Stk::setSampleRate (sampleRate);
        fSampleRate = sampleRate;
    }

    float getSampleRate() const { return fSampleRate; }
    
    void process(const float** inputBuffers, float** outputBuffers, int numSamples);
    
    void presetLoaded(int iPresetNum, const char *sPresetName);
    void optionChanged(int iOptionMenu, int iItem);
    void buttonPressed(int iButton);

private:
    float fSampleRate = 44100.0f;
    int iMeasuredLength, iMeasuredItems;
    float fMax0, fMax1, fMax0old, fMax1old;
    float *pfCircularBuffer;
    int iBufferSize, iBufferWritePos;
};
