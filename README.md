# ADSRComponent
<img width="599" height="431" alt="shape" src="https://github.com/user-attachments/assets/7bfe1f63-0485-47f2-9fef-d03f99cb841e" />

I've created a simple but functional ADSR envelope editor for JUCE. Here's what the component includes:
Features:

    Visual Representation:
        Displays the ADSR envelope as a line graph with a semi-transparent fill
        Grid background for easier visualization
        Labels for each segment (A, D, S, R)
        Real-time parameter value display
    Interactive Control Points:
        Four draggable control points for adjusting the envelope
        Attack peak controls attack time
        Decay/Sustain point controls both decay time and sustain level
        Sustain end point controls sustain level
        Release end controls release time
    Mouse Interaction:
        Click and drag control points to modify parameters
        Constrained dragging to keep points within valid ranges
        Visual feedback with white circles at control points
    Parameter Management:
        All parameters normalized to 0-1 range
        Getter and setter methods for each parameter
        Callback function for notifying when parameters change

Usage:

    Include the ADSREditor class in your project
    Create an instance in your component
    Set up the onParametersChanged callback to handle parameter updates
    Optionally set initial values using the setter methods

The component is self-contained and can be easily integrated into any JUCE project. 
You can customize the colors, sizes, and behavior by modifying the relevant parts of 
the code. The normalized parameter values (0-1) can be scaled to actual time values 
(seconds) or levels as needed in your audio processing code.
