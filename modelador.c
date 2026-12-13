#include <stdint.h>

constexpr double PI = 3.14159265358979323846;
constexpr double DOIS_PI = 6.28318530717958647692;
constexpr double MEIO_PI = 1.57079632679489661923;
constexpr float  ÉPSILON = 1e-6f;

/* Funções escalares básicas */
float  matemática_absoluto(float x);
float  matemática_mínimo(float a, float b);
float  matemática_máximo(float a, float b);
float  matemática_limitar(float valor, float mínimo, float máximo);
int32_t matemática_chão(float x);
int32_t matemática_teto(float x);

/* Raízes e potências */
float  matemática_raiz_quadrada(float x);
float  matemática_inverso_raiz_quadrada(float x);

/* Trigonometria (radianos) */
float  matemática_normalizar_ângulo(float radianos);
float  matemática_seno(float radianos);
float  matemática_cosseno(float radianos);
float  matemática_tangente(float radianos);

float matemática_absoluto(float x) {
    return x < 0.0f ? -x : x;
}

float matemática_mínimo(float a, float b) {
    return a < b ? a : b;
}

float matemática_máximo(float a, float b) {
    return a > b ? a : b;
}

float matemática_limitar(float valor, float mínimo, float máximo) {
    if (valor < mínimo) return mínimo;
    if (valor > máximo) return máximo;
    return valor;
}

int32_t matemática_chão(float x) {
    int32_t i = (int32_t)x;
    return (x < (float)i) ? (i - 1) : i;
}

int32_t matemática_teto(float x) {
    int32_t i = (int32_t)x;
    return (x > (float)i) ? (i + 1) : i;
}

float matemática_raiz_quadrada(float x) {
    if (x <= 0.0f) return 0.0f;
    
    union {
        float f;
        uint32_t u;
    } conversor = { .f = x };

    conversor.u = (conversor.u >> 1) + 0x1FC00000u;
    float estimativa = conversor.f;

    /* 3 iterações de Newton-Raphson garantem precisão total de float */
    estimativa = 0.5f * (estimativa + x / estimativa);
    estimativa = 0.5f * (estimativa + x / estimativa);
    estimativa = 0.5f * (estimativa + x / estimativa);
    
    return estimativa;
}

float matemática_inverso_raiz_quadrada(float x) {
    if (x <= 0.0f) return 0.0f;
    return 1.0f / matemática_raiz_quadrada(x);
}

float matemática_normalizar_ângulo(float radianos) {
    /* Reduz o ângulo para o intervalo [-PI, PI] para maximizar a precisão da série de Taylor */
    double ângulo = (double)radianos;
    int64_t voltas = (int64_t)(ângulo / DOIS_PI);
    ângulo -= (double)voltas * DOIS_PI;
    
    if (ângulo > PI) {
        ângulo -= DOIS_PI;
    } else if (ângulo < -PI) {
        ângulo += DOIS_PI;
    }
    return (float)ângulo;
}

float matemática_seno(float radianos) {
    float x = matemática_normalizar_ângulo(radianos);
    
    /* Simetria para manter |x| <= PI/2, onde a série converge muito rápido */
    if (x > (float)MEIO_PI) {
        x = (float)PI - x;
    } else if (x < -(float)MEIO_PI) {
        x = -(float)PI - x;
    }

    /* Polinómio de Taylor de 9º grau: x - x^3/3! + x^5/5! - x^7/7! + x^9/9! */
    float x2 = x * x;
    return x * (1.0f - x2 * (1.0f / 6.0f - x2 * (1.0f / 120.0f - x2 * (1.0f / 5040.0f - x2 / 362880.0f))));
}

float matemática_cosseno(float radianos) {
    return matemática_seno(radianos + (float)MEIO_PI);
}

float matemática_tangente(float radianos) {
    float cos_val = matemática_cosseno(radianos);
    if (matemática_absoluto(cos_val) < ÉPSILON) {
        return cos_val >= 0.0f ? 1e30f : -1e30f;
    }
    return matemática_seno(radianos) / cos_val;
}
