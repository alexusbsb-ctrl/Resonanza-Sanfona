#pragma once
#include "DspUtil.h"
namespace rs {
// Caixa de madeira + grade: poucos formantes largos e curtos, sem linhas de atraso (sem eco).
class BodyResonator {
public:
    void prepare (float sr) {
        static const float f[nb] = { 250, 1100, 2800 };
        static const float q[nb] = { 0.9f, 1.0f, 1.1f };
        for (int i = 0; i < nb; ++i) { bL[i].setBandpass (f[i], q[i], sr); bR[i].setBandpass (f[i] * 1.06f, q[i], sr); }
        grilleL.setCutoff (7500.0f, sr); grilleR.setCutoff (6800.0f, sr);
    }
    void setAmount (float a) { amt = a; }
    void process (float in, float& outL, float& outR) noexcept {
        static const float g[nb] = { 0.5f, 0.6f, 0.35f };
        float rl = 0, rr = 0;
        for (int i = 0; i < nb; ++i) { rl += g[i] * bL[i].process (in); rr += g[i] * bR[i].process (in); }
        outL = grilleL.process (in + amt * rl);
        outR = grilleR.process (in + amt * rr);
    }
private:
    static constexpr int nb = 3;
    Biquad bL[nb], bR[nb]; OnePole grilleL, grilleR; float amt = 0.3f;
};
}
