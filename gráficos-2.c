#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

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

/* =========================================================================
 * VETOR 2D (Coordenadas de ecrã, UVs)
 * ========================================================================= */
typedef struct { float x, y; } Vetor2;
Vetor2 criar_vetor2(float x, float y);
Vetor2 somar_vetores2(Vetor2 a, Vetor2 b);
Vetor2 subtrair_vetores2(Vetor2 a, Vetor2 b);
Vetor2 multiplicar_vetor2_escalar(Vetor2 v, float escalar);
float calcular_produto_escalar2(Vetor2 a, Vetor2 b);
float calcular_produto_vetorial2(Vetor2 a, Vetor2 b); /* Determinante 2D (área com sinal) */
float calcular_comprimento2(Vetor2 v);
Vetor2 normalizar_vetor2(Vetor2 v);
Vetor2 interpolar_vetores2(Vetor2 início, Vetor2 fim, float fator);

/* =========================================================================
 * VETOR 3D (Posições, Normais, Direções)
 * ========================================================================= */
typedef struct { float x, y, z; } Vetor3;
Vetor3 criar_vetor3(float x, float y, float z);
Vetor3 somar_vetores3(Vetor3 a, Vetor3 b);
Vetor3 subtrair_vetores3(Vetor3 a, Vetor3 b);
Vetor3 negar_vetor3(Vetor3 v);
Vetor3 multiplicar_vetor3_escalar(Vetor3 v, float escalar);
Vetor3 multiplicar_vetores3_componente(Vetor3 a, Vetor3 b); /* Produto de Hadamard (útil para cores/luz) */
float calcular_produto_escalar3(Vetor3 a, Vetor3 b);
Vetor3 calcular_produto_vetorial3(Vetor3 a, Vetor3 b);
float calcular_comprimento_quadrado3(Vetor3 v);
float calcular_comprimento3(Vetor3 v);
Vetor3 normalizar_vetor3(Vetor3 v);
Vetor3 interpolar_vetores3(Vetor3 início, Vetor3 fim, float fator);
Vetor3 refletir_vetor3(Vetor3 incidência, Vetor3 normal);

/* =========================================================================
 * VETOR 4D (Coordenadas Homogéneas e Clip Space)
 * ========================================================================= */
typedef struct { float x, y, z, w; } Vetor4;
Vetor4 criar_vetor4(float x, float y, float z, float w);
Vetor4 converter_vetor3_para_vetor4(Vetor3 v, float w);
Vetor3 converter_vetor4_para_vetor3(Vetor4 v); /* Apenas descarta w */
Vetor3 dividir_perspetiva_vetor4(Vetor4 v);    /* Divide x, y, z por w (NDC) */
Vetor4 somar_vetores4(Vetor4 a, Vetor4 b);
Vetor4 subtrair_vetores4(Vetor4 a, Vetor4 b);
Vetor4 multiplicar_vetor4_escalar(Vetor4 v, float escalar);
float calcular_produto_escalar4(Vetor4 a, Vetor4 b);
Vetor4 interpolar_vetores4(Vetor4 início, Vetor4 fim, float fator);

/* Matriz 4x4 em ordem de linhas (row-major): m[linha][coluna] */
typedef struct {
    float m[4][4];
} Matriz4;

/* --- Construtores e Operações Fundamentais --- */
Matriz4 criar_matriz_nula(void);
Matriz4 criar_matriz_identidade(void);
Matriz4 transpor_matriz(Matriz4 m);
Matriz4 multiplicar_matrizes(Matriz4 a, Matriz4 b);
Vetor4 multiplicar_vetor_por_matriz(Vetor4 v, Matriz4 m);
Vetor3 transformar_ponto_por_matriz(Vetor3 ponto, Matriz4 m);
Vetor3 transformar_direção_por_matriz(Vetor3 direção, Matriz4 m);

/* --- Transformações de Modelo (World Space) --- */
Matriz4 criar_matriz_translação(Vetor3 deslocamento);
Matriz4 criar_matriz_escala(Vetor3 escala);
Matriz4 criar_matriz_rotação_x(float ângulo_radianos);
Matriz4 criar_matriz_rotação_y(float ângulo_radianos);
Matriz4 criar_matriz_rotação_z(float ângulo_radianos);
Matriz4 criar_matriz_rotação_eixo(Vetor3 eixo, float ângulo_radianos);

/* --- Câmara e Projeção (View & Clip Space) --- */
Matriz4 criar_matriz_câmara(Vetor3 posição, Vetor3 alvo, Vetor3 cima);
Matriz4 criar_matriz_projeção_perspetiva(float campo_visão_rad, float aspeto, float plano_próximo, float plano_distante);
Matriz4 criar_matriz_projeção_ortográfica(float esquerda, float direita, float baixo, float cima, float plano_próximo, float plano_distante);

typedef struct {
    uint32_t *píxeis;
    float *profundidade; /* Z-buffer no intervalo [0.0f, 1.0f] */
    int largura;
    int altura;
} Tela;

/* --- Ciclo de Vida e Memória --- */
Tela criar_tela(int largura, int altura);
void destruir_tela(Tela *tela);
bool redimensionar_tela(Tela *tela, int nova_largura, int nova_altura);

/* --- Limpeza Rápida de Buffers --- */
void limpar_tela(Tela *tela, uint32_t cor_rgba);
void limpar_profundidade(Tela *tela, float profundidade_máxima);
void limpar_tela_e_profundidade(Tela *tela, uint32_t cor_rgba);

/* --- Escrita e Leitura de Píxeis --- */
void desenhar_píxel(Tela *tela, int x, int y, uint32_t cor_rgba);
void desenhar_píxel_seguro(Tela *tela, int x, int y, uint32_t cor_rgba);
bool desenhar_píxel_com_profundidade(Tela *tela, int x, int y, float z, uint32_t cor_rgba);
uint32_t obter_cor_píxel(const Tela *tela, int x, int y);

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

/* =========================================================================
 * VETOR 2D
 * ========================================================================= */

Vetor2 criar_vetor2(float x, float y) {
    return (Vetor2){ .x = x, .y = y };
}

Vetor2 somar_vetores2(Vetor2 a, Vetor2 b) {
    return (Vetor2){ .x = a.x + b.x, .y = a.y + b.y };
}

Vetor2 subtrair_vetores2(Vetor2 a, Vetor2 b) {
    return (Vetor2){ .x = a.x - b.x, .y = a.y - b.y };
}

Vetor2 multiplicar_vetor2_escalar(Vetor2 v, float escalar) {
    return (Vetor2){ .x = v.x * escalar, .y = v.y * escalar };
}

float calcular_produto_escalar2(Vetor2 a, Vetor2 b) {
    return a.x * b.x + a.y * b.y;
}

float calcular_produto_vetorial2(Vetor2 a, Vetor2 b) {
    /* Essencial para rasterização: determina de que lado da aresta está um píxel */
    return a.x * b.y - a.y * b.x;
}

float calcular_comprimento2(Vetor2 v) {
    return calcular_raiz_quadrada(v.x * v.x + v.y * v.y);
}

Vetor2 normalizar_vetor2(Vetor2 v) {
    const float comprimento_quadrado = v.x * v.x + v.y * v.y;
    if (comprimento_quadrado < ÉPSILON) {
        return (Vetor2){ 0.0f, 0.0f };
    }
    const float inverso_comprimento = calcular_inverso_raiz_quadrada(comprimento_quadrado);
    return (Vetor2){ .x = v.x * inverso_comprimento, .y = v.y * inverso_comprimento };
}

Vetor2 interpolar_vetores2(Vetor2 início, Vetor2 fim, float fator) {
    return (Vetor2){
        .x = interpolar_linearmente(início.x, fim.x, fator),
        .y = interpolar_linearmente(início.y, fim.y, fator)
    };
}

/* =========================================================================
 * VETOR 3D
 * ========================================================================= */

Vetor3 criar_vetor3(float x, float y, float z) {
    return (Vetor3){ .x = x, .y = y, .z = z };
}

Vetor3 somar_vetores3(Vetor3 a, Vetor3 b) {
    return (Vetor3){ .x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z };
}

Vetor3 subtrair_vetores3(Vetor3 a, Vetor3 b) {
    return (Vetor3){ .x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z };
}

Vetor3 negar_vetor3(Vetor3 v) {
    return (Vetor3){ .x = -v.x, .y = -v.y, .z = -v.z };
}

Vetor3 multiplicar_vetor3_escalar(Vetor3 v, float escalar) {
    return (Vetor3){ .x = v.x * escalar, .y = v.y * escalar, .z = v.z * escalar };
}

Vetor3 multiplicar_vetores3_componente(Vetor3 a, Vetor3 b) {
    return (Vetor3){ .x = a.x * b.x, .y = a.y * b.y, .z = a.z * b.z };
}

float calcular_produto_escalar3(Vetor3 a, Vetor3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vetor3 calcular_produto_vetorial3(Vetor3 a, Vetor3 b) {
    return (Vetor3){
        .x = a.y * b.z - a.z * b.y,
        .y = a.z * b.x - a.x * b.z,
        .z = a.x * b.y - a.y * b.x
    };
}

float calcular_comprimento_quadrado3(Vetor3 v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

float calcular_comprimento3(Vetor3 v) {
    return calcular_raiz_quadrada(calcular_comprimento_quadrado3(v));
}

Vetor3 normalizar_vetor3(Vetor3 v) {
    const float comprimento_quadrado = calcular_comprimento_quadrado3(v);
    if (comprimento_quadrado < ÉPSILON) {
        return (Vetor3){ 0.0f, 0.0f, 0.0f };
    }
    const float inverso_comprimento = calcular_inverso_raiz_quadrada(comprimento_quadrado);
    return (Vetor3){
        .x = v.x * inverso_comprimento,
        .y = v.y * inverso_comprimento,
        .z = v.z * inverso_comprimento
    };
}

Vetor3 interpolar_vetores3(Vetor3 início, Vetor3 fim, float fator) {
    return (Vetor3){
        .x = interpolar_linearmente(início.x, fim.x, fator),
        .y = interpolar_linearmente(início.y, fim.y, fator),
        .z = interpolar_linearmente(início.z, fim.z, fator)
    };
}

Vetor3 refletir_vetor3(Vetor3 incidência, Vetor3 normal) {
    /* Fórmula: R = I - 2 * dot(I, N) * N (assume que 'normal' está normalizado) */
    const float fator = 2.0f * calcular_produto_escalar3(incidência, normal);
    return (Vetor3){
        .x = incidência.x - fator * normal.x,
        .y = incidência.y - fator * normal.y,
        .z = incidência.z - fator * normal.z
    };
}

/* =========================================================================
 * VETOR 4D
 * ========================================================================= */

Vetor4 criar_vetor4(float x, float y, float z, float w) {
    return (Vetor4){ .x = x, .y = y, .z = z, .w = w };
}

Vetor4 converter_vetor3_para_vetor4(Vetor3 v, float w) {
    return (Vetor4){ .x = v.x, .y = v.y, .z = v.z, .w = w };
}

Vetor3 converter_vetor4_para_vetor3(Vetor4 v) {
    return (Vetor3){ .x = v.x, .y = v.y, .z = v.z };
}

Vetor3 dividir_perspetiva_vetor4(Vetor4 v) {
    /* Evita divisão por zero se o vértice estiver exatamente no plano da câmara (w = 0) */
    if (calcular_valor_absoluto(v.w) < ÉPSILON) {
        return (Vetor3){ 0.0f, 0.0f, 0.0f };
    }
    const float inverso_w = 1.0f / v.w;
    return (Vetor3){
        .x = v.x * inverso_w,
        .y = v.y * inverso_w,
        .z = v.z * inverso_w
    };
}

Vetor4 somar_vetores4(Vetor4 a, Vetor4 b) {
    return (Vetor4){ .x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z, .w = a.w + b.w };
}

Vetor4 subtrair_vetores4(Vetor4 a, Vetor4 b) {
    return (Vetor4){ .x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z, .w = a.w - b.w };
}

Vetor4 multiplicar_vetor4_escalar(Vetor4 v, float escalar) {
    return (Vetor4){ .x = v.x * escalar, .y = v.y * escalar, .z = v.z * escalar, .w = v.w * escalar };
}

float calcular_produto_escalar4(Vetor4 a, Vetor4 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

Vetor4 interpolar_vetores4(Vetor4 início, Vetor4 fim, float fator) {
    /* Crucial para o algoritmo de recorte (clipping) Sutherland-Hodgman no Clip Space */
    return (Vetor4){
        .x = interpolar_linearmente(início.x, fim.x, fator),
        .y = interpolar_linearmente(início.y, fim.y, fator),
        .z = interpolar_linearmente(início.z, fim.z, fator),
        .w = interpolar_linearmente(início.w, fim.w, fator)
    };
}

/* =========================================================================
 * CONSTRUTORES E OPERAÇÕES FUNDAMENTAIS
 * ========================================================================= */

Matriz4 criar_matriz_nula(void) {
    return (Matriz4){ .m = { { 0 } } };
}

Matriz4 criar_matriz_identidade(void) {
    return (Matriz4){
        .m = {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        }
    };
}

Matriz4 transpor_matriz(Matriz4 m) {
    Matriz4 resultado;
    for (int linha = 0; linha < 4; ++linha) {
        for (int coluna = 0; coluna < 4; ++coluna) {
            resultado.m[linha][coluna] = m.m[coluna][linha];
        }
    }
    return resultado;
}

Matriz4 multiplicar_matrizes(Matriz4 a, Matriz4 b) {
    Matriz4 resultado;
    for (int i = 0; i < 4; ++i) {
        const float a0 = a.m[i][0];
        const float a1 = a.m[i][1];
        const float a2 = a.m[i][2];
        const float a3 = a.m[i][3];

        resultado.m[i][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0] + a3 * b.m[3][0];
        resultado.m[i][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1] + a3 * b.m[3][1];
        resultado.m[i][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2] + a3 * b.m[3][2];
        resultado.m[i][3] = a0 * b.m[0][3] + a1 * b.m[1][3] + a2 * b.m[2][3] + a3 * b.m[3][3];
    }
    return resultado;
}

Vetor4 multiplicar_vetor_por_matriz(Vetor4 v, Matriz4 m) {
    /* Multiplicação vetor-linha à esquerda: v * M */
    return (Vetor4){
        .x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + v.w * m.m[3][0],
        .y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + v.w * m.m[3][1],
        .z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + v.w * m.m[3][2],
        .w = v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + v.w * m.m[3][3]
    };
}

Vetor3 transformar_ponto_por_matriz(Vetor3 ponto, Matriz4 m) {
    /* Assume w = 1.0f (aplica translação, rotação e escala) */
    return (Vetor3){
        .x = ponto.x * m.m[0][0] + ponto.y * m.m[1][0] + ponto.z * m.m[2][0] + m.m[3][0],
        .y = ponto.x * m.m[0][1] + ponto.y * m.m[1][1] + ponto.z * m.m[2][1] + m.m[3][1],
        .z = ponto.x * m.m[0][2] + ponto.y * m.m[1][2] + ponto.z * m.m[2][2] + m.m[3][2]
    };
}

Vetor3 transformar_direção_por_matriz(Vetor3 direção, Matriz4 m) {
    /* Assume w = 0.0f (ignora translação; ideal para vetores normais sem escala não uniforme) */
    return (Vetor3){
        .x = direção.x * m.m[0][0] + direção.y * m.m[1][0] + direção.z * m.m[2][0],
        .y = direção.x * m.m[0][1] + direção.y * m.m[1][1] + direção.z * m.m[2][1],
        .z = direção.x * m.m[0][2] + direção.y * m.m[1][2] + direção.z * m.m[2][2]
    };
}

/* =========================================================================
 * TRANSFORMAÇÕES DE MODELO
 * ========================================================================= */

Matriz4 criar_matriz_translação(Vetor3 deslocamento) {
    return (Matriz4){
        .m = {
            { 1.0f,           0.0f,           0.0f,           0.0f },
            { 0.0f,           1.0f,           0.0f,           0.0f },
            { 0.0f,           0.0f,           1.0f,           0.0f },
            { deslocamento.x, deslocamento.y, deslocamento.z, 1.0f }
        }
    };
}

Matriz4 criar_matriz_escala(Vetor3 escala) {
    return (Matriz4){
        .m = {
            { escala.x, 0.0f,     0.0f,     0.0f },
            { 0.0f,     escala.y, 0.0f,     0.0f },
            { 0.0f,     0.0f,     escala.z, 0.0f },
            { 0.0f,     0.0f,     0.0f,     1.0f }
        }
    };
}

Matriz4 criar_matriz_rotação_x(float ângulo_radianos) {
    float s, c;
    calcular_seno_cosseno(ângulo_radianos, &s, &c);

    return (Matriz4){
        .m = {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, c,    s,    0.0f },
            { 0.0f, -s,   c,    0.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        }
    };
}

Matriz4 criar_matriz_rotação_y(float ângulo_radianos) {
    float s, c;
    calcular_seno_cosseno(ângulo_radianos, &s, &c);

    return (Matriz4){
        .m = {
            { c,    0.0f, -s,   0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { s,    0.0f, c,    0.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        }
    };
}

Matriz4 criar_matriz_rotação_z(float ângulo_radianos) {
    float s, c;
    calcular_seno_cosseno(ângulo_radianos, &s, &c);

    return (Matriz4){
        .m = {
            { c,    s,    0.0f, 0.0f },
            { -s,   c,    0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        }
    };
}

Matriz4 criar_matriz_rotação_eixo(Vetor3 eixo, float ângulo_radianos) {
    /* Fórmula de Rodrigues para rotação em torno de um eixo arbitrário */
    const Vetor3 u = normalizar_vetor3(eixo);
    float s, c;
    calcular_seno_cosseno(ângulo_radianos, &s, &c);
    const float t = 1.0f - c;

    return (Matriz4){
        .m = {
            { t * u.x * u.x + c,       t * u.x * u.y + s * u.z, t * u.x * u.z - s * u.y, 0.0f },
            { t * u.x * u.y - s * u.z, t * u.y * u.y + c,       t * u.y * u.z + s * u.x, 0.0f },
            { t * u.x * u.z + s * u.y, t * u.y * u.z - s * u.x, t * u.z * u.z + c,       0.0f },
            { 0.0f,                    0.0f,                    0.0f,                    1.0f }
        }
    };
}

/* =========================================================================
 * CÂMARA E PROJEÇÃO (Sistema da Mão Direita, Z em)
 * ========================================================================= */

Matriz4 criar_matriz_câmara(Vetor3 posição, Vetor3 alvo, Vetor3 cima) {
    /* Eixo Z da câmara aponta para trás do alvo (mão direita) */
    const Vetor3 frente = normalizar_vetor3(subtrair_vetores3(posição, alvo));
    const Vetor3 direita = normalizar_vetor3(calcular_produto_vetorial3(cima, frente));
    const Vetor3 cima_real = calcular_produto_vetorial3(frente, direita);

    return (Matriz4){
        .m = {
            { direita.x, cima_real.x, frente.x, 0.0f },
            { direita.y, cima_real.y, frente.y, 0.0f },
            { direita.z, cima_real.z, frente.z, 0.0f },
            {
                -calcular_produto_escalar3(direita, posição),
                -calcular_produto_escalar3(cima_real, posição),
                -calcular_produto_escalar3(frente, posição),
                1.0f
            }
        }
    };
}

Matriz4 criar_matriz_projeção_perspetiva(float campo_visão_rad, float aspeto, float plano_próximo, float plano_distante) {
    const float tangente_meio_fov = calcular_tangente(campo_visão_rad * 0.5f);
    const float f = 1.0f / tangente_meio_fov;
    const float intervalo_z = plano_próximo - plano_distante;

    Matriz4 resultado = criar_matriz_nula();
    resultado.m[0][0] = f / aspeto;
    resultado.m[1][1] = f;
    resultado.m[2][2] = plano_distante / intervalo_z;
    resultado.m[2][3] = -1.0f; /* Copia -z para w para a divisão perspetiva */
    resultado.m[3][2] = (plano_próximo * plano_distante) / intervalo_z;

    return resultado;
}

Matriz4 criar_matriz_projeção_ortográfica(float esquerda, float direita, float baixo, float cima, float plano_próximo, float plano_distante) {
    const float inv_largura = 1.0f / (direita - esquerda);
    const float inv_altura = 1.0f / (cima - baixo);
    const float inv_profundidade = 1.0f / (plano_próximo - plano_distante);

    Matriz4 resultado = criar_matriz_identidade();
    resultado.m[0][0] = 2.0f * inv_largura;
    resultado.m[1][1] = 2.0f * inv_altura;
    resultado.m[2][2] = inv_profundidade;
    resultado.m[3][0] = -(direita + esquerda) * inv_largura;
    resultado.m[3][1] = -(cima + baixo) * inv_altura;
    resultado.m[3][2] = plano_próximo * inv_profundidade;

    return resultado;
}

/* =========================================================================
 * CICLO DE VIDA E MEMÓRIA
 * ========================================================================= */

Tela criar_tela(int largura, int altura) {
    Tela tela = {
        .píxeis = nullptr,
        .profundidade = nullptr,
        .largura = 0,
        .altura = 0
    };

    if (largura <= 0 || altura <= 0) {
        return tela;
    }

    const size_t total_píxeis = (size_t)largura * (size_t)altura;
    const size_t tamanho_píxeis = total_píxeis * sizeof(uint32_t);
    const size_t tamanho_profundidade = total_píxeis * sizeof(float);

    /* Alocação única contígua: primeiro os píxeis, logo a seguir o Z-buffer.
     * Ambos têm alinhamento de 4 bytes, pelo que não há problemas de alinhamento. */
    uint8_t *bloco_memória = malloc(tamanho_píxeis + tamanho_profundidade);
    if (!bloco_memória) {
        return tela;
    }

    tela.píxeis = (uint32_t *)bloco_memória;
    tela.profundidade = (float *)(bloco_memória + tamanho_píxeis);
    tela.largura = largura;
    tela.altura = altura;

    limpar_tela_e_profundidade(&tela, 0x000000FFu);
    return tela;
}

void destruir_tela(Tela *tela) {
    if (!tela) return;

    /* Como foi feita uma alocação única, libertar 'píxeis' liberta tudo */
    free(tela->píxeis);
    tela->píxeis = nullptr;
    tela->profundidade = nullptr;
    tela->largura = 0;
    tela->altura = 0;
}

bool redimensionar_tela(Tela *tela, int nova_largura, int nova_altura) {
    if (!tela || nova_largura <= 0 || nova_altura <= 0) {
        return false;
    }

    if (tela->largura == nova_largura && tela->altura == nova_altura) {
        return true;
    }

    Tela nova_tela = criar_tela(nova_largura, nova_altura);
    if (!nova_tela.píxeis) {
        return false;
    }

    destruir_tela(tela);
    *tela = nova_tela;
    return true;
}

/* =========================================================================
 * LIMPEZA RÁPIDA DE BUFFERS
 * ========================================================================= */

void limpar_tela(Tela *tela, uint32_t cor_rgba) {
    if (!tela || !tela->píxeis) return;

    const size_t total_píxeis = (size_t)tela->largura * (size_t)tela->altura;
    uint32_t *restrict destino = tela->píxeis;

    /* Ciclo simples: com -O3 o compilador vetoriza automaticamente com SIMD (SSE/AVX) */
    for (size_t i = 0; i < total_píxeis; ++i) {
        destino[i] = cor_rgba;
    }
}

void limpar_profundidade(Tela *tela, float profundidade_máxima) {
    if (!tela || !tela->profundidade) return;

    const size_t total_píxeis = (size_t)tela->largura * (size_t)tela->altura;
    float *restrict destino = tela->profundidade;

    for (size_t i = 0; i < total_píxeis; ++i) {
        destino[i] = profundidade_máxima;
    }
}

void limpar_tela_e_profundidade(Tela *tela, uint32_t cor_rgba) {
    limpar_tela(tela, cor_rgba);
    limpar_profundidade(tela, 1.0f);
}

/* =========================================================================
 * ESCRITA E LEITURA DE PÍXEIS
 * ========================================================================= */

void desenhar_píxel(Tela *tela, int x, int y, uint32_t cor_rgba) {
    /* Versão sem verificação de limites para ciclos internos críticos já recortados */
    tela->píxeis[(size_t)y * (size_t)tela->largura + (size_t)x] = cor_rgba;
}

void desenhar_píxel_seguro(Tela *tela, int x, int y, uint32_t cor_rgba) {
    /* Truque clássico: conversão para unsigned verifica simultaneamente >= 0 e < limite */
    if ((unsigned)x < (unsigned)tela->largura && (unsigned)y < (unsigned)tela->altura) {
        tela->píxeis[(size_t)y * (size_t)tela->largura + (size_t)x] = cor_rgba;
    }
}

bool desenhar_píxel_com_profundidade(Tela *tela, int x, int y, float z, uint32_t cor_rgba) {
    if ((unsigned)x >= (unsigned)tela->largura || (unsigned)y >= (unsigned)tela->altura) {
        return false;
    }

    const size_t índice = (size_t)y * (size_t)tela->largura + (size_t)x;

    /* Teste de profundidade (Z-test): menor valor significa mais perto da câmara */
    if (z < tela->profundidade[índice]) {
        tela->profundidade[índice] = z;
        tela->píxeis[índice] = cor_rgba;
        return true;
    }

    return false;
}

uint32_t obter_cor_píxel(const Tela *tela, int x, int y) {
    if ((unsigned)x >= (unsigned)tela->largura || (unsigned)y >= (unsigned)tela->altura) {
        return 0x00000000u;
    }
    return tela->píxeis[(size_t)y * (size_t)tela->largura + (size_t)x];
}

int main() {
    return 0;
}
