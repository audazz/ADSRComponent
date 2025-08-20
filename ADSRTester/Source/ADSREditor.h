#pragma once
#include <JuceHeader.h>

class ADSREditor : public juce::Component
{
public:
    ADSREditor()
    {
        setSize(400, 200);
        setMouseCursor(juce::MouseCursor::NormalCursor);
    }
    
    ~ADSREditor() = default;
    
    void paint(juce::Graphics& g) override
    {
        // Background
        g.fillAll(juce::Colours::darkgrey);
        
        // Draw grid
        g.setColour(juce::Colours::grey.withAlpha(0.3f));
        const int gridLines = 8;
        for (int i = 1; i < gridLines; ++i)
        {
            float x = getWidth() * i / float(gridLines);
            float y = getHeight() * i / float(gridLines);
            g.drawLine(x, 0, x, getHeight(), 0.5f);
            g.drawLine(0, y, getWidth(), y, 0.5f);
        }
        
        // Calculate envelope points
        auto bounds = getLocalBounds().reduced(10);
        float totalWidth = bounds.getWidth();
        float height = bounds.getHeight();
        
        // Time segments (normalized)
        float attackWidth = attack * 0.25f * totalWidth;
        float decayWidth = decay * 0.25f * totalWidth;
        float sustainWidth = 0.3f * totalWidth;
        float releaseWidth = release * 0.25f * totalWidth;
        
        // Calculate main points
        
        juce::Point<float> start(bounds.getX(), bounds.getBottom());
        juce::Point<float> attackPeak(bounds.getX() + attackWidth, bounds.getY());
        juce::Point<float> sustainStart(attackPeak.x + decayWidth,
                                       bounds.getY() + height * (1.0f - sustain));
        juce::Point<float> sustainEnd(sustainStart.x + sustainWidth, sustainStart.y);
        juce::Point<float> releaseEnd(sustainEnd.x + releaseWidth, bounds.getBottom());
        
        // Store control points
        controlPoints[0] = attackPeak;
        controlPoints[1] = sustainStart;
        controlPoints[2] = sustainEnd;
        controlPoints[3] = releaseEnd;
        
        // Draw envelope shape with bezier curves
        juce::Path envelope;
        envelope.startNewSubPath(start);
        
        // Attack curve
        if (attackCurve != 0.5f)
        {
            auto control = getControlPoint(start, attackPeak, attackCurve);
            envelope.quadraticTo(control, attackPeak);
        }
        else
        {
            envelope.lineTo(attackPeak);
        }
        
        // Decay curve
        if (decayCurve != 0.5f)
        {
            auto control = getControlPoint(attackPeak, sustainStart, decayCurve);
            envelope.quadraticTo(control, sustainStart);
        }
        else
        {
            envelope.lineTo(sustainStart);
        }
        
        // Sustain (always linear)
        envelope.lineTo(sustainEnd);
        
        // Release curve
        if (releaseCurve != 0.5f)
        {
            auto control = getControlPoint(sustainEnd, releaseEnd, releaseCurve);
            envelope.quadraticTo(control, releaseEnd);
        }
        else
        {
            envelope.lineTo(releaseEnd);
        }
        
        // Fill under curve
        juce::Path filled = envelope;
        filled.lineTo(releaseEnd.x, bounds.getBottom());
        filled.lineTo(start.x, bounds.getBottom());
        filled.closeSubPath();
        
        g.setColour(juce::Colours::lightblue.withAlpha(0.3f));
        g.fillPath(filled);
        
        // Draw envelope line
        g.setColour(juce::Colours::lightblue);
        g.strokePath(envelope, juce::PathStrokeType(2.0f));
        
        // Draw bezier control points for non-linear curves (always visible)
        g.setColour(juce::Colours::yellow.withAlpha(0.5f));
        
        auto drawBezierHandle = [&](juce::Point<float> p1, juce::Point<float> p2, float curve, bool highlighted)
        {
            if (std::abs(curve - 0.5f) < 0.01f && !highlighted) return; // Don't show for linear curves unless hovering
            
            auto control = getControlPoint(p1, p2, curve);
            float alpha = highlighted ? 0.8f : 0.4f;
            g.setColour(juce::Colours::yellow.withAlpha(alpha));
            g.drawLine(p1.x, p1.y, control.x, control.y, 1.0f);
            g.drawLine(control.x, control.y, p2.x, p2.y, 1.0f);
            g.fillEllipse(control.x - 4, control.y - 4, 8, 8);
        };
        
        // Get start point for attack segment
        //=====START=== modification 2025-05-25 >
      //  juce::Point<float> start(bounds.getX(), bounds.getBottom());
        
        // Always show handles for curves that aren't linear
        drawBezierHandle(start, attackPeak, attackCurve, hoveredSegment == 0 || draggedCurve == 0);
        drawBezierHandle(attackPeak, sustainStart, decayCurve, hoveredSegment == 1 || draggedCurve == 1);
        drawBezierHandle(sustainEnd, releaseEnd, releaseCurve, hoveredSegment == 2 || draggedCurve == 2);
        
        // Draw main control points
        g.setColour(juce::Colours::white);
        const float pointRadius = 6.0f;
        
        for (int i = 0; i < 4; ++i)
        {
            g.fillEllipse(controlPoints[i].x - pointRadius,
                         controlPoints[i].y - pointRadius,
                         pointRadius * 2, pointRadius * 2);
        }
        
        // Draw labels
        g.setColour(juce::Colours::white);
        g.setFont(12.0f);
        g.drawText("A", juce::Rectangle<float>(start.x, bounds.getBottom() + 5,
                   attackWidth, 20), juce::Justification::centred);
        g.drawText("D", juce::Rectangle<float>(attackPeak.x, bounds.getBottom() + 5,
                   decayWidth, 20), juce::Justification::centred);
        g.drawText("S", juce::Rectangle<float>(sustainStart.x, bounds.getBottom() + 5,
                   sustainWidth, 20), juce::Justification::centred);
        g.drawText("R", juce::Rectangle<float>(sustainEnd.x, bounds.getBottom() + 5,
                   releaseWidth, 20), juce::Justification::centred);
        
        // Draw parameter values
        g.drawText("Attack: " + juce::String(attack, 2), 10, 10, 100, 20,
                   juce::Justification::left);
        g.drawText("Decay: " + juce::String(decay, 2), 10, 30, 100, 20,
                   juce::Justification::left);
        g.drawText("Sustain: " + juce::String(sustain, 2), 10, 50, 100, 20,
                   juce::Justification::left);
        g.drawText("Release: " + juce::String(release, 2), 10, 70, 100, 20,
                   juce::Justification::left);
    }
    
    void mouseMove(const juce::MouseEvent& event) override
    {
        // Don't update hover state while dragging
        if (draggedCurve >= 0 || draggedPoint >= 0)
            return;
            
        auto pos = event.position;
        auto bounds = getLocalBounds().reduced(10);
        
        // Check if hovering over a line segment
        int oldHoveredSegment = hoveredSegment;
        hoveredSegment = -1;
        
        // Get main points
        juce::Point<float> start(bounds.getX(), bounds.getBottom());
        juce::Point<float> segments[4] = {
            start, controlPoints[0], controlPoints[1], controlPoints[2]
        };
        
        // Check attack, decay, and release segments
        int checkSegments[] = {0, 1, 3}; // Skip sustain segment
        for (int i : checkSegments)
        {
            if (i < 3)
            {
                if (isNearLine(pos, segments[i], segments[i + 1]))
                {
                    hoveredSegment = i;
                    break;
                }
            }
            else // Release segment
            {
                if (isNearLine(pos, controlPoints[2], controlPoints[3]))
                {
                    hoveredSegment = 2;
                    break;
                }
            }
        }
        
        // Update cursor
        if (hoveredSegment >= 0)
            setMouseCursor(juce::MouseCursor::CrosshairCursor);
        else
            setMouseCursor(juce::MouseCursor::NormalCursor);
        
        // Only repaint if hover state changed
        if (oldHoveredSegment != hoveredSegment)
            repaint();
    }
    
    void mouseExit(const juce::MouseEvent&) override
    {
        hoveredSegment = -1;
        setMouseCursor(juce::MouseCursor::NormalCursor);
        repaint();
    }
    
    void mouseDown(const juce::MouseEvent& event) override
    {
        auto pos = event.position;
        const float hitRadius = 10.0f;
        
        // Check for option/alt key for curve dragging
        if (event.mods.isAltDown() && hoveredSegment >= 0)
        {
            draggedCurve = hoveredSegment;
            startDragPosition = pos;
            return;
        }
        
        // Check which control point was clicked
        draggedPoint = -1;
        for (int i = 0; i < 4; ++i)
        {
            if (pos.getDistanceFrom(controlPoints[i]) < hitRadius)
            {
                draggedPoint = i;
                break;
            }
        }
        
        // If clicking on a line segment, start curve dragging
        if (draggedPoint < 0 && hoveredSegment >= 0)
        {
            draggedCurve = hoveredSegment;
            startDragPosition = pos;
        }
    }
    
    void mouseDrag(const juce::MouseEvent& event) override
    {
        auto bounds = getLocalBounds().reduced(10);
        auto pos = event.position;
        
        if (draggedCurve >= 0)
        {
            // Calculate curve amount based on perpendicular distance from line
            float curveAmount = calculateCurveAmount(pos, draggedCurve);
            
            switch (draggedCurve)
            {
                case 0: attackCurve = curveAmount; break;
                case 1: decayCurve = curveAmount; break;
                case 2: releaseCurve = curveAmount; break;
            }
            
            repaint();
            notifyParametersChanged();
            return;
        }
        
        if (draggedPoint < 0) return;
        
        // Constrain position
        pos.x = juce::jlimit(float(bounds.getX()), float(bounds.getRight()), pos.x);
        pos.y = juce::jlimit(float(bounds.getY()), float(bounds.getBottom()), pos.y);
        
        // Update parameters based on dragged point
        float normalizedX = (pos.x - bounds.getX()) / bounds.getWidth();
        float normalizedY = 1.0f - (pos.y - bounds.getY()) / bounds.getHeight();
        
        switch (draggedPoint)
        {
            case 0: // Attack peak
                attack = juce::jlimit(0.0f, 1.0f, normalizedX * 4.0f);
                break;
                
            case 1: // Decay/Sustain point
                decay = juce::jlimit(0.0f, 1.0f, (normalizedX - attack * 0.25f) * 4.0f);
                sustain = juce::jlimit(0.0f, 1.0f, normalizedY);
                break;
                
            case 2: // Sustain end
                sustain = juce::jlimit(0.0f, 1.0f, normalizedY);
                break;
                
            case 3: // Release end
                release = juce::jlimit(0.0f, 1.0f,
                    (normalizedX - attack * 0.25f - decay * 0.25f - 0.3f) * 4.0f);
                break;
        }
        
        repaint();
        notifyParametersChanged();
    }
    
    void mouseUp(const juce::MouseEvent&) override
    {
        draggedPoint = -1;
        draggedCurve = -1;
        repaint(); // Force repaint to update hover state
    }
    
    // Setters for parameters
    void setAttack(float value) { attack = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    void setDecay(float value) { decay = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    void setSustain(float value) { sustain = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    void setRelease(float value) { release = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    
    void setAttackCurve(float value) { attackCurve = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    void setDecayCurve(float value) { decayCurve = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    void setReleaseCurve(float value) { releaseCurve = juce::jlimit(0.0f, 1.0f, value); repaint(); }
    
    // Getters
    float getAttack() const { return attack; }
    float getDecay() const { return decay; }
    float getSustain() const { return sustain; }
    float getRelease() const { return release; }
    float getAttackCurve() const { return attackCurve; }
    float getDecayCurve() const { return decayCurve; }
    float getReleaseCurve() const { return releaseCurve; }
    
    // Callback for parameter changes
    std::function<void(float, float, float, float, float, float, float)> onParametersChanged;
    
private:
    float attack = 0.1f;
    float decay = 0.2f;
    float sustain = 0.7f;
    float release = 0.3f;
    
    float attackCurve = 0.5f;   // 0 = concave, 0.5 = linear, 1 = convex
    float decayCurve = 0.5f;
    float releaseCurve = 0.5f;
    
    juce::Point<float> controlPoints[4];
    int draggedPoint = -1;
    int draggedCurve = -1;
    int hoveredSegment = -1;
    juce::Point<float> startDragPosition;
    
    juce::Point<float> getControlPoint(juce::Point<float> p1, juce::Point<float> p2, float curve) const
    {
        // Calculate bezier control point position
        float midX = (p1.x + p2.x) * 0.5f;
        float midY = (p1.y + p2.y) * 0.5f;
        
        // Perpendicular vector
        float dx = p2.x - p1.x;
        float dy = p2.y - p1.y;
        float len = std::sqrt(dx * dx + dy * dy);
        
        if (len > 0)
        {
            dx /= len;
            dy /= len;
            
            // Perpendicular
            float perpX = -dy;
            float perpY = dx;
            
            // Offset based on curve parameter
            float offset = (curve - 0.5f) * len * 0.5f;
            
            return juce::Point<float>(midX + perpX * offset, midY + perpY * offset);
        }
        
        return juce::Point<float>(midX, midY);
    }
    
    bool isNearLine(juce::Point<float> point, juce::Point<float> lineStart, juce::Point<float> lineEnd) const
    {
        const float threshold = 8.0f;
        
        // Calculate distance from point to line segment
        float lineLengthSquared = lineStart.getDistanceSquaredFrom(lineEnd);
        if (lineLengthSquared == 0) return false;
        
        float t = juce::jmax(0.0f, juce::jmin(1.0f,
            ((point - lineStart).getDotProduct(lineEnd - lineStart) / lineLengthSquared)));
        
        juce::Point<float> projection = lineStart + (lineEnd - lineStart) * t;
        return point.getDistanceFrom(projection) < threshold;
    }
    
    float calculateCurveAmount(juce::Point<float> mousePos, int segment) const
    {
        auto bounds = getLocalBounds().reduced(10);
        juce::Point<float> p1, p2;
        
        // Get segment endpoints
        if (segment == 0) // Attack
        {
            p1 = juce::Point<float>(bounds.getX(), bounds.getBottom());
            p2 = controlPoints[0];
        }
        else if (segment == 1) // Decay
        {
            p1 = controlPoints[0];
            p2 = controlPoints[1];
        }
        else // Release
        {
            p1 = controlPoints[2];
            p2 = controlPoints[3];
        }
        
        // Calculate perpendicular distance
        float dx = p2.x - p1.x;
        float dy = p2.y - p1.y;
        float len = std::sqrt(dx * dx + dy * dy);
        
        if (len == 0) return 0.5f;
        
        // Normalized direction
        dx /= len;
        dy /= len;
        
        // Point on line closest to mouse
        float t = ((mousePos.x - p1.x) * dx + (mousePos.y - p1.y) * dy);
        t = juce::jlimit(0.0f, len, t);
        
        juce::Point<float> closest(p1.x + dx * t, p1.y + dy * t);
        
        // Perpendicular distance (signed)
        float perpDist = (mousePos.x - closest.x) * (-dy) + (mousePos.y - closest.y) * dx;
        
        // Convert to curve parameter (0-1)
        float curveAmount = 0.5f + (perpDist / (len * 0.5f)) * 0.5f;
        return juce::jlimit(0.0f, 1.0f, curveAmount);
    }
    
    void notifyParametersChanged()
    {
        if (onParametersChanged)
            onParametersChanged(attack, decay, sustain, release, attackCurve, decayCurve, releaseCurve);
    }
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ADSREditor)
};

