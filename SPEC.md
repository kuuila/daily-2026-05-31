# Bak-Sneppen Model (演化临界模型)

## 1. Project Overview

- **Project Name**: bak-sneppen
- **Type**: Self-Organized Criticality (SOC) simulation
- **Core Functionality**: Simulates biological evolution through a minimal model where species with lowest fitness get replaced, producing avalanche dynamics and power-law distributions
- **Target**: C++17 + SFML 2.6
- **Philosophy**: 一粒沙的灭绝能摧毁整个生态系统 —— 蝴蝶效应的生物学版本

## 2. Scientific Background

**Bak-Sneppen Model (1993)**:
- N species arranged on a 1D chain (periodic boundary)
- Each species has a "fitness" value ∈ [0,1]
- At each step, the species with lowest fitness is replaced
- New fitness is random, neighbors also get perturbation
- Avalanches propagate through the system

**Key Features**:
- Self-organized criticality emerges naturally
- Power-law avalanche distribution
- Critical threshold ≈ 0.03302
- "Evolution operates at the edge of chaos"

## 3. Visual Specification

**Theme**: Dark biological / evolution aesthetic
- Background: Deep forest black (#0a0f0a)
- Species: Small organisms with fitness-based glow
- Avalanche: Cascade effect in green/amber
- Stats panel: Minimalist terminal style

**Layout**:
- Main canvas: Species chain visualization
- Avalanche counter: Real-time avalanche size
- Histogram: Log-log plot of avalanche distribution
- Fitness bar: Distribution of current fitness values

**Color Palette**:
- Low fitness: Red (#ff3333)
- Medium fitness: Yellow (#ffcc00)
- High fitness: Green (#00ff66)
- Avalanche highlight: White pulse (#ffffff)
- Background: #0a0f0a
- Text: #00ff66 (terminal green)

## 4. Simulation Specification

**Parameters**:
- N = 200 species (1D chain)
- Initial fitness: random [0,1]
- Perturbation radius: 1 (neighbors)
- Random new fitness: uniform [0,1]
- Max iterations: 100,000+

**Metrics**:
- Avalanche size s (number of replacements in one "event")
- Average fitness ⟨f⟩
- Species turnover rate
- Histogram of log(s) vs log(frequency)

**Avalanche Detection**:
- When lowest fitness < threshold → start avalanche
- Continue until all species > threshold
- Record avalanche size

## 5. Interaction Specification

**Controls**:
- SPACE: Pause/Resume simulation
- R: Reset simulation
- +/-: Adjust simulation speed
- H: Toggle histogram
- Mouse hover: Show species fitness tooltip

**Display Modes**:
- Chain mode: Species as colored dots
- Wave mode: Avalanche propagation as wave

## 6. Acceptance Criteria

1. ✅ 1D species chain renders with fitness-based coloring
2. ✅ Avalanche dynamics visible as cascade events
3. ✅ Power-law histogram appears in log-log scale
4. ✅ Statistics panel shows avg fitness, total avalanches, largest avalanche
5. ✅ Keyboard controls functional (pause/reset/speed/histogram)
6. ✅ Stable 60fps with 200 species
7. ✅ No memory leaks over 100k iterations
