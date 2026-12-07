#pragma once
#include "DspUtil.h"
namespace rs {
// Palheta livre de sanfona: a lingueta vibra pela fenda e corta o fluxo de ar em pulsos.
// A amplitude da lingueta cresce com a pressao do fole (partida natural); o ar so passa
// quando a lingueta sai da fenda, o que gera a serie rica de harmonicos (timbre anasalado).
class Reed {
public:
    void prepare (float sampleRate) { sr = sampleRate; reset(); }
    void reset() { phase = 0; amp = 0; dc = 0; lp = 0; }
    void setFrequency (float f) {
        inc = f / sr;
        // tempo de partida da palheta: graves demoram mais (~25 ms) que agudos (~6 ms)
        float tau = 0.006f + 0.02f * std::fmin (1.0f, 110.0f / f);
        ampRate = 1.0f - std::exp (-1.0f / (tau * sr));
        // suaviza so o extremo agudo para evitar aliasing
        lpA = std::exp (-2.0f * kPi * std::fmin (12000.0f, sr * 0.42f) / sr);
    }
    float process (float pressure) noexcept {
        phase += inc; if (phase >= 1.0f) phase -= 1.0f;
        amp = sanitize (amp + ampRate * (pressure - amp));
        float x = amp * std::sin (2.0f * kPi * phase);
        // fenda: abertura so quando a lingueta passa da folga; lado de entrada abre mais
        constexpr float gap = 0.78f;
        float ax = std::fabs (x);
        float open = ax > gap * amp ? (ax - gap * amp) : 0.0f;
        if (x < 0) open *= 0.6f;
        float flow = open * std::sqrt (std::fmax (pressure, 0.0f));
        flow = flow / (1.0f + 0.6f * flow); // saturacao do jato de ar
        lp = sanitize (flow + lpA * (lp - flow));
        dc = sanitize (dc + 0.0008f * (lp - dc));
        return 5.0f * (lp - dc);
    }
private:
    float sr = 44100, inc = 0.01f, phase = 0, amp = 0, ampRate = 0.01f, dc = 0, lp = 0, lpA = 0;
};
}
