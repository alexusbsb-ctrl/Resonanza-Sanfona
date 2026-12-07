#pragma once
#include <array>
// Each register = set of reeds: octave offset (semitones) and detune multiplier (in units of the Musette param).
struct ReedDef { float semitones; float detuneSign; float gain; };
struct Register { const char* name; int count; std::array<ReedDef, 4> reeds; float brightness; };
static const std::array<Register, 5> kRegisters {{
  { "Bandoneon", 2, {{ {-12, 0, 0.8f}, {0, 0, 0.7f}, {}, {} }}, 0.6f },
  { "Musette",   3, {{ {0, -1, 0.6f}, {0, 0, 0.6f}, {0, 1, 0.6f}, {} }}, 0.8f },
  { "Master",    4, {{ {-12, 0, 0.6f}, {0, 0, 0.6f}, {0, 1, 0.5f}, {12, 0, 0.4f} }}, 1.0f },
  { "Clarinete", 1, {{ {0, 0, 1.0f}, {}, {}, {} }}, 0.5f },
  { "Violino",   2, {{ {0, 0, 0.7f}, {0, 1, 0.7f}, {}, {} }}, 0.9f },
}};
