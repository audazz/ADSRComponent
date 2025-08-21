
<img width="599" height="431" alt="shape" src="https://github.com/user-attachments/assets/7bfe1f63-0485-47f2-9fef-d03f99cb841e" />

# JUCE ADSR Envelope Editor

A custom JUCE component for visually editing ADSR (Attack, Decay, Sustain, Release) envelopes with bezier curve support.

## Features

- **Visual Envelope Display**: Real-time graphical representation of the ADSR envelope
- **Interactive Editing**: Click and drag control points to adjust parameters
- **Bezier Curves**: Smooth, musical envelope shapes for Attack, Decay, and Release segments
- **Grid Background**: Visual reference for precise editing
- **Parameter Display**: Live feedback showing current ADSR values

## Usage

### Basic Integration

```cpp
#include "ADSREditor.h"

class MainComponent : public juce::Component
{
public:
    MainComponent()
    {
        addAndMakeVisible(adsrEditor);
        
        // Set up parameter change callback
        adsrEditor.onParametersChanged = [this](float a, float d, float s, float r, 
                                               float ac, float dc, float rc)
        {
            // Handle parameter changes
            updateSynthParameters(a, d, s, r, ac, dc, rc);
        };
        
        setSize(600, 400);
    }
    
    void resized() override
    {
        adsrEditor.setBounds(getLocalBounds().reduced(20));
    }
    
private:
    ADSREditor adsrEditor;
};
```

### Editing Controls

1. **Main Control Points** (white circles):
   - Drag horizontally to adjust timing
   - Drag vertically to adjust levels
   - Attack peak controls attack time
   - Decay point controls decay time and sustain level
   - Release end controls release time

2. **Bezier Curve Editing** (yellow handles):
   - Click anywhere on a line segment to create/adjust curves
   - Hold Alt/Option while dragging for curve adjustment
   - Curves provide natural, musical transitions

### API Reference

#### Setters
- `setAttack(float value)` - Set attack time (0.0 - 1.0)
- `setDecay(float value)` - Set decay time (0.0 - 1.0)
- `setSustain(float value)` - Set sustain level (0.0 - 1.0)
- `setRelease(float value)` - Set release time (0.0 - 1.0)
- `setAttackCurve(float value)` - Set attack curve shape (0.0 - 1.0)
- `setDecayCurve(float value)` - Set decay curve shape (0.0 - 1.0)
- `setReleaseCurve(float value)` - Set release curve shape (0.0 - 1.0)

#### Getters
- `getAttack()`, `getDecay()`, `getSustain()`, `getRelease()`
- `getAttackCurve()`, `getDecayCurve()`, `getReleaseCurve()`

#### Curve Values
- 0.0 = Concave (fast start, slow end)
- 0.5 = Linear (default)
- 1.0 = Convex (slow start, fast end)

## Example: Synth Integration

```cpp
void updateSynthParameters(float a, float d, float s, float r, 
                          float ac, float dc, float rc)
{
    // Convert normalized values to time in seconds
    float attackTime = a * 5.0f;  // 0-5 seconds
    float decayTime = d * 2.0f;   // 0-2 seconds
    float releaseTime = r * 5.0f; // 0-5 seconds
    
    // Apply to your synthesizer
    synth.setEnvelope(attackTime, decayTime, s, releaseTime);
    synth.setEnvelopeCurves(ac, dc, rc);
}
```

## Requirements

- JUCE 6.0 or later
- C++14 or later

## License

This component is provided as-is for use in your JUCE projects.
