#include <SDL3/SDL.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// ============================================================================
// 1. ESTRUTURAS DE DADOS (Row-Major, Radianos, RGBA)
// ============================================================================

typedef struct {
    float x, y, z;
} Vetor3;

typedef struct {
    float x, y, z, w;
} Vetor4;

typedef struct {
    float m[4][4];
} Matriz4;

typedef struct {
    Vetor3 posição;
    Vetor3 velocidade;
    Vetor3 tamanho; // Metade das dimensões (half-extents) para colisões AABB
    uint32_t cor;   // Formato 0xRRGGBBAA
    bool no_chão;
} Entidade;

typedef struct {
    Vetor3 posição;
    float guinada;     // Yaw (radianos)
    float arfagem;     // Pitch (radianos)
    float campo_visão; // FOV (radianos)
    float plano_próximo;
    float plano_distante;
} Câmara;

typedef struct {
    uint32_t* píxeis;       // Buffer de cor RGBA8888
    float* profundidade;    // Z-Buffer
    int largura;
    int altura;
} Tela;

// ============================================================================
// 2. MATEMÁTICA SEM BIBLIOTECAS (Aproximações Polinomiais / Séries)
// ============================================================================

constexpr float PI          = 3.14159265358979323846f;
constexpr float DOIS_PI     = 6.28318530717958647692f;
constexpr float MEIO_PI     = 1.57079632679489661923f;
constexpr float INV_DOIS_PI = 0.15915494309189533577f;

// Normaliza qualquer ângulo para o intervalo [-PI, PI]
float normalizar_ângulo(float radianos);

// Aproximação rápida de seno e cosseno (Bhaskara I ou Taylor reduzido)
float seno(float radianos);
float cosseno(float radianos);
float tangente(float radianos);

// Método de Newton-Raphson ou Fast Inverse Square Root para precisão controlada
float raiz_quadrada(float valor);
float inverso_raiz_quadrada(float valor);

float valor_absoluto(float valor);
float mínimo(float a, float b);
float máximo(float a, float b);
float limitar(float valor, float mín, float máx);

// ============================================================================
// 3. ÁLGEBRA LINEAR (Row-Major: vetor_linha * matriz)
// ============================================================================

Vetor3 vetor3_somar(Vetor3 a, Vetor3 b);
Vetor3 vetor3_subtrair(Vetor3 a, Vetor3 b);
Vetor3 vetor3_escalar(Vetor3 v, float fator);
float  vetor3_produto_interno(Vetor3 a, Vetor3 b);
Vetor3 vetor3_produto_externo(Vetor3 a, Vetor3 b);
Vetor3 vetor3_normalizar(Vetor3 v);

Matriz4 matriz4_identidade(void);
Matriz4 matriz4_multiplicar(Matriz4 a, Matriz4 b);
Vetor4  matriz4_transformar_vetor4(Vetor4 v, Matriz4 m); // v * M

Matriz4 matriz4_translação(Vetor3 deslocamento);
Matriz4 matriz4_escala(Vetor3 escala);
Matriz4 matriz4_rotação_x(float radianos);
Matriz4 matriz4_rotação_y(float radianos);
Matriz4 matriz4_rotação_z(float radianos);

Matriz4 matriz4_vista(Câmara câmara);
Matriz4 matriz4_projeção_perspetiva(float fov_rad, float aspeto, float próximo, float distante);

// ============================================================================
// 4. RENDERIZAÇÃO POR SOFTWARE E RASTERIZAÇÃO
// ============================================================================

void tela_limpar(Tela* tela, uint32_t cor_fundo);
void tela_desenhar_píxel(Tela* tela, int x, int y, float z, uint32_t cor);

// Rasterização de triângulos com interpolação baricêntrica e teste de profundidade
void rasterizar_triângulo(Tela* tela, Vetor4 v0, Vetor4 v1, Vetor4 v2, uint32_t cor);

// Desenha um paralelepípedo (cubo/plataforma) composto por 12 triângulos
void desenhar_caixa(Tela* tela, Entidade caixa, Matriz4 vista_projeção, Vetor3 direção_luz);

// ============================================================================
// 5. FÍSICA, COLISÕES E LÓGICA DO JOGO
// ============================================================================

bool verificar_colisão_aabb(Entidade a, Entidade b);
void resolver_colisões_jogador(Entidade* jogador, const Entidade* plataformas, size_t total_plataformas);
void atualizar_física(Entidade* jogador, const bool* estado_teclado, float delta_tempo);
void atualizar_câmara(Câmara* câmara, Entidade alvo, float delta_tempo);

// ============================================================================
// 1. MATEMÁTICA BÁSICA E TRIGONOMETRIA SEM BIBLIOTECAS
// ============================================================================

float valor_absoluto(float valor) {
    return valor < 0.0f ? -valor : valor;
}

float mínimo(float a, float b) {
    return a < b ? a : b;
}

float máximo(float a, float b) {
    return a > b ? a : b;
}

float limitar(float valor, float mín, float máx) {
    return mínimo(máximo(valor, mín), máx);
}

// Reduz qualquer ângulo para o intervalo [-PI, PI] sem usar fmodf
float normalizar_ângulo(float radianos) {
    // Subtrai múltiplos inteiros de 2*PI
    int voltas = (int)(radianos * INV_DOIS_PI);
    radianos -= (float)voltas * DOIS_PI;

    if (radianos > PI) {
        radianos -= DOIS_PI;
    } else if (radianos < -PI) {
        radianos += DOIS_PI;
    }
    return radianos;
}

// Aproximação parabólica refinada para seno (erro máximo ~0.0009)
float seno(float radianos) {
    float x = normalizar_ângulo(radianos);

    constexpr float B = 4.0f / PI;
    constexpr float C = -4.0f / (PI * PI);
    constexpr float P = 0.225f;

    float y = B * x + C * x * valor_absoluto(x);
    return P * (y * valor_absoluto(y) - y) + y;
}

// cos(x) = sin(x + PI/2)
float cosseno(float radianos) {
    return seno(radianos + MEIO_PI);
}

float tangente(float radianos) {
    float cos_val = cosseno(radianos);
    if (valor_absoluto(cos_val) < 1e-6f) {
        return cos_val >= 0.0f ? 1e6f : -1e6f;
    }
    return seno(radianos) / cos_val;
}

// Raiz quadrada por manipulação de bits IEEE 754 + Newton-Raphson (sem UB de strict aliasing)
float raiz_quadrada(float valor) {
    if (valor <= 0.0f) return 0.0f;

    // Aproximação inicial usando a representação binária do float
    union {
        float f;
        uint32_t i;
    } conversor = { .f = valor };

    conversor.i = 0x1fbd1df5 + (conversor.i >> 1);
    float estimativa = conversor.f;

    // 3 iterações de Newton-Raphson garantem precisão total de float (24 bits de mantissa)
    estimativa = 0.5f * (estimativa + valor / estimativa);
    estimativa = 0.5f * (estimativa + valor / estimativa);
    estimativa = 0.5f * (estimativa + valor / estimativa);

    return estimativa;
}

float inverso_raiz_quadrada(float valor) {
    if (valor <= 0.0f) return 0.0f;
    return 1.0f / raiz_quadrada(valor);
}

// ============================================================================
// 2. VETORES 3D
// ============================================================================

Vetor3 vetor3_somar(Vetor3 a, Vetor3 b) {
    return (Vetor3){ a.x + b.x, a.y + b.y, a.z + b.z };
}

Vetor3 vetor3_subtrair(Vetor3 a, Vetor3 b) {
    return (Vetor3){ a.x - b.x, a.y - b.y, a.z - b.z };
}

Vetor3 vetor3_escalar(Vetor3 v, float fator) {
    return (Vetor3){ v.x * fator, v.y * fator, v.z * fator };
}

float vetor3_produto_interno(Vetor3 a, Vetor3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produto externo (sistema de coordenadas mão esquerda: Y para cima, Z para a frente)
Vetor3 vetor3_produto_externo(Vetor3 a, Vetor3 b) {
    return (Vetor3){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

Vetor3 vetor3_normalizar(Vetor3 v) {
    float comprimento_quadrado = vetor3_produto_interno(v, v);
    if (comprimento_quadrado < 1e-8f) {
        return (Vetor3){ 0.0f, 0.0f, 0.0f };
    }
    float inv_comp = inverso_raiz_quadrada(comprimento_quadrado);
    return vetor3_escalar(v, inv_comp);
}

// ============================================================================
// 3. MATRIZES 4x4 (ROW-MAJOR: v' = v * M)
// ============================================================================

Matriz4 matriz4_identidade(void) {
    return (Matriz4){{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_multiplicar(Matriz4 a, Matriz4 b) {
    Matriz4 resultado = {0};
    for (int linha = 0; linha < 4; linha++) {
        for (int coluna = 0; coluna < 4; coluna++) {
            resultado.m[linha][coluna] =
                a.m[linha][0] * b.m[0][coluna] +
                a.m[linha][1] * b.m[1][coluna] +
                a.m[linha][2] * b.m[2][coluna] +
                a.m[linha][3] * b.m[3][coluna];
        }
    }
    return resultado;
}

// Multiplica vetor-linha à esquerda pela matriz: [x, y, z, w] * M
Vetor4 matriz4_transformar_vetor4(Vetor4 v, Matriz4 m) {
    return (Vetor4){
        v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + v.w * m.m[3][0],
        v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + v.w * m.m[3][1],
        v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + v.w * m.m[3][2],
        v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + v.w * m.m[3][3]
    };
}

// Em row-major, a translação ocupa a 4.ª linha (índice 3)
Matriz4 matriz4_translação(Vetor3 d) {
    return (Matriz4){{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { d.x,  d.y,  d.z,  1.0f }
    }};
}

Matriz4 matriz4_escala(Vetor3 e) {
    return (Matriz4){{
        { e.x,  0.0f, 0.0f, 0.0f },
        { 0.0f, e.y,  0.0f, 0.0f },
        { 0.0f, 0.0f, e.z,  0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_x(float radianos) {
    float s = seno(radianos);
    float c = cosseno(radianos);
    return (Matriz4){{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f,  c,    s,   0.0f },
        { 0.0f, -s,    c,   0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_y(float radianos) {
    float s = seno(radianos);
    float c = cosseno(radianos);
    return (Matriz4){{
        {  c,   0.0f, -s,   0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        {  s,   0.0f,  c,   0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_z(float radianos) {
    float s = seno(radianos);
    float c = cosseno(radianos);
    return (Matriz4){{
        {  c,    s,   0.0f, 0.0f },
        { -s,    c,   0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

// Matriz de Vista (LookAt) em sistema de mão esquerda (+Z aponta para dentro do ecrã)
Matriz4 matriz4_vista(Câmara câmara) {
    float cos_arfagem = cosseno(câmara.arfagem);
    Vetor3 frente = {
        seno(câmara.guinada) * cos_arfagem,
        seno(câmara.arfagem),
        cosseno(câmara.guinada) * cos_arfagem
    };
    frente = vetor3_normalizar(frente);

    Vetor3 cima_mundo = { 0.0f, 1.0f, 0.0f };
    Vetor3 direita = vetor3_normalizar(vetor3_produto_externo(cima_mundo, frente));
    Vetor3 cima    = vetor3_produto_externo(frente, direita);

    return (Matriz4){{
        { direita.x, cima.x, frente.x, 0.0f },
        { direita.y, cima.y, frente.y, 0.0f },
        { direita.z, cima.z, frente.z, 0.0f },
        {
            -vetor3_produto_interno(direita, câmara.posição),
            -vetor3_produto_interno(cima,    câmara.posição),
            -vetor3_produto_interno(frente,  câmara.posição),
            1.0f
        }
    }};
}

// Projeção perspetiva row-major (mapeia Z para [0, 1] e guarda Z original em W)
Matriz4 matriz4_projeção_perspetiva(float fov_rad, float aspeto, float próximo, float distante) {
    float escala_y = 1.0f / tangente(fov_rad * 0.5f);
    float escala_x = escala_y / aspeto;
    float alcance  = distante / (distante - próximo);

    return (Matriz4){{
        { escala_x, 0.0f,     0.0f,               0.0f },
        { 0.0f,     escala_y, 0.0f,               0.0f },
        { 0.0f,     0.0f,     alcance,            1.0f },
        { 0.0f,     0.0f,    -próximo * alcance,  0.0f }
    }};
}

void tela_limpar(Tela* tela, uint32_t cor_fundo) {
    size_t total_píxeis = (size_t)tela->largura * (size_t)tela->altura;

    for (size_t i = 0; i < total_píxeis; i++) {
        tela->píxeis[i] = cor_fundo;
        tela->profundidade[i] = 1.0f;
    }
}

void tela_desenhar_píxel(Tela* tela, int x, int y, float z, uint32_t cor) {
    // 1. Verificação de limites da tela (evita segfaults e falhas no AddressSanitizer)
    if (x < 0 || x >= tela->largura || y < 0 || y >= tela->altura) {
        return;
    }

    // 2. Descarta píxeis fora do volume de visualização (near/far planes)
    if (z < 0.0f || z > 1.0f) {
        return;
    }

    size_t índice = (size_t)y * (size_t)tela->largura + (size_t)x;

    // 3. Teste de profundidade (Z-Buffer): só desenha se estiver mais próximo que o já desenhado
    if (z < tela->profundidade[índice]) {
        tela->profundidade[índice] = z;
        tela->píxeis[índice] = cor;
    }
}
