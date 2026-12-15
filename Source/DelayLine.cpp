/*
  ==============================================================================

    DelayLine.cpp
    Created: 15 Dec 2026 5:46:54pm
    Author:  Michał

  ==============================================================================
*/

#include "DelayLine.h"

void DelayLine::prepare(int maxDelaySamples)
{
	buffer.resize(maxDelaySamples + 4.0f, 0.0f);
	writePos = 0;
}
void DelayLine::push(float sample)
{
	buffer[writePos] = sample;
	writePos = (writePos + 1) % buffer.size();
}

float DelayLine::read(float delaySamples) const
{
    const int N = (int)buffer.size();
    float readPos = (float)writePos - delaySamples;
    while (readPos < 0.0f) readPos += (float)N;

    int i0 = (int)readPos;
    float frac = readPos - (float)i0;
    int i1 = (i0 + 1) % N;
    return buffer[i0 % N] * (1.0f - frac) + buffer[i1] * frac;
}