#include "PluginProcessor.h"

ArpTestProcessor::ArpTestProcessor()
    : AudioProcessor (BusesProperties()
#if ! JucePlugin_IsSynth
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
#endif
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    addParameter (rateParam = new juce::AudioParameterChoice (
        juce::ParameterID { "rate", 1 }, "Rate",
        juce::StringArray { "1/4", "1/8", "1/16" }, 1));
}

void ArpTestProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    held.clear();
    stepIndex = 0;
    countdown = 0;
    currentNote = -1;
}

bool ArpTestProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
#if JucePlugin_IsSynth
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
#else
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
#endif
}

void ArpTestProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();

    // Instrument variant: silence. Effect variant: audio passes through untouched.
    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, numSamples);
#if JucePlugin_IsSynth
    buffer.clear();
#endif

    // Tempo from host (fallback 120 BPM)
    double bpm = 120.0;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            if (auto b = pos->getBpm())
                bpm = *b;
    if (bpm < 20.0) bpm = 120.0;

    const double mult[] = { 1.0, 0.5, 0.25 };
    const double quarter = sr * 60.0 / bpm;
    const int stepLen = juce::jmax (1, (int) (quarter * mult[rateParam->getIndex()]));

    juce::MidiBuffer out;
    auto it = midi.begin();

    for (int s = 0; s < numSamples; ++s)
    {
        // 1) incoming MIDI at this sample
        while (it != midi.end() && (*it).samplePosition <= s)
        {
            const auto msg = (*it).getMessage();
            ++it;

            if (msg.isNoteOn())
            {
                if (held.empty())
                {
                    stepIndex = 0;
                    countdown = 0;   // fire first step immediately
                }
                held.insert (msg.getNoteNumber());
            }
            else if (msg.isNoteOff())
            {
                held.erase (msg.getNoteNumber());
                if (held.empty() && currentNote >= 0)
                {
                    out.addEvent (juce::MidiMessage::noteOff (1, currentNote), s);
                    currentNote = -1;
                }
            }
            else
            {
                out.addEvent (msg, s);   // pass CC, pitch bend etc.
            }
        }

        // 2) arp step
        if (countdown <= 0)
        {
            if (currentNote >= 0)
            {
                out.addEvent (juce::MidiMessage::noteOff (1, currentNote), s);
                currentNote = -1;
            }

            if (! held.empty())
            {
                auto h = held.begin();
                std::advance (h, stepIndex % (int) held.size());
                currentNote = *h;
                out.addEvent (juce::MidiMessage::noteOn (1, currentNote, (juce::uint8) 100), s);
                ++stepIndex;
            }
            countdown = stepLen;
        }
        --countdown;
    }

    midi.swapWith (out);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ArpTestProcessor();
}
