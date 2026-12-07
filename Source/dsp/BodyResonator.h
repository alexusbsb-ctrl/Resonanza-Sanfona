#pragma once
#include "DspUtil.h"
#include <algorithm>
namespace rs {
// Caixa de madeira + grade: banco de ressonancias formantes e pequena reverberacao de caixa (estereo).
class BodyResonator {
public:
    void prepare (float sr) {
        // Formantes suaves da caixa. Qs moderados evitam ressonancias longas.
        static const float f[nb] = { 180, 420, 950, 1850, 3100, 4700 };
        static const float q[nb] = { 1.4f, 1.6f, 1.8f, 2.0f, 2.0f, 1.8f };
        for (int i = 0; i < nb; ++i) {
            bL[i].setBandpass (f[i], q[i], sr);
            bR[i].setBandpass (f[i] * 1.015f, q[i], sr);
            bL[i].reset();
            bR[i].reset();
        }
        grille.setCutoff (6500.0f, sr);
        grille.reset();
    }

    void setAmount (float a) { amt = std::clamp (a, 0.0f, 1.0f); }

    void process (float in, float& outL, float& outR) noexcept {
        // Coloração curta e controlada: sem linhas de atraso ou realimentacao,
        // que eram a origem do efeito de eco audivel.
        static const float g[nb] = { 0.55f, 0.45f, 0.32f, 0.22f, 0.14f, 0.08f };
        float rl = 0.0f, rr = 0.0f;
        for (int i = 0; i < nb; ++i) {
            rl += g[i] * bL[i].process (in);
            rr += g[i] * bR[i].process (in);
        }

        const float dry = grille.process (in);
        const float color = 0.22f * amt;
        outL = sanitize (dry + color * rl);
        outR = sanitize (dry + color * rr);
    }

private:
    static constexpr int nb = 6;
    Biquad bL[nb], bR[nb];
    OnePole grille;
    float amt = 0.20f;
};
}
