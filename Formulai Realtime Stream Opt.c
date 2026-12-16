/*
 * FormülAI-StreamPace: Gerçek Zamanlı Yayın (WebRTC / SRT / QUIC / SFU) Altyapı Optimizasyonu
 * 0-expf Sürekli-Zamanlı EWMA + Rasyonel Kuyruk-Sönümlü Bitrate Pacing
 * Derleme: gcc -O3 -march=native -shared -fPIC formulai_realtime_stream_opt.c -o libformulai_stream.so
 */
#include <stddef.h>

#define FORMULAI_DECAY_C2 0.56651086f
#define FORMULAI_DECAY_C3 0.00000000f
#define FORMULAI_DECAY_C4 0.13916738f

static inline float formulai_fast_decay(float dt_over_tau) {
    float u = dt_over_tau < 0.0f ? 0.0f : dt_over_tau;
    float u2 = u * u;
    return 1.0f / (1.0f + u + u2 * (FORMULAI_DECAY_C2 + u * (FORMULAI_DECAY_C3 + u * FORMULAI_DECAY_C4)));
}

typedef struct {
    float rtt_ewma_ms;
    float jitter_ewma_ms;
    float target_bitrate_mbps;
} FormulaiStreamState;

void formulai_stream_on_packet(
    FormulaiStreamState *st,
    float measured_rtt_ms,
    float queue_delay_ms,
    float loss_ratio,
    float dt_sec
) {
    float alpha = formulai_fast_decay(dt_sec / 0.15f);
    st->rtt_ewma_ms = alpha * st->rtt_ewma_ms + (1.0f - alpha) * measured_rtt_ms;
    float q_over = queue_delay_ms > 18.0f ? (queue_delay_ms - 18.0f) : 0.0f;
    float brake = 1.0f / (1.0f + 0.018f * q_over * q_over + 25.0f * loss_ratio);
    float rate = st->target_bitrate_mbps;
    rate = rate * (0.992f + 0.014f * brake) - 0.18f * (1.0f - brake) * rate * (dt_sec * 10.0f);
    if (rate < 1.5f) rate = 1.5f;
    if (rate > 20.0f) rate = 20.0f;
    st->target_bitrate_mbps = rate;
}