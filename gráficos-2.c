#include <stdint.h>
#include <stddef.h>

#define PI 3.14159265358979323846f
#define DOIS_PI 6.28318530717958647692f
#define MEIO_PI 1.57079632679489661923f
#define INV_DOIS_PI 0.15915494309189533577f
#define ÉPSILON 1e-6f

/* --- Funções Escalares Básicas --- */
float calcular_valor_absoluto(float valor);
float obter_mínimo(float a, float b);
float obter_máximo(float a, float b);
float limitar_valor(float valor, float mínimo, float máximo);
float interpolar_linearmente(float início, float fim, float fator);

/* --- Raízes e Potências --- */
float calcular_raiz_quadrada(float valor);
float calcular_inverso_raiz_quadrada(float valor);

/* --- Trigonometria (Radianos) --- */
float normalizar_ângulo_radianos(float radianos);
float calcular_seno(float radianos);
float calcular_cosseno(float radianos);
void calcular_seno_cosseno(float radianos, float *seno, float *cosseno);
float calcular_tangente(float radianos);

typedef struct { float x, y; } Vetor2;
typedef struct { float x, y, z; } Vetor3;
typedef struct { float x, y, z, w; } Vetor4;

/* Matriz 4x4 em ordem de linhas (row-major): m[linha][coluna] */
typedef struct { float m[4][4]; } Matriz4;

typedef struct {
    uint32_t *píxeis;
    float *profundidade; /* Z-buffer */
    int largura;
    int altura;
} Tela;

typedef struct {
    Vetor3 posição;
    Vetor3 normal;
    Vetor2 uv;
    uint32_t cor;
} Vértice;

typedef struct {
    uint32_t *píxeis;
    int largura;
    int altura;
} Textura;

/* =========================================================================
 * FUNÇÕES ESCALARES BÁSICAS
 * ========================================================================= */

float calcular_valor_absoluto(float valor) {
    /* Manipulação de bits IEEE 754: limpa o bit de sinal (bit 31) */
    union {
        float f;
        uint32_t u;
    } conversor = { .f = valor };
    
    conversor.u &= 0x7FFFFFFFu;
    return conversor.f;
}

float obter_mínimo(float a, float b) {
    return (a < b) ? a : b;
}

float obter_máximo(float a, float b) {
    return (a > b) ? a : b;
}

float limitar_valor(float valor, float mínimo, float máximo) {
    const float temp = (valor < mínimo) ? mínimo : valor;
    return (temp > máximo) ? máximo : temp;
}

float interpolar_linearmente(float início, float fim, float fator) {
    /* Forma fma-friendly (Fused Multiply-Add) para maior precisão */
    return início + fator * (fim - início);
}

/* =========================================================================
 * RAÍZES E POTÊNCIAS
 * ========================================================================= */

float calcular_raiz_quadrada(float valor) {
    if (valor <= 0.0f) return 0.0f;

    /* Estimativa inicial via manipulação de expoente IEEE 754 */
    union {
        float f;
        uint32_t u;
    } estimativa = { .f = valor };

    estimativa.u = (1 << 29) + (estimativa.u >> 1) - (1 << 22);

    /* Três iterações de Newton-Raphson garantem precisão total de float (24 bits) */
    float x = estimativa.f;
    x = 0.5f * (x + valor / x);
    x = 0.5f * (x + valor / x);
    x = 0.5f * (x + valor / x);

    return x;
}

float calcular_inverso_raiz_quadrada(float valor) {
    if (valor <= 0.0f) return 0.0f;

    /* Algoritmo clássico de Quake III adaptado para C23 sem undefined behavior */
    const float metade = 0.5f * valor;
    union {
        float f;
        uint32_t u;
    } conversor = { .f = valor };

    conversor.u = 0x5F375A86u - (conversor.u >> 1);
    float x = conversor.f;

    /* Duas iterações de Newton-Raphson para alta precisão na normalização de vetores */
    x = x * (1.5f - (metade * x * x));
    x = x * (1.5f - (metade * x * x));

    return x;
}

/* =========================================================================
 * TRIGONOMETRIA (RADIANOS)
 * ========================================================================= */

float normalizar_ângulo_radianos(float radianos) {
    /* Reduz o ângulo para o intervalo [-PI, PI] sem usar fmod() */
    float ciclos = radianos * INV_DOIS_PI;
    
    /* Arredondamento para o inteiro mais próximo sem roundf() */
    int32_t múltiplos = (int32_t)(ciclos + (ciclos >= 0.0f ? 0.5f : -0.5f));
    return radianos - (float)múltiplos * DOIS_PI;
}

float calcular_seno(float radianos) {
    float x = normalizar_ângulo_radianos(radianos);

    /* Simetria para trazer x ao intervalo [-PI/2, PI/2] onde o polinómio é exato */
    if (x > MEIO_PI) {
        x = PI - x;
    } else if (x < -MEIO_PI) {
        x = -PI - x;
    }

    /* Série de Taylor / Minimax de 7.º grau para sin(x): x - x³/3! + x⁵/5! - x⁷/7! */
    const float x2 = x * x;
    return x * (1.0f - x2 * (0.16666667f - x2 * (0.0083333338f - x2 * 0.0001984127f)));
}

float calcular_cosseno(float radianos) {
    /* cos(x) = sin(x + PI/2) */
    return calcular_seno(radianos + MEIO_PI);
}

void calcular_seno_cosseno(float radianos, float *seno, float *cosseno) {
    /* Útil para matrizes de rotação, evitando normalizar o ângulo duas vezes */
    float x = normalizar_ângulo_radianos(radianos);

    /* Cálculo do Seno */
    float xs = x;
    if (xs > MEIO_PI) xs = PI - xs;
    else if (xs < -MEIO_PI) xs = -PI - xs;
    
    const float xs2 = xs * xs;
    *seno = xs * (1.0f - xs2 * (0.16666667f - xs2 * (0.0083333338f - xs2 * 0.0001984127f)));

    /* Cálculo do Cosseno via identidade cos(x) = sin(x + PI/2) */
    float xc = x + MEIO_PI;
    if (xc > PI) xc -= DOIS_PI;
    if (xc > MEIO_PI) xc = PI - xc;
    else if (xc < -MEIO_PI) xc = -PI - xc;

    const float xc2 = xc * xc;
    *cosseno = xc * (1.0f - xc2 * (0.16666667f - xc2 * (0.0083333338f - xc2 * 0.0001984127f)));
}

float calcular_tangente(float radianos) {
    float s, c;
    calcular_seno_cosseno(radianos, &s, &c);

    /* Proteção contra divisão por zero perto das assíntotas (PI/2, -PI/2) */
    if (calcular_valor_absoluto(c) < ÉPSILON) {
        return (s >= 0.0f) ? 1e6f : -1e6f;
    }

    return s / c;
}

int main() {
    return 0;
}
