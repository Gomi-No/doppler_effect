/*
  ==============================================================================

    DelayLine.h
    Created: 15 Dec 2026 5:46:54pm
    Author:  Michał

  ==============================================================================
*/

#pragma once
#include <vector>

class DelayLine
{
public:
	void prepare(int maxDelaySamples);
	void push(float sample);
	float read(float delaySamples) const;

private:
	std::vector<float> buffer;
	int writePos = 0;
};