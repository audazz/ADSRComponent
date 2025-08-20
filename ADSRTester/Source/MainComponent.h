#pragma once

#include <JuceHeader.h>
#include "ADSREditor.h"

// Example usage
class MainComponent : public juce::Component
{
public:
    MainComponent()
    {
        addAndMakeVisible(adsrEditor);
        
        // Set up callback with curve parameters
        adsrEditor.onParametersChanged = [this](float a, float d, float s, float r,
                                               float ac, float dc, float rc)
        {
            DBG("ADSR: A=" << a << " D=" << d << " S=" << s << " R=" << r);
            DBG("Curves: A=" << ac << " D=" << dc << " R=" << rc);
        };
        
        setSize(600, 400);
    }
    
    void resized() override
    {
        adsrEditor.setBounds(getLocalBounds().reduced(20));
    }
    
private:
    ADSREditor adsrEditor;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
