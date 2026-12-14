#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* =========================================================================
 * CONSTANTES GLOBAIS E CORES (0xRRGGBBAA)
 * ========================================================================= */
#define PI                      3.14159265358979323846f
#define DOIS_PI                 6.28318530717958647692f
#define MEIO_PI                 1.57079632679489661923f
#define INV_DOIS_PI             0.15915494309189533577f
#define ÉPSILON                 1e-6f

#define MÁXIMO_VÉRTICES_RECORTE 9
#define MÁX_NÍVEIS_MIPMAP       12

#define COR_PRETA               0x000000FFu
#define COR_BRANCA              0xFFFFFFFFu
#define COR_VERMELHA            0xFF0000FFu
#define COR_VERDE               0x00FF00FFu
#define COR_AZUL                0x0000FFFFu
#define COR_AMARELA             0xFFFF00FFu
#define COR_CIANO               0x00FFFFFFu
#define COR_MAGENTA             0xFF00FFFFu
#define COR_TRANSPARENTE        0x00000000u

/* =========================================================================
 * 1. ESTRUTURAS E ENUMERAÇÕES (ORDEM DE DEPENDÊNCIA)
 * ========================================================================= */

/* --- Matemática (Vetores, Quaterniões e Matrizes Row-Major) --- */
typedef struct {
    float x, y;
} Vetor2;

typedef struct {
    float x, y, z;
} Vetor3;

typedef struct {
    float x, y, z, w;
} Vetor4;

typedef struct {
    float x, y, z, w;
} Quaternião;

typedef struct {
    float m[3][3]; /* m[linha][coluna] - Espaço Tangente (TBN) */
} Matriz3;

typedef struct {
    float m[4][4]; /* m[linha][coluna] - Transformações 3D */
} Matriz4;

/* --- Câmara 3D --- */
typedef enum {
    MODO_CÂMARA_LIVRE,
    MODO_CÂMARA_ORBITAL
} ModoCâmara;

typedef struct {
    ModoCâmara modo;
    Vetor3 posição;
    Vetor3 alvo;             /* Ponto de interesse para o modo orbital */
    float distância_orbital; /* Raio da órbita em torno do alvo */
    float guinada;           /* Yaw (rotação horizontal em radianos) */
    float arfagem;           /* Pitch (rotação vertical em radianos) */
    Quaternião orientação;
    float velocidade_movimento;
    float sensibilidade_rotação;
} Câmara;

/* --- Framebuffer e Texturas --- */
typedef struct {
    uint32_t *píxeis;
    float *profundidade;     /* Z-buffer no intervalo [0.0f, 1.0f] */
    int largura;
    int altura;
} Tela;

typedef struct {
    uint32_t *píxeis;
    int largura;
    int altura;
} Textura;

typedef struct {
    Textura níveis[MÁX_NÍVEIS_MIPMAP];
    int num_níveis;
} TexturaMipmap;

/* --- Geometria, Vértices e Malhas --- */
typedef struct {
    Vetor3 posição;
    Vetor3 normal;
    Vetor3 tangente;         /* Vetor tangente alinhado com o eixo U da textura */
    Vetor2 uv;
    uint32_t cor;
} VérticeEntrada;

typedef struct {
    Vetor4 posição_clip;     /* Coordenadas homogéneas antes da divisão por w */
    Vetor3 normal;
    Vetor3 tangente;
    Vetor2 uv;
    uint32_t cor;
} VérticeProjetado;

typedef struct {
    Vetor3 posição_ecrã;     /* x, y em píxeis; z no intervalo [0.0, 1.0] */
    float inverso_w;         /* 1.0f / w para correção de perspetiva */
    Vetor3 normal;
    Vetor3 tangente;
    Vetor2 uv;               /* Já dividido por w (u/w, v/w) */
    uint32_t cor;
} VérticeEcrã;

typedef struct {
    uint32_t v0, v1, v2;
} TriânguloÍndice;

typedef struct {
    VérticeEntrada *vértices;
    TriânguloÍndice *triângulos;
    size_t contagem_vértices;
    size_t contagem_triângulos;
} Malha;

/* --- Iluminação e Sombras --- */
typedef struct {
    Vetor3 direção;          /* Vetor normalizado a apontar PARA a fonte de luz */
    uint32_t cor_luz;        /* Cor da luz (0xRRGGBBAA) */
    float intensidade_ambiente;
    float força_especular;
    float brilho_especular;  /* Expoente de Phong (ex: 16.0f, 32.0f) */
} LuzDirecional;

typedef struct {
    float *profundidade;     /* Buffer de profundidade no intervalo [0.0f, 1.0f] */
    int largura;
    int altura;
    Matriz4 vista_projeção;  /* Matriz Vista * Projeção Ortográfica da luz */
} MapaSombras;

/* --- Recorte de Frustum (Frustum Culling) --- */
typedef struct {
    Vetor3 normal;
    float distância;
} PlanoFrustum;

typedef struct {
    PlanoFrustum planos[6];  /* Esquerda, Direita, Inferior, Superior, Próximo, Distante */
} FrustumCâmara;

typedef struct {
    Vetor3 centro;
    float raio;
} EsferaEnvolvente;

/* =========================================================================
 * 2. PROTÓTIPOS DE FUNÇÕES POR MÓDULO
 * ========================================================================= */

/* --- Matemática Escalar e Trigonometria --- */
float calcular_chão(float x);
float calcular_valor_absoluto(float valor);
float obter_mínimo(float a, float b);
float obter_máximo(float a, float b);
float limitar_valor(float valor, float mínimo, float máximo);
float interpolar_linearmente(float início, float fim, float fator);

float calcular_raiz_quadrada(float valor);
float calcular_inverso_raiz_quadrada(float valor);
float calcular_potência_inteira(float base, int expoente);
float calcular_log2_rápido(float x);

float normalizar_ângulo_radianos(float radianos);
float calcular_seno(float radianos);
float calcular_cosseno(float radianos);
void calcular_seno_cosseno(float radianos, float *seno, float *cosseno);
float calcular_tangente(float radianos);
float calcular_arco_seno(float x);
float calcular_arco_cosseno(float x);
float calcular_arco_tangente(float x);
float calcular_arco_tangente2(float y, float x);

/* --- Vetores 2D, 3D e 4D --- */
Vetor2 criar_vetor2(float x, float y);
Vetor2 somar_vetores2(Vetor2 a, Vetor2 b);
Vetor2 subtrair_vetores2(Vetor2 a, Vetor2 b);
Vetor2 multiplicar_vetor2_escalar(Vetor2 v, float escalar);
float calcular_produto_escalar2(Vetor2 a, Vetor2 b);
float calcular_produto_vetorial2(Vetor2 a, Vetor2 b);
float calcular_comprimento2(Vetor2 v);
Vetor2 normalizar_vetor2(Vetor2 v);
Vetor2 interpolar_vetores2(Vetor2 início, Vetor2 fim, float fator);

Vetor3 criar_vetor3(float x, float y, float z);
Vetor3 somar_vetores3(Vetor3 a, Vetor3 b);
Vetor3 subtrair_vetores3(Vetor3 a, Vetor3 b);
Vetor3 negar_vetor3(Vetor3 v);
Vetor3 multiplicar_vetor3_escalar(Vetor3 v, float escalar);
Vetor3 multiplicar_vetores3_componente(Vetor3 a, Vetor3 b);
float calcular_produto_escalar3(Vetor3 a, Vetor3 b);
Vetor3 calcular_produto_vetorial3(Vetor3 a, Vetor3 b);
float calcular_comprimento_quadrado3(Vetor3 v);
float calcular_comprimento3(Vetor3 v);
Vetor3 normalizar_vetor3(Vetor3 v);
Vetor3 interpolar_vetores3(Vetor3 início, Vetor3 fim, float fator);
Vetor3 refletir_vetor3(Vetor3 incidência, Vetor3 normal);

Vetor4 criar_vetor4(float x, float y, float z, float w);
Vetor4 converter_vetor3_para_vetor4(Vetor3 v, float w);
Vetor3 converter_vetor4_para_vetor3(Vetor4 v);
Vetor3 dividir_perspetiva_vetor4(Vetor4 v);
Vetor4 somar_vetores4(Vetor4 a, Vetor4 b);
Vetor4 subtrair_vetores4(Vetor4 a, Vetor4 b);
Vetor4 multiplicar_vetor4_escalar(Vetor4 v, float escalar);
float calcular_produto_escalar4(Vetor4 a, Vetor4 b);
Vetor4 interpolar_vetores4(Vetor4 início, Vetor4 fim, float fator);

/* --- Quaterniões e Matrizes --- */
Quaternião criar_quaternião_identidade(void);
Quaternião criar_quaternião_eixo_ângulo(Vetor3 eixo, float ângulo_radianos);
Quaternião normalizar_quaternião(Quaternião q);
Quaternião conjugar_quaternião(Quaternião q);
Quaternião multiplicar_quaterniões(Quaternião a, Quaternião b);
Vetor3 rodar_vetor3_com_quaternião(Vetor3 v, Quaternião q);
Quaternião interpolar_esfericamente_quaterniões(Quaternião início, Quaternião fim, float fator);

Matriz4 criar_matriz_nula(void);
Matriz4 criar_matriz_identidade(void);
Matriz4 transpor_matriz(Matriz4 m);
Matriz4 multiplicar_matrizes(Matriz4 a, Matriz4 b);
Vetor4 multiplicar_vetor_por_matriz(Vetor4 v, Matriz4 m);
Vetor3 transformar_ponto_por_matriz(Vetor3 ponto, Matriz4 m);
Vetor3 transformar_direção_por_matriz(Vetor3 direção, Matriz4 m);
Matriz4 converter_quaternião_para_matriz(Quaternião q);

Matriz4 criar_matriz_translação(Vetor3 deslocamento);
Matriz4 criar_matriz_escala(Vetor3 escala);
Matriz4 criar_matriz_rotação_x(float ângulo_radianos);
Matriz4 criar_matriz_rotação_y(float ângulo_radianos);
Matriz4 criar_matriz_rotação_z(float ângulo_radianos);
Matriz4 criar_matriz_rotação_eixo(Vetor3 eixo, float ângulo_radianos);

Matriz4 criar_matriz_câmara(Vetor3 posição, Vetor3 alvo, Vetor3 cima);
Matriz4 criar_matriz_projeção_perspetiva(float campo_visão_rad, float aspeto, float plano_próximo, float plano_distante);
Matriz4 criar_matriz_projeção_ortográfica(float esquerda, float direita, float baixo, float cima, float plano_próximo, float plano_distante);

/* --- Câmara 3D --- */
Câmara criar_câmara_livre(Vetor3 posição, float guinada, float arfagem);
Câmara criar_câmara_orbital(Vetor3 alvo, float distância, float guinada, float arfagem);
void sincronizar_ângulos_de_quaternião_câmara(Câmara *câmara);
void rodar_câmara(Câmara *câmara, float delta_guinada, float delta_arfagem);
void mover_câmara_livre(Câmara *câmara, float avanço, float lateral, float vertical, float delta_tempo);
void aproximar_câmara_orbital(Câmara *câmara, float delta_distância);
Matriz4 obter_matriz_vista_câmara(const Câmara *câmara);

/* --- Cores e Operações por Píxel --- */
uint32_t empacotar_cor_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
uint32_t empacotar_cor_normalizada(float r, float g, float b, float a);
void desempacotar_cor_rgba(uint32_t cor, uint8_t *r, uint8_t *g, uint8_t *b, uint8_t *a);
Vetor4 desempacotar_cor_normalizada(uint32_t cor);

uint32_t multiplicar_cor_por_intensidade(uint32_t cor, float intensidade);
uint32_t modular_cores_rgba(uint32_t cor_base, uint32_t cor_luz);
uint32_t somar_cores_saturadas(uint32_t cor_a, uint32_t cor_b);
uint32_t misturar_cores_alfa(uint32_t cor_fundo, uint32_t cor_frente);
uint32_t interpolar_cores_rgba(uint32_t início, uint32_t fim, float fator);

/* --- Tela (Framebuffer & Z-Buffer) e Primitivas 2D --- */
Tela criar_tela(int largura, int altura);
void destruir_tela(Tela *tela);
bool redimensionar_tela(Tela *tela, int nova_largura, int nova_altura);
void limpar_tela(Tela *tela, uint32_t cor_rgba);
void limpar_profundidade(Tela *tela, float profundidade_máxima);
void limpar_tela_e_profundidade(Tela *tela, uint32_t cor_rgba);
void desenhar_píxel(Tela *tela, int x, int y, uint32_t cor_rgba);
void desenhar_píxel_seguro(Tela *tela, int x, int y, uint32_t cor_rgba);
bool desenhar_píxel_com_profundidade(Tela *tela, int x, int y, float z, uint32_t cor_rgba);
uint32_t obter_cor_píxel(const Tela *tela, int x, int y);
void desenhar_linha_2d(Tela *tela, int x0, int y0, int x1, int y1, uint32_t cor_rgba);
void desenhar_retângulo_preenchido(Tela *tela, int x, int y, int largura, int altura, uint32_t cor_rgba);
void desenhar_triângulo_contorno(Tela *tela, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t cor_rgba);

/* --- Texturas e Mipmapping --- */
Textura criar_textura_vazia(int largura, int altura);
void destruir_textura(Textura *textura);
Textura carregar_textura_tga(const char *caminho_ficheiro);
uint32_t amostrar_textura_vizinho_próximo(const Textura *textura, float u, float v);
uint32_t amostrar_textura_bilinear(const Textura *textura, float u, float v);
TexturaMipmap criar_textura_mipmap(const Textura *base);
void destruir_textura_mipmap(TexturaMipmap *mipmap);
uint32_t amostrar_textura_trilinear(const TexturaMipmap *mipmap, float u, float v, float nível_lod);

/* --- Malhas, Espaço Tangente e Frustum Culling --- */
Malha carregar_malha_obj(const char *caminho_ficheiro);
void destruir_malha(Malha *malha);
void calcular_tangentes_malha(Malha *malha);
Matriz3 construir_matriz_tbn(Vetor3 tangente, Vetor3 normal);
Vetor3 multiplicar_vetor3_por_matriz3(Vetor3 v, Matriz3 m);
Vetor3 amostrar_mapa_normais(const Textura *mapa_normais, float u, float v, bool usar_bilinear);
EsferaEnvolvente calcular_esfera_envolvente_malha(const Malha *malha);
EsferaEnvolvente transformar_esfera_envolvente(EsferaEnvolvente local, Matriz4 matriz_modelo);
FrustumCâmara extrair_frustum_de_matriz_row_major(Matriz4 vista_projeção);
bool esfera_visível_no_frustum(const FrustumCâmara *frustum, EsferaEnvolvente esfera);

/* --- Pipeline 3D, Shaders e Rasterização --- */
int recortar_triângulo_frustum(const VérticeProjetado entrada[3], VérticeProjetado saída[MÁXIMO_VÉRTICES_RECORTE]);
VérticeEcrã mapear_para_ecrã(VérticeProjetado v, int largura_tela, int altura_tela);
bool verificar_face_traseira(Vetor3 v0, Vetor3 v1, Vetor3 v2);
VérticeProjetado executar_shader_vértice(VérticeEntrada entrada, Matriz4 matriz_modelo, Matriz4 matriz_mvp);
uint32_t executar_shader_fragmento_phong(uint32_t cor_base, Vetor3 normal_interpolada, Vetor3 direção_vista, LuzDirecional luz);
void rasterizar_triângulo_plano(Tela *tela, VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2, uint32_t cor_rgba);
void rasterizar_triângulo_interpolado(Tela *tela, VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2);
void rasterizar_triângulo_texturizado(
    Tela *tela,
    VérticeEcrã v0,
    VérticeEcrã v1,
    VérticeEcrã v2,
    const Textura *textura,
    LuzDirecional luz,
    bool usar_filtro_bilinear
);

/* --- Mapeamento de Sombras (Shadow Mapping com PCF) --- */
MapaSombras criar_mapa_sombras(int largura, int altura);
void destruir_mapa_sombras(MapaSombras *mapa);
void limpar_mapa_sombras(MapaSombras *mapa);
void configurar_projeção_luz_direcional(MapaSombras *mapa, LuzDirecional luz, Vetor3 centro_cena, float raio_cena);
void rasterizar_triângulo_profundidade(MapaSombras *mapa, VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2);
void renderizar_malha_mapa_sombras(MapaSombras *mapa, const Malha *malha, Matriz4 matriz_modelo);
float calcular_fator_sombra_pcf(const MapaSombras *mapa, Vetor3 posição_mundo, Vetor3 normal_mundo, LuzDirecional luz);


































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

float calcular_potência_inteira(float base, int expoente) {
    /* Exponenciação rápida sem powf() para o brilho especular */
    float resultado = 1.0f;
    while (expoente > 0) {
        if (expoente & 1) resultado *= base;
        base *= base;
        expoente >>= 1;
    }
    return resultado;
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

float calcular_arco_seno(float x) {
    /* Usa a identidade trigonométrica: arcsin(x) = PI/2 - arccos(x) */
    return (PI * 0.5f) - calcular_arco_cosseno(x);
}

float calcular_arco_cosseno(float x) {
    /* Aproximação polinomial de Abramowitz & Stegun sem depender de <math.h> */
    const float negativo = (x < 0.0f) ? 1.0f : 0.0f;
    float abs_x = calcular_valor_absoluto(x);
    if (abs_x > 1.0f) abs_x = 1.0f;

    float ret = -0.0187293f;
    ret = ret * abs_x + 0.0742610f;
    ret = ret * abs_x - 0.2121144f;
    ret = ret * abs_x + 1.5707288f;
    ret = ret * calcular_raiz_quadrada(1.0f - abs_x);
    return negativo * PI + (1.0f - 2.0f * negativo) * ret;
}

float calcular_arco_tangente(float x) {
    /* Aproximação racional/polinomial de alta precisão em [0, 1] com redução de domínio */
    const float abs_x = calcular_valor_absoluto(x);
    const bool maior_que_um = abs_x > 1.0f;
    const float z = maior_que_um ? (1.0f / abs_x) : abs_x;

    const float z2 = z * z;
    /* Polinómio minimax para arctan(z) no intervalo [0, 1] */
    float resultado = 0.0028662257f;
    resultado = resultado * z2 - 0.0161657367f;
    resultado = resultado * z2 + 0.0429096138f;
    resultado = resultado * z2 - 0.0752896400f;
    resultado = resultado * z2 + 0.1065626393f;
    resultado = resultado * z2 - 0.1420889944f;
    resultado = resultado * z2 + 0.1999355085f;
    resultado = resultado * z2 - 0.3333314528f;
    resultado = resultado * z2 * z + z;

    if (maior_que_um) {
        resultado = (PI * 0.5f) - resultado;
    }

    return (x < 0.0f) ? -resultado : resultado;
}

float calcular_arco_tangente2(float y, float x) {
    if (x > 0.0f) {
        return calcular_arco_tangente(y / x);
    }
    if (x < 0.0f) {
        if (y >= 0.0f) {
            return calcular_arco_tangente(y / x) + PI;
        }
        return calcular_arco_tangente(y / x) - PI;
    }
    /* Caso x == 0.0f */
    if (y > 0.0f) return PI * 0.5f;
    if (y < 0.0f) return -PI * 0.5f;
    return 0.0f;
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
 * QUATERNIÕES
 * ========================================================================= */

Quaternião criar_quaternião_identidade(void) {
    return (Quaternião){ 0.0f, 0.0f, 0.0f, 1.0f };
}

Quaternião criar_quaternião_eixo_ângulo(Vetor3 eixo, float ângulo_radianos) {
    const Vetor3 eixo_norm = normalizar_vetor3(eixo);
    float s, c;
    calcular_seno_cosseno(ângulo_radianos * 0.5f, &s, &c);

    return (Quaternião){
        .x = eixo_norm.x * s,
        .y = eixo_norm.y * s,
        .z = eixo_norm.z * s,
        .w = c
    };
}

Quaternião normalizar_quaternião(Quaternião q) {
    const float comp_quad = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (comp_quad < ÉPSILON) return criar_quaternião_identidade();

    const float inv_comp = calcular_inverso_raiz_quadrada(comp_quad);
    return (Quaternião){
        .x = q.x * inv_comp,
        .y = q.y * inv_comp,
        .z = q.z * inv_comp,
        .w = q.w * inv_comp
    };
}

Quaternião conjugar_quaternião(Quaternião q) {
    return (Quaternião){ -q.x, -q.y, -q.z, q.w };
}

Quaternião multiplicar_quaterniões(Quaternião a, Quaternião b) {
    return (Quaternião){
        .x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        .y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        .z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        .w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
    };
}

Vetor3 rodar_vetor3_com_quaternião(Vetor3 v, Quaternião q) {
    const Vetor3 u = { q.x, q.y, q.z };
    const Vetor3 uv = calcular_produto_vetorial3(u, v);
    const Vetor3 uuv = calcular_produto_vetorial3(u, uv);

    const Vetor3 termo1 = multiplicar_vetor3_escalar(uv, 2.0f * q.w);
    const Vetor3 termo2 = multiplicar_vetor3_escalar(uuv, 2.0f);
    return somar_vetores3(v, somar_vetores3(termo1, termo2));
}

Quaternião interpolar_esfericamente_quaterniões(Quaternião início, Quaternião fim, float fator) {
    float dot = início.x * fim.x + início.y * fim.y + início.z * fim.z + início.w * fim.w;
    Quaternião destino = fim;

    if (dot < 0.0f) {
        dot = -dot;
        destino = (Quaternião){ -fim.x, -fim.y, -fim.z, -fim.w };
    }

    if (dot > 0.9995f) {
        return normalizar_quaternião((Quaternião){
            .x = interpolar_linearmente(início.x, destino.x, fator),
            .y = interpolar_linearmente(início.y, destino.y, fator),
            .z = interpolar_linearmente(início.z, destino.z, fator),
            .w = interpolar_linearmente(início.w, destino.w, fator)
        });
    }

    const float ângulo_total = calcular_arco_cosseno(dot);
    const float seno_total = calcular_seno(ângulo_total);
    const float peso_a = calcular_seno((1.0f - fator) * ângulo_total) / seno_total;
    const float peso_b = calcular_seno(fator * ângulo_total) / seno_total;

    return (Quaternião){
        .x = peso_a * início.x + peso_b * destino.x,
        .y = peso_a * início.y + peso_b * destino.y,
        .z = peso_a * início.z + peso_b * destino.z,
        .w = peso_a * início.w + peso_b * destino.w
    };
}

/* =========================================================================
 * IMPLEMENTAÇÃO DA CÂMARA 3D
 * ========================================================================= */

static inline Quaternião calcular_quaternião_de_ângulos(float guinada, float arfagem) {
    /* Aplica primeiro a arfagem (eixo X local) e depois a guinada (eixo Y global) */
    const Quaternião q_guinada = criar_quaternião_eixo_ângulo((Vetor3){ 0.0f, 1.0f, 0.0f }, guinada);
    const Quaternião q_arfagem = criar_quaternião_eixo_ângulo((Vetor3){ 1.0f, 0.0f, 0.0f }, arfagem);
    return normalizar_quaternião(multiplicar_quaterniões(q_guinada, q_arfagem));
}

void sincronizar_ângulos_de_quaternião_câmara(Câmara *câmara) {
    const Quaternião q = normalizar_quaternião(câmara->orientação);

    /* Extrai arfagem (pitch) com proteção contra imprecisões numéricas */
    float sin_arfagem = 2.0f * (q.w * q.x - q.y * q.z);
    if (sin_arfagem > 1.0f) sin_arfagem = 1.0f;
    if (sin_arfagem < -1.0f) sin_arfagem = -1.0f;
    câmara->arfagem = calcular_arco_seno(sin_arfagem);

    /* Extrai guinada (yaw) nos 4 quadrantes usando arco-tangente2 */
    const float sin_guinada = 2.0f * (q.w * q.y + q.x * q.z);
    const float cos_guinada = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
    câmara->guinada = calcular_arco_tangente2(sin_guinada, cos_guinada);
}

Câmara criar_câmara_livre(Vetor3 posição, float guinada, float arfagem) {
    return (Câmara){
        .modo = MODO_CÂMARA_LIVRE,
        .posição = posição,
        .alvo = { 0.0f, 0.0f, 0.0f },
        .distância_orbital = 5.0f,
        .guinada = guinada,
        .arfagem = arfagem,
        .orientação = calcular_quaternião_de_ângulos(guinada, arfagem),
        .velocidade_movimento = 5.0f,
        .sensibilidade_rotação = 0.003f
    };
}

Câmara criar_câmara_orbital(Vetor3 alvo, float distância, float guinada, float arfagem) {
    Câmara cam = {
        .modo = MODO_CÂMARA_ORBITAL,
        .posição = { 0.0f, 0.0f, 0.0f },
        .alvo = alvo,
        .distância_orbital = (distância > 0.1f) ? distância : 0.1f,
        .guinada = guinada,
        .arfagem = arfagem,
        .orientação = calcular_quaternião_de_ângulos(guinada, arfagem),
        .velocidade_movimento = 5.0f,
        .sensibilidade_rotação = 0.003f
    };

    /* Recua ao longo de +Z local (oposto à direção de visão -Z) */
    const Vetor3 recuo = rodar_vetor3_com_quaternião((Vetor3){ 0.0f, 0.0f, cam.distância_orbital }, cam.orientação);
    cam.posição = somar_vetores3(cam.alvo, recuo);
    return cam;
}

void rodar_câmara(Câmara *câmara, float delta_guinada, float delta_arfagem) {
    const float limite_arfagem = (PI * 0.5f) - 0.01f;

    câmara->guinada += delta_guinada;
    câmara->arfagem += delta_arfagem;

    if (câmara->arfagem > limite_arfagem) câmara->arfagem = limite_arfagem;
    if (câmara->arfagem < -limite_arfagem) câmara->arfagem = -limite_arfagem;

    câmara->orientação = calcular_quaternião_de_ângulos(câmara->guinada, câmara->arfagem);

    if (câmara->modo == MODO_CÂMARA_ORBITAL) {
        const Vetor3 recuo = rodar_vetor3_com_quaternião(
            (Vetor3){ 0.0f, 0.0f, câmara->distância_orbital },
            câmara->orientação
        );
        câmara->posição = somar_vetores3(câmara->alvo, recuo);
    }
}

void mover_câmara_livre(Câmara *câmara, float avanço, float lateral, float vertical, float delta_tempo) {
    if (câmara->modo != MODO_CÂMARA_LIVRE) return;

    /* A câmara olha para -Z no espaço local da mão direita */
    const Vetor3 frente = rodar_vetor3_com_quaternião((Vetor3){ 0.0f, 0.0f, -1.0f }, câmara->orientação);
    const Vetor3 direita = rodar_vetor3_com_quaternião((Vetor3){ 1.0f, 0.0f, 0.0f }, câmara->orientação);
    const Vetor3 cima = { 0.0f, 1.0f, 0.0f };

    const float passo = câmara->velocidade_movimento * delta_tempo;
    câmara->posição = somar_vetores3(câmara->posição, multiplicar_vetor3_escalar(frente, avanço * passo));
    câmara->posição = somar_vetores3(câmara->posição, multiplicar_vetor3_escalar(direita, lateral * passo));
    câmara->posição = somar_vetores3(câmara->posição, multiplicar_vetor3_escalar(cima, vertical * passo));
}

void aproximar_câmara_orbital(Câmara *câmara, float delta_distância) {
    if (câmara->modo != MODO_CÂMARA_ORBITAL) return;

    câmara->distância_orbital += delta_distância;
    if (câmara->distância_orbital < 0.2f) câmara->distância_orbital = 0.2f;

    rodar_câmara(câmara, 0.0f, 0.0f);
}

Matriz4 obter_matriz_vista_câmara(const Câmara *câmara) {
    /* A matriz de vista é o inverso da transformação da câmara (conjugado do quaternião) */
    const Quaternião rot_inversa = conjugar_quaternião(câmara->orientação);
    Matriz4 vista = converter_quaternião_para_matriz(rot_inversa);

    /* Eixos locais da câmara no espaço do mundo (linhas da matriz antes de transpor) */
    const Vetor3 direita = { vista.m[0][0], vista.m[1][0], vista.m[2][0] };
    const Vetor3 cima    = { vista.m[0][1], vista.m[1][1], vista.m[2][1] };
    const Vetor3 frente  = { vista.m[0][2], vista.m[1][2], vista.m[2][2] };

    /* Translação inversa na linha 3 (convenção row-major) */
    vista.m[3][0] = -(direita.x * câmara->posição.x + direita.y * câmara->posição.y + direita.z * câmara->posição.z);
    vista.m[3][1] = -(cima.x    * câmara->posição.x + cima.y    * câmara->posição.y + cima.z    * câmara->posição.z);
    vista.m[3][2] = -(frente.x  * câmara->posição.x + frente.y  * câmara->posição.y + frente.z  * câmara->posição.z);

    return vista;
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

Matriz4 converter_quaternião_para_matriz(Quaternião q) {
    const Quaternião u = normalizar_quaternião(q);
    const float xx = u.x * u.x, yy = u.y * u.y, zz = u.z * u.z;
    const float xy = u.x * u.y, xz = u.x * u.z, yz = u.y * u.z;
    const float wx = u.w * u.x, wy = u.w * u.y, wz = u.w * u.z;

    Matriz4 m = criar_matriz_identidade();
    m.m[0][0] = 1.0f - 2.0f * (yy + zz);
    m.m[0][1] = 2.0f * (xy + wz);
    m.m[0][2] = 2.0f * (xz - wy);

    m.m[1][0] = 2.0f * (xy - wz);
    m.m[1][1] = 1.0f - 2.0f * (xx + zz);
    m.m[1][2] = 2.0f * (yz + wx);

    m.m[2][0] = 2.0f * (xz + wy);
    m.m[2][1] = 2.0f * (yz - wx);
    m.m[2][2] = 1.0f - 2.0f * (xx + yy);
    return m;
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
 * EMPACOTAMENTO E DESEMPACOTAMENTO (Layout 0xRRGGBBAA)
 * ========================================================================= */

uint32_t empacotar_cor_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    return ((uint32_t)r << 24) |
           ((uint32_t)g << 16) |
           ((uint32_t)b << 8)  |
           (uint32_t)a;
}

uint32_t empacotar_cor_normalizada(float r, float g, float b, float a) {
    const uint8_t rb = (uint8_t)(limitar_valor(r, 0.0f, 1.0f) * 255.0f + 0.5f);
    const uint8_t gb = (uint8_t)(limitar_valor(g, 0.0f, 1.0f) * 255.0f + 0.5f);
    const uint8_t bb = (uint8_t)(limitar_valor(b, 0.0f, 1.0f) * 255.0f + 0.5f);
    const uint8_t ab = (uint8_t)(limitar_valor(a, 0.0f, 1.0f) * 255.0f + 0.5f);

    return empacotar_cor_rgba(rb, gb, bb, ab);
}

void desempacotar_cor_rgba(uint32_t cor, uint8_t *r, uint8_t *g, uint8_t *b, uint8_t *a) {
    *r = (uint8_t)((cor >> 24) & 0xFFu);
    *g = (uint8_t)((cor >> 16) & 0xFFu);
    *b = (uint8_t)((cor >> 8)  & 0xFFu);
    *a = (uint8_t)(cor & 0xFFu);
}

Vetor4 desempacotar_cor_normalizada(uint32_t cor) {
    const float inv_255 = 1.0f / 255.0f;
    return (Vetor4){
        .x = (float)((cor >> 24) & 0xFFu) * inv_255,
        .y = (float)((cor >> 16) & 0xFFu) * inv_255,
        .z = (float)((cor >> 8)  & 0xFFu) * inv_255,
        .w = (float)(cor & 0xFFu) * inv_255
    };
}

/* =========================================================================
 * OPERAÇÕES RÁPIDAS POR PÍXEL
 * ========================================================================= */

uint32_t multiplicar_cor_por_intensidade(uint32_t cor, float intensidade) {
    /* Converte intensidade [0.0, 1.0] para ponto fixo [0, 256] evitando floats por canal */
    const float clamped = limitar_valor(intensidade, 0.0f, 1.0f);
    const uint32_t fator = (uint32_t)(clamped * 256.0f + 0.5f);

    const uint32_t r = (((cor >> 24) & 0xFFu) * fator) >> 8;
    const uint32_t g = (((cor >> 16) & 0xFFu) * fator) >> 8;
    const uint32_t b = (((cor >> 8)  & 0xFFu) * fator) >> 8;
    const uint32_t a = cor & 0xFFu;

    /* Garante saturação a 255 caso fator == 256 */
    const uint32_t r_final = (r > 255u) ? 255u : r;
    const uint32_t g_final = (g > 255u) ? 255u : g;
    const uint32_t b_final = (b > 255u) ? 255u : b;

    return (r_final << 24) | (g_final << 16) | (b_final << 8) | a;
}

uint32_t modular_cores_rgba(uint32_t cor_base, uint32_t cor_luz) {
    /* Multiplica duas cores entre si (útil para texturas * cor do vértice) */
    const uint32_t r = (((cor_base >> 24) & 0xFFu) * ((cor_luz >> 24) & 0xFFu) + 128u) >> 8;
    const uint32_t g = (((cor_base >> 16) & 0xFFu) * ((cor_luz >> 16) & 0xFFu) + 128u) >> 8;
    const uint32_t b = (((cor_base >> 8)  & 0xFFu) * ((cor_luz >> 8)  & 0xFFu) + 128u) >> 8;
    const uint32_t a = ((cor_base & 0xFFu) * (cor_luz & 0xFFu) + 128u) >> 8;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

uint32_t somar_cores_saturadas(uint32_t cor_a, uint32_t cor_b) {
    /* Soma aditiva com saturação (útil para brilho especular ou partículas) */
    uint32_t r = ((cor_a >> 24) & 0xFFu) + ((cor_b >> 24) & 0xFFu);
    uint32_t g = ((cor_a >> 16) & 0xFFu) + ((cor_b >> 16) & 0xFFu);
    uint32_t b = ((cor_a >> 8)  & 0xFFu) + ((cor_b >> 8)  & 0xFFu);
    uint32_t a = (cor_a & 0xFFu) + (cor_b & 0xFFu);

    if (r > 255u) r = 255u;
    if (g > 255u) g = 255u;
    if (b > 255u) b = 255u;
    if (a > 255u) a = 255u;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

uint32_t misturar_cores_alfa(uint32_t cor_fundo, uint32_t cor_frente) {
    const uint32_t alfa = cor_frente & 0xFFu;

    /* Atalhos rápidos para opacidade total ou transparência total */
    if (alfa == 255u) return cor_frente;
    if (alfa == 0u)   return cor_fundo;

    const uint32_t inv_alfa = 255u - alfa;

    /* Fórmula: (frente * alfa + fundo * (255 - alfa)) / 255
     * Aproximação rápida sem divisão: (x + 1 + (x >> 8)) >> 8 é exata para 0..255 */
    const uint32_t r_mistura = ((cor_frente >> 24) & 0xFFu) * alfa + ((cor_fundo >> 24) & 0xFFu) * inv_alfa;
    const uint32_t g_mistura = ((cor_frente >> 16) & 0xFFu) * alfa + ((cor_fundo >> 16) & 0xFFu) * inv_alfa;
    const uint32_t b_mistura = ((cor_frente >> 8)  & 0xFFu) * alfa + ((cor_fundo >> 8)  & 0xFFu) * inv_alfa;

    const uint32_t r = (r_mistura + 1u + (r_mistura >> 8)) >> 8;
    const uint32_t g = (g_mistura + 1u + (g_mistura >> 8)) >> 8;
    const uint32_t b = (b_mistura + 1u + (b_mistura >> 8)) >> 8;

    /* Canal alfa resultante (compositing Porter-Duff "Over") */
    const uint32_t a_fundo = cor_fundo & 0xFFu;
    const uint32_t a_mistura = alfa * 255u + a_fundo * inv_alfa;
    const uint32_t a = (a_mistura + 1u + (a_mistura >> 8)) >> 8;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

uint32_t interpolar_cores_rgba(uint32_t início, uint32_t fim, float fator) {
    const float clamped = limitar_valor(fator, 0.0f, 1.0f);
    const uint32_t t = (uint32_t)(clamped * 256.0f + 0.5f);
    const uint32_t inv_t = 256u - t;

    const uint32_t r = (((início >> 24) & 0xFFu) * inv_t + ((fim >> 24) & 0xFFu) * t) >> 8;
    const uint32_t g = (((início >> 16) & 0xFFu) * inv_t + ((fim >> 16) & 0xFFu) * t) >> 8;
    const uint32_t b = (((início >> 8)  & 0xFFu) * inv_t + ((fim >> 8)  & 0xFFu) * t) >> 8;
    const uint32_t a = ((início & 0xFFu) * inv_t + (fim & 0xFFu) * t) >> 8;

    return (r << 24) | (g << 16) | (b << 8) | a;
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

/* =========================================================================
 * PRIMITIVAS 2D
 * ========================================================================= */

void desenhar_linha_2d(Tela *tela, int x0, int y0, int x1, int y1, uint32_t cor_rgba) {
    /* Algoritmo inteiro de Bresenham */
    const int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    const int dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    const int passo_x = (x0 < x1) ? 1 : -1;
    const int passo_y = (y0 < y1) ? 1 : -1;
    int erro = dx - dy;

    while (true) {
        desenhar_píxel_seguro(tela, x0, y0, cor_rgba);
        if (x0 == x1 && y0 == y1) break;

        const int erro2 = 2 * erro;
        if (erro2 > -dy) {
            erro -= dy;
            x0 += passo_x;
        }
        if (erro2 < dx) {
            erro += dx;
            y0 += passo_y;
        }
    }
}

void desenhar_retângulo_preenchido(Tela *tela, int x, int y, int largura, int altura, uint32_t cor_rgba) {
    if (!tela || !tela->píxeis || largura <= 0 || altura <= 0) return;

    const int x_início = (x < 0) ? 0 : x;
    const int y_início = (y < 0) ? 0 : y;
    const int x_fim = (x + largura > tela->largura) ? tela->largura : (x + largura);
    const int y_fim = (y + altura > tela->altura) ? tela->altura : (y + altura);

    for (int py = y_início; py < y_fim; ++py) {
        uint32_t *restrict linha = &tela->píxeis[(size_t)py * (size_t)tela->largura];
        for (int px = x_início; px < x_fim; ++px) {
            linha[px] = cor_rgba;
        }
    }
}

void desenhar_triângulo_contorno(Tela *tela, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t cor_rgba) {
    desenhar_linha_2d(tela, x0, y0, x1, y1, cor_rgba);
    desenhar_linha_2d(tela, x1, y1, x2, y2, cor_rgba);
    desenhar_linha_2d(tela, x2, y2, x0, y0, cor_rgba);
}

/* =========================================================================
 * GEOMETRIA E RECORTE (CLIPPING)
 * ========================================================================= */

static VérticeProjetado interpolar_vértice_projetado(VérticeProjetado a, VérticeProjetado b, float t) {
    return (VérticeProjetado){
        .posição_clip = interpolar_vetores4(a.posição_clip, b.posição_clip, t),
        .normal       = normalizar_vetor3(interpolar_vetores3(a.normal, b.normal, t)),
        .uv           = interpolar_vetores2(a.uv, b.uv, t),
        .cor          = interpolar_cores_rgba(a.cor, b.cor, t)
    };
}

typedef enum {
    PLANO_ESQUERDA = 0,
    PLANO_DIREITA,
    PLANO_BAIXO,
    PLANO_CIMA,
    PLANO_PRÓXIMO,
    PLANO_DISTANTE
} ÍndicePlanoFrustum;

static inline float avaliar_distância_plano(Vetor4 p, ÍndicePlanoFrustum plano) {
    /* Retorna >= 0 se o vértice estiver dentro do semi-espaço visível */
    switch (plano) {
        case PLANO_ESQUERDA: return p.w + p.x;
        case PLANO_DIREITA:  return p.w - p.x;
        case PLANO_BAIXO:    return p.w + p.y;
        case PLANO_CIMA:     return p.w - p.y;
        case PLANO_PRÓXIMO:  return p.z;
        case PLANO_DISTANTE: return p.w - p.z;
        default:             return 0.0f;
    }
}

static int recortar_polígono_contra_plano(
    const VérticeProjetado *entrada,
    int contagem_entrada,
    VérticeProjetado *saída,
    ÍndicePlanoFrustum plano
) {
    int contagem_saída = 0;

    for (int i = 0; i < contagem_entrada; ++i) {
        const VérticeProjetado atual = entrada[i];
        const VérticeProjetado anterior = entrada[(i + contagem_entrada - 1) % contagem_entrada];

        const float dist_atual = avaliar_distância_plano(atual.posição_clip, plano);
        const float dist_anterior = avaliar_distância_plano(anterior.posição_clip, plano);

        const bool atual_dentro = (dist_atual >= 0.0f);
        const bool anterior_dentro = (dist_anterior >= 0.0f);

        if (atual_dentro != anterior_dentro) {
            const float denom = dist_anterior - dist_atual;
            const float t = (calcular_valor_absoluto(denom) > ÉPSILON)
                            ? (dist_anterior / denom)
                            : 0.0f;
            saída[contagem_saída++] = interpolar_vértice_projetado(anterior, atual, t);
        }

        if (atual_dentro) {
            saída[contagem_saída++] = atual;
        }
    }

    return contagem_saída;
}

static bool verificar_rejeição_trivial(const VérticeProjetado tri[3]) {
    /* Se todos os 3 vértices estiverem fora do mesmo plano, o triângulo é invisível */
    for (int plano = 0; plano < 6; ++plano) {
        if (avaliar_distância_plano(tri[0].posição_clip, (ÍndicePlanoFrustum)plano) < 0.0f &&
            avaliar_distância_plano(tri[1].posição_clip, (ÍndicePlanoFrustum)plano) < 0.0f &&
            avaliar_distância_plano(tri[2].posição_clip, (ÍndicePlanoFrustum)plano) < 0.0f) {
            return true;
        }
    }
    return false;
}

static bool verificar_aceitação_trivial(const VérticeProjetado tri[3]) {
    /* Se todos os 3 vértices estiverem dentro dos 6 planos, não precisa de recorte */
    for (int i = 0; i < 3; ++i) {
        const Vetor4 p = tri[i].posição_clip;
        if (p.z < 0.0f || p.z > p.w ||
            p.x < -p.w || p.x > p.w ||
            p.y < -p.w || p.y > p.w) {
            return false;
        }
    }
    return true;
}

int recortar_triângulo_frustum(const VérticeProjetado entrada[3], VérticeProjetado saída[MÁXIMO_VÉRTICES_RECORTE]) {
    /* 1. Caminho rápido: triângulo totalmente fora */
    if (verificar_rejeição_trivial(entrada)) {
        return 0;
    }

    /* 2. Caminho rápido: triângulo totalmente dentro do ecrã (90%+ dos casos) */
    if (verificar_aceitação_trivial(entrada)) {
        saída[0] = entrada[0];
        saída[1] = entrada[1];
        saída[2] = entrada[2];
        return 3;
    }

    /* 3. Recorte iterativo pelos 6 planos usando dois buffers alternados na stack */
    VérticeProjetado buffer_a[MÁXIMO_VÉRTICES_RECORTE];
    VérticeProjetado buffer_b[MÁXIMO_VÉRTICES_RECORTE];

    buffer_a[0] = entrada[0];
    buffer_a[1] = entrada[1];
    buffer_a[2] = entrada[2];
    int contagem = 3;

    contagem = recortar_polígono_contra_plano(buffer_a, contagem, buffer_b, PLANO_PRÓXIMO);
    if (contagem < 3) return 0;

    contagem = recortar_polígono_contra_plano(buffer_b, contagem, buffer_a, PLANO_DISTANTE);
    if (contagem < 3) return 0;

    contagem = recortar_polígono_contra_plano(buffer_a, contagem, buffer_b, PLANO_ESQUERDA);
    if (contagem < 3) return 0;

    contagem = recortar_polígono_contra_plano(buffer_b, contagem, buffer_a, PLANO_DIREITA);
    if (contagem < 3) return 0;

    contagem = recortar_polígono_contra_plano(buffer_a, contagem, buffer_b, PLANO_BAIXO);
    if (contagem < 3) return 0;

    contagem = recortar_polígono_contra_plano(buffer_b, contagem, saída, PLANO_CIMA);
    return (contagem >= 3) ? contagem : 0;
}

VérticeEcrã mapear_para_ecrã(VérticeProjetado v, int largura_tela, int altura_tela) {
    const float inv_w = (calcular_valor_absoluto(v.posição_clip.w) > ÉPSILON)
                        ? (1.0f / v.posição_clip.w)
                        : 1.0f;

    /* Divisão perspetiva para NDC [-1, 1] em X/Y e [0, 1] em Z */
    const float ndc_x = v.posição_clip.x * inv_w;
    const float ndc_y = v.posição_clip.y * inv_w;
    const float ndc_z = v.posição_clip.z * inv_w;

    /* Transformação de Viewport (inverte Y porque no ecrã Y cresce para baixo) */
    const float ecrã_x = (ndc_x + 1.0f) * 0.5f * (float)largura_tela;
    const float ecrã_y = (1.0f - ndc_y) * 0.5f * (float)altura_tela;

    return (VérticeEcrã){
        .posição_ecrã = { .x = ecrã_x, .y = ecrã_y, .z = ndc_z },
        .inverso_w    = inv_w,
        .normal       = v.normal,
        .uv           = { .x = v.uv.x * inv_w, .y = v.uv.y * inv_w },
        .cor          = v.cor
    };
}

bool verificar_face_traseira(Vetor3 v0, Vetor3 v1, Vetor3 v2) {
    /* Em coordenadas de ecrã (Y para baixo), triângulos no sentido anti-horário (CCW)
     * têm área com sinal negativa. Descartamos faces viradas para trás (CW). */
    const float aresta_x1 = v1.x - v0.x;
    const float aresta_y1 = v1.y - v0.y;
    const float aresta_x2 = v2.x - v0.x;
    const float aresta_y2 = v2.y - v0.y;

    const float área_dupla = aresta_x1 * aresta_y2 - aresta_y1 * aresta_x2;
    return área_dupla >= 0.0f;
}

/* =========================================================================
 * RASTERIZAÇÃO 3D (EQUAÇÕES DE ARESTA E BARICÊNTRICAS)
 * ========================================================================= */

static inline float calcular_função_aresta(float ax, float ay, float bx, float by, float px, float py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}

void rasterizar_triângulo_plano(Tela *tela, VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2, uint32_t cor_rgba) {
    const Vetor3 p0 = v0.posição_ecrã;
    const Vetor3 p1 = v1.posição_ecrã;
    const Vetor3 p2 = v2.posição_ecrã;

    const float área_dupla = calcular_função_aresta(p0.x, p0.y, p1.x, p1.y, p2.x, p2.y);
    if (calcular_valor_absoluto(área_dupla) < ÉPSILON) return;

    const float inv_área = 1.0f / área_dupla;

    /* Caixa envolvente (Bounding Box) recortada aos limites da tela */
    int mín_x = (int)obter_mínimo(p0.x, obter_mínimo(p1.x, p2.x));
    int mín_y = (int)obter_mínimo(p0.y, obter_mínimo(p1.y, p2.y));
    int máx_x = (int)obter_máximo(p0.x, obter_máximo(p1.x, p2.x)) + 1;
    int máx_y = (int)obter_máximo(p0.y, obter_máximo(p1.y, p2.y)) + 1;

    if (mín_x < 0) mín_x = 0;
    if (mín_y < 0) mín_y = 0;
    if (máx_x > tela->largura) máx_x = tela->largura;
    if (máx_y > tela->altura) máx_y = tela->altura;

    for (int y = mín_y; y < máx_y; ++y) {
        const float py = (float)y + 0.5f;
        const size_t deslocamento_linha = (size_t)y * (size_t)tela->largura;

        for (int x = mín_x; x < máx_x; ++x) {
            const float px = (float)x + 0.5f;

            /* Pesos baricêntricos não normalizados */
            const float w0 = calcular_função_aresta(p1.x, p1.y, p2.x, p2.y, px, py);
            const float w1 = calcular_função_aresta(p2.x, p2.y, p0.x, p0.y, px, py);
            const float w2 = calcular_função_aresta(p0.x, p0.y, p1.x, p1.y, px, py);

            /* Aceita se todos os pesos tiverem o mesmo sinal da área */
            if ((w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f && área_dupla > 0.0f) ||
                (w0 <= 0.0f && w1 <= 0.0f && w2 <= 0.0f && área_dupla < 0.0f)) {

                const float b0 = w0 * inv_área;
                const float b1 = w1 * inv_área;
                const float b2 = w2 * inv_área;

                /* Interpolação linear da profundidade NDC [0.0, 1.0] */
                const float z = b0 * p0.z + b1 * p1.z + b2 * p2.z;
                const size_t índice = deslocamento_linha + (size_t)x;

                if (z < tela->profundidade[índice]) {
                    tela->profundidade[índice] = z;
                    tela->píxeis[índice] = cor_rgba;
                }
            }
        }
    }
}

void rasterizar_triângulo_interpolado(Tela *tela, VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2) {
    const Vetor3 p0 = v0.posição_ecrã;
    const Vetor3 p1 = v1.posição_ecrã;
    const Vetor3 p2 = v2.posição_ecrã;

    const float área_dupla = calcular_função_aresta(p0.x, p0.y, p1.x, p1.y, p2.x, p2.y);
    if (calcular_valor_absoluto(área_dupla) < ÉPSILON) return;

    const float inv_área = 1.0f / área_dupla;

    /* Desempacota as cores dos 3 vértices fora dos ciclos para máxima velocidade */
    uint8_t r0, g0, b0_cor, a0;
    uint8_t r1, g1, b1_cor, a1;
    uint8_t r2, g2, b2_cor, a2;
    desempacotar_cor_rgba(v0.cor, &r0, &g0, &b0_cor, &a0);
    desempacotar_cor_rgba(v1.cor, &r1, &g1, &b1_cor, &a1);
    desempacotar_cor_rgba(v2.cor, &r2, &g2, &b2_cor, &a2);

    int mín_x = (int)obter_mínimo(p0.x, obter_mínimo(p1.x, p2.x));
    int mín_y = (int)obter_mínimo(p0.y, obter_mínimo(p1.y, p2.y));
    int máx_x = (int)obter_máximo(p0.x, obter_máximo(p1.x, p2.x)) + 1;
    int máx_y = (int)obter_máximo(p0.y, obter_máximo(p1.y, p2.y)) + 1;

    if (mín_x < 0) mín_x = 0;
    if (mín_y < 0) mín_y = 0;
    if (máx_x > tela->largura) máx_x = tela->largura;
    if (máx_y > tela->altura) máx_y = tela->altura;

    for (int y = mín_y; y < máx_y; ++y) {
        const float py = (float)y + 0.5f;
        const size_t deslocamento_linha = (size_t)y * (size_t)tela->largura;

        for (int x = mín_x; x < máx_x; ++x) {
            const float px = (float)x + 0.5f;

            const float w0 = calcular_função_aresta(p1.x, p1.y, p2.x, p2.y, px, py);
            const float w1 = calcular_função_aresta(p2.x, p2.y, p0.x, p0.y, px, py);
            const float w2 = calcular_função_aresta(p0.x, p0.y, p1.x, p1.y, px, py);

            if ((w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f && área_dupla > 0.0f) ||
                (w0 <= 0.0f && w1 <= 0.0f && w2 <= 0.0f && área_dupla < 0.0f)) {

                const float bar0 = w0 * inv_área;
                const float bar1 = w1 * inv_área;
                const float bar2 = w2 * inv_área;

                const float z = bar0 * p0.z + bar1 * p1.z + bar2 * p2.z;
                const size_t índice = deslocamento_linha + (size_t)x;

                if (z < tela->profundidade[índice]) {
                    /* Correção de perspetiva: interpola 1/w e recupera w real */
                    const float inv_w_interp = bar0 * v0.inverso_w + bar1 * v1.inverso_w + bar2 * v2.inverso_w;
                    const float w_real = 1.0f / inv_w_interp;

                    const float p_bar0 = (bar0 * v0.inverso_w) * w_real;
                    const float p_bar1 = (bar1 * v1.inverso_w) * w_real;
                    const float p_bar2 = (bar2 * v2.inverso_w) * w_real;

                    const uint8_t r = (uint8_t)(p_bar0 * (float)r0 + p_bar1 * (float)r1 + p_bar2 * (float)r2);
                    const uint8_t g = (uint8_t)(p_bar0 * (float)g0 + p_bar1 * (float)g1 + p_bar2 * (float)g2);
                    const uint8_t b = (uint8_t)(p_bar0 * (float)b0_cor + p_bar1 * (float)b1_cor + p_bar2 * (float)b2_cor);
                    const uint8_t a = (uint8_t)(p_bar0 * (float)a0 + p_bar1 * (float)a1 + p_bar2 * (float)a2);

                    tela->profundidade[índice] = z;
                    tela->píxeis[índice] = empacotar_cor_rgba(r, g, b, a);
                }
            }
        }
    }
}

/* =========================================================================
 * GESTÃO E AMOSTRAGEM DE TEXTURAS
 * ========================================================================= */

Textura criar_textura_vazia(int largura, int altura) {
    Textura tex = { .píxeis = nullptr, .largura = 0, .altura = 0 };
    if (largura <= 0 || altura <= 0) return tex;

    tex.píxeis = malloc((size_t)largura * (size_t)altura * sizeof(uint32_t));
    if (!tex.píxeis) return tex;

    tex.largura = largura;
    tex.altura = altura;
    return tex;
}

void destruir_textura(Textura *textura) {
    if (!textura) return;
    free(textura->píxeis);
    textura->píxeis = nullptr;
    textura->largura = 0;
    textura->altura = 0;
}

static inline float repetir_coordenada_uv(float coord) {
    /* Mantém UVs no intervalo [0.0f, 1.0f) permitindo repetição (tiling) sem fmodf() */
    const int inteiro = (int)coord - (coord < 0.0f ? 1 : 0);
    return coord - (float)inteiro;
}

uint32_t amostrar_textura_vizinho_próximo(const Textura *textura, float u, float v) {
    if (!textura || !textura->píxeis) return COR_MAGENTA;

    const float u_rep = repetir_coordenada_uv(u);
    const float v_rep = repetir_coordenada_uv(v);

    int x = (int)(u_rep * (float)textura->largura);
    int y = (int)(v_rep * (float)textura->altura);

    if (x >= textura->largura) x = textura->largura - 1;
    if (y >= textura->altura)  y = textura->altura - 1;

    return textura->píxeis[(size_t)y * (size_t)textura->largura + (size_t)x];
}

static inline int limitar_inteiro(int valor, int mínimo, int máximo) {
    if (valor < mínimo) return mínimo;
    if (valor > máximo) return máximo;
    return valor;
}

float calcular_chão(float x) {
    const int i = (int)x;
    return (x < (float)i) ? (float)(i - 1) : (float)i;
}

uint32_t amostrar_textura_bilinear(const Textura *textura, float u, float v) {
    if (!textura || !textura->píxeis || textura->largura <= 0 || textura->altura <= 0) {
        return 0xFFFFFFFFu;
    }

    /* Limita u e v a [0, 1] para evitar que as arestas do cubo misturem téxeis opostos */
    const float u_lim = limitar_valor(u, 0.0f, 1.0f);
    const float v_lim = limitar_valor(v, 0.0f, 1.0f);

    const float fx = u_lim * (float)textura->largura - 0.5f;
    const float fy = v_lim * (float)textura->altura - 0.5f;

    const int x0_base = (int)calcular_chão(fx);
    const int y0_base = (int)calcular_chão(fy);

    const float tx = fx - (float)x0_base;
    const float ty = fy - (float)y0_base;

    /* Clamp-to-Edge: não faz wrap entre a borda esquerda (branca) e direita (azul) */
    const int x0 = limitar_inteiro(x0_base, 0, textura->largura - 1);
    const int y0 = limitar_inteiro(y0_base, 0, textura->altura - 1);
    const int x1 = limitar_inteiro(x0_base + 1, 0, textura->largura - 1);
    const int y1 = limitar_inteiro(y0_base + 1, 0, textura->altura - 1);

    const uint32_t c00 = textura->píxeis[(size_t)y0 * (size_t)textura->largura + (size_t)x0];
    const uint32_t c10 = textura->píxeis[(size_t)y0 * (size_t)textura->largura + (size_t)x1];
    const uint32_t c01 = textura->píxeis[(size_t)y1 * (size_t)textura->largura + (size_t)x0];
    const uint32_t c11 = textura->píxeis[(size_t)y1 * (size_t)textura->largura + (size_t)x1];

    const uint32_t topo = interpolar_cores_rgba(c00, c10, tx);
    const uint32_t base = interpolar_cores_rgba(c01, c11, tx);
    return interpolar_cores_rgba(topo, base, ty);
}

/* =========================================================================
 * IMPLEMENTAÇÃO DE MIPMAPPING
 * ========================================================================= */

static inline uint32_t misturar_quatro_píxeis_rgba(uint32_t c00, uint32_t c10, uint32_t c01, uint32_t c11) {
    const uint32_t r = (((c00 >> 24) & 0xFFu) + ((c10 >> 24) & 0xFFu) + ((c01 >> 24) & 0xFFu) + ((c11 >> 24) & 0xFFu) + 2u) >> 2;
    const uint32_t g = (((c00 >> 16) & 0xFFu) + ((c10 >> 16) & 0xFFu) + ((c01 >> 16) & 0xFFu) + ((c11 >> 16) & 0xFFu) + 2u) >> 2;
    const uint32_t b = (((c00 >>  8) & 0xFFu) + ((c10 >>  8) & 0xFFu) + ((c01 >>  8) & 0xFFu) + ((c11 >>  8) & 0xFFu) + 2u) >> 2;
    const uint32_t a = ((c00 & 0xFFu) + (c10 & 0xFFu) + (c01 & 0xFFu) + (c11 & 0xFFu) + 2u) >> 2;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

TexturaMipmap criar_textura_mipmap(const Textura *base) {
    TexturaMipmap mip = { .num_níveis = 0 };
    if (!base || !base->píxeis || base->largura <= 0 || base->altura <= 0) return mip;

    /* Nível 0: cópia da textura original */
    const size_t total_base = (size_t)base->largura * (size_t)base->altura;
    uint32_t *cópia = malloc(total_base * sizeof(uint32_t));
    if (!cópia) return mip;

    for (size_t i = 0; i < total_base; ++i) {
        cópia[i] = base->píxeis[i];
    }

    mip.níveis[0] = (Textura){ .píxeis = cópia, .largura = base->largura, .altura = base->altura };
    mip.num_níveis = 1;

    /* Gera os níveis seguintes até atingir 1x1 ou o limite máximo */
    while (mip.num_níveis < MÁX_NÍVEIS_MIPMAP) {
        const Textura *ant = &mip.níveis[mip.num_níveis - 1];
        if (ant->largura == 1 && ant->altura == 1) break;

        const int nova_larg = (ant->largura > 1) ? (ant->largura >> 1) : 1;
        const int nova_alt  = (ant->altura > 1)  ? (ant->altura >> 1)  : 1;

        uint32_t *dados = malloc((size_t)nova_larg * (size_t)nova_alt * sizeof(uint32_t));
        if (!dados) break;

        for (int y = 0; y < nova_alt; ++y) {
            const int y0 = y * 2;
            const int y1 = (y0 + 1 < ant->altura) ? (y0 + 1) : y0;

            for (int x = 0; x < nova_larg; ++x) {
                const int x0 = x * 2;
                const int x1 = (x0 + 1 < ant->largura) ? (x0 + 1) : x0;

                const uint32_t c00 = ant->píxeis[(size_t)y0 * (size_t)ant->largura + (size_t)x0];
                const uint32_t c10 = ant->píxeis[(size_t)y0 * (size_t)ant->largura + (size_t)x1];
                const uint32_t c01 = ant->píxeis[(size_t)y1 * (size_t)ant->largura + (size_t)x0];
                const uint32_t c11 = ant->píxeis[(size_t)y1 * (size_t)ant->largura + (size_t)x1];

                dados[(size_t)y * (size_t)nova_larg + (size_t)x] = misturar_quatro_píxeis_rgba(c00, c10, c01, c11);
            }
        }

        mip.níveis[mip.num_níveis++] = (Textura){ .píxeis = dados, .largura = nova_larg, .altura = nova_alt };
    }

    return mip;
}

void destruir_textura_mipmap(TexturaMipmap *mipmap) {
    if (!mipmap) return;
    for (int i = 0; i < mipmap->num_níveis; ++i) {
        free(mipmap->níveis[i].píxeis);
        mipmap->níveis[i].píxeis = nullptr;
    }
    mipmap->num_níveis = 0;
}

uint32_t amostrar_textura_trilinear(const TexturaMipmap *mipmap, float u, float v, float nível_lod) {
    if (!mipmap || mipmap->num_níveis == 0) return COR_BRANCA;

    const float lod_máx = (float)(mipmap->num_níveis - 1);
    if (nível_lod <= 0.0f) {
        return amostrar_textura_bilinear(&mipmap->níveis[0], u, v);
    }
    if (nível_lod >= lod_máx) {
        return amostrar_textura_bilinear(&mipmap->níveis[mipmap->num_níveis - 1], u, v);
    }

    const int nível_base = (int)nível_lod;
    const float fração = nível_lod - (float)nível_base;

    const uint32_t cor_nível0 = amostrar_textura_bilinear(&mipmap->níveis[nível_base], u, v);
    const uint32_t cor_nível1 = amostrar_textura_bilinear(&mipmap->níveis[nível_base + 1], u, v);

    return interpolar_cores_rgba(cor_nível0, cor_nível1, fração);
}

float calcular_log2_rápido(float x) {
    if (x <= 0.0f) return 0.0f;
    union { float f; uint32_t u; } conv = { .f = x };
    const float expoente = (float)((int)((conv.u >> 23) & 0xFFu) - 127);
    conv.u = (conv.u & 0x007FFFFFu) | 0x3F800000u; /* Mantissa normalizada em [1, 2) */
    /* Aproximação linear da mantissa: log2(1 + m) ≈ m - 0.344845 * m * (1 - m) */
    const float m = conv.f - 1.0f;
    return expoente + m + 0.344845f * m * (1.0f - m);
}

/* =========================================================================
 * SHADERS PROGRAMÁVEIS POR SOFTWARE
 * ========================================================================= */

VérticeProjetado executar_shader_vértice(
    VérticeEntrada entrada,
    Matriz4 matriz_modelo,
    Matriz4 matriz_mvp
) {
    const Vetor4 pos_homogénea = converter_vetor3_para_vetor4(entrada.posição, 1.0f);

    return (VérticeProjetado){
        .posição_clip = multiplicar_vetor_por_matriz(pos_homogénea, matriz_mvp),
        .normal       = normalizar_vetor3(transformar_direção_por_matriz(entrada.normal, matriz_modelo)),
        .uv           = entrada.uv,
        .cor          = entrada.cor
    };
}

uint32_t executar_shader_fragmento_phong(
    uint32_t cor_base,
    Vetor3 normal_interpolada,
    Vetor3 direção_vista,
    LuzDirecional luz
) {
    const Vetor3 n = normalizar_vetor3(normal_interpolada);
    const float cos_difuso = obter_máximo(calcular_produto_escalar3(n, luz.direção), 0.0f);

    /* Soma luz ambiente + difusa */
    const float fator_difuso = limitar_valor(luz.intensidade_ambiente + cos_difuso, 0.0f, 1.0f);
    const uint32_t cor_iluminada = multiplicar_cor_por_intensidade(
        modular_cores_rgba(cor_base, luz.cor_luz),
        fator_difuso
    );

    /* Cálculo especular (Blinn-Phong) apenas se a superfície estiver virada para a luz */
    if (cos_difuso > 0.0f && luz.força_especular > 0.0f) {
        const Vetor3 meio_vetor = normalizar_vetor3(somar_vetores3(luz.direção, direção_vista));
        const float cos_especular = obter_máximo(calcular_produto_escalar3(n, meio_vetor), 0.0f);

        if (cos_especular > 0.0f) {
            const float fator_brilho = calcular_potência_inteira(cos_especular, (int)luz.brilho_especular);
            const float intensidade_esp = limitar_valor(fator_brilho * luz.força_especular, 0.0f, 1.0f);
            const uint32_t cor_especular = multiplicar_cor_por_intensidade(luz.cor_luz, intensidade_esp);

            return somar_cores_saturadas(cor_iluminada, cor_especular);
        }
    }

    return cor_iluminada;
}

/* =========================================================================
 * RASTERIZADOR COMPLETO (TEXTURA + ILUMINAÇÃO POR PÍXEL)
 * ========================================================================= */

#define TAMANHO_BLOCO_RASTER 8

typedef struct {
    float valor_inicial;
    float passo_x;
    float passo_y;
} GradienteAresta;

typedef struct {
    float dz_dx, dz_dy;
    float dinvw_dx, dinvw_dy;
    float du_dx, du_dy;
    float dv_dx, dv_dy;
    float dnx_dx, dnx_dy;
    float dny_dx, dny_dy;
    float dnz_dx, dnz_dy;
} DerivadasAtributos;

static inline float calcular_nível_lod_mipmap(
    const TexturaMipmap *mipmap,
    DerivadasAtributos d,
    float inv_w
) {
    if (!mipmap || mipmap->num_níveis <= 1 || inv_w <= ÉPSILON) {
        return 0.0f;
    }

    const float w_bloco = 1.0f / inv_w;
    const float larg_tex = (float)mipmap->níveis[0].largura;
    const float alt_tex  = (float)mipmap->níveis[0].altura;

    const float dudx = d.du_dx * w_bloco * larg_tex;
    const float dvdx = d.dv_dx * w_bloco * alt_tex;
    const float dudy = d.du_dy * w_bloco * larg_tex;
    const float dvdy = d.dv_dy * w_bloco * alt_tex;

    const float rho_quad_x = dudx * dudx + dvdx * dvdx;
    const float rho_quad_y = dudy * dudy + dvdy * dvdy;
    const float rho_quad = obter_máximo(rho_quad_x, rho_quad_y);

    return 0.5f * calcular_log2_rápido(rho_quad);
}

typedef struct {
    float z, invw, u, v;
    float nx, ny, nz;
} EstadoAtributos;

static inline float calcular_aresta_tex(float ax, float ay, float bx, float by, float px, float py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}

static inline GradienteAresta criar_gradiente_aresta(
    float ax, float ay, float bx, float by,
    float x_início, float y_início
) {
    const float passo_x = by - ay;
    const float passo_y = -(bx - ax);
    return (GradienteAresta){
        .valor_inicial = (x_início - ax) * passo_x + (y_início - ay) * passo_y,
        .passo_x = passo_x,
        .passo_y = passo_y
    };
}

static inline bool bloco_fora_aresta(float c00, float c10, float c01, float c11, float sinal) {
    return (sinal > 0.0f)
        ? (c00 < 0.0f && c10 < 0.0f && c01 < 0.0f && c11 < 0.0f)
        : (c00 > 0.0f && c10 > 0.0f && c01 > 0.0f && c11 > 0.0f);
}

static inline bool bloco_dentro_aresta(float c00, float c10, float c01, float c11, float sinal) {
    return (sinal > 0.0f)
        ? (c00 >= 0.0f && c10 >= 0.0f && c01 >= 0.0f && c11 >= 0.0f)
        : (c00 <= 0.0f && c10 <= 0.0f && c01 <= 0.0f && c11 <= 0.0f);
}

static inline DerivadasAtributos calcular_derivadas_atributos(
    GradienteAresta g0, GradienteAresta g1, GradienteAresta g2,
    VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2, float inv_área
) {
    const Vetor3 n0 = multiplicar_vetor3_escalar(v0.normal, v0.inverso_w);
    const Vetor3 n1 = multiplicar_vetor3_escalar(v1.normal, v1.inverso_w);
    const Vetor3 n2 = multiplicar_vetor3_escalar(v2.normal, v2.inverso_w);

    return (DerivadasAtributos){
        .dz_dx = (g0.passo_x * v0.posição_ecrã.z + g1.passo_x * v1.posição_ecrã.z + g2.passo_x * v2.posição_ecrã.z) * inv_área,
        .dz_dy = (g0.passo_y * v0.posição_ecrã.z + g1.passo_y * v1.posição_ecrã.z + g2.passo_y * v2.posição_ecrã.z) * inv_área,
        .dinvw_dx = (g0.passo_x * v0.inverso_w + g1.passo_x * v1.inverso_w + g2.passo_x * v2.inverso_w) * inv_área,
        .dinvw_dy = (g0.passo_y * v0.inverso_w + g1.passo_y * v1.inverso_w + g2.passo_y * v2.inverso_w) * inv_área,
        .du_dx = (g0.passo_x * v0.uv.x + g1.passo_x * v1.uv.x + g2.passo_x * v2.uv.x) * inv_área,
        .du_dy = (g0.passo_y * v0.uv.x + g1.passo_y * v1.uv.x + g2.passo_y * v2.uv.x) * inv_área,
        .dv_dx = (g0.passo_x * v0.uv.y + g1.passo_x * v1.uv.y + g2.passo_x * v2.uv.y) * inv_área,
        .dv_dy = (g0.passo_y * v0.uv.y + g1.passo_y * v1.uv.y + g2.passo_y * v2.uv.y) * inv_área,
        .dnx_dx = (g0.passo_x * n0.x + g1.passo_x * n1.x + g2.passo_x * n2.x) * inv_área,
        .dnx_dy = (g0.passo_y * n0.x + g1.passo_y * n1.x + g2.passo_y * n2.x) * inv_área,
        .dny_dx = (g0.passo_x * n0.y + g1.passo_x * n1.y + g2.passo_x * n2.y) * inv_área,
        .dny_dy = (g0.passo_y * n0.y + g1.passo_y * n1.y + g2.passo_y * n2.y) * inv_área,
        .dnz_dx = (g0.passo_x * n0.z + g1.passo_x * n1.z + g2.passo_x * n2.z) * inv_área,
        .dnz_dy = (g0.passo_y * n0.z + g1.passo_y * n1.z + g2.passo_y * n2.z) * inv_área
    };
}

static inline void avançar_atributos_x(EstadoAtributos *est, DerivadasAtributos d, float escala) {
    est->z += d.dz_dx * escala;
    est->invw += d.dinvw_dx * escala;
    est->u += d.du_dx * escala;
    est->v += d.dv_dx * escala;
    est->nx += d.dnx_dx * escala;
    est->ny += d.dny_dx * escala;
    est->nz += d.dnz_dx * escala;
}

static inline void avançar_atributos_y(EstadoAtributos *est, DerivadasAtributos d, float escala) {
    est->z += d.dz_dy * escala;
    est->invw += d.dinvw_dy * escala;
    est->u += d.du_dy * escala;
    est->v += d.dv_dy * escala;
    est->nx += d.dnx_dy * escala;
    est->ny += d.dny_dy * escala;
    est->nz += d.dnz_dy * escala;
}

static inline void desenhar_fragmento_bloco(
    Tela *tela, size_t índice, EstadoAtributos est,
    const Textura *textura, LuzDirecional luz, bool usar_bilinear
) {
    if (est.z >= tela->profundidade[índice]) return;

    const float w_real = 1.0f / est.invw;
    uint32_t cor_téxel = COR_BRANCA;
    if (textura && textura->píxeis) {
        cor_téxel = usar_bilinear
            ? amostrar_textura_bilinear(textura, est.u * w_real, est.v * w_real)
            : amostrar_textura_vizinho_próximo(textura, est.u * w_real, est.v * w_real);
    }

    if ((cor_téxel & 0xFFu) != 0u) {
        const Vetor3 normal = { est.nx * w_real, est.ny * w_real, est.nz * w_real };
        const Vetor3 vista = { 0.0f, 0.0f, 1.0f };
        tela->profundidade[índice] = est.z;
        tela->píxeis[índice] = executar_shader_fragmento_phong(cor_téxel, normal, vista, luz);
    }
}

static inline void processar_bloco_8x8(
    Tela *tela, int bx, int by, int mín_x, int mín_y, int máx_x, int máx_y,
    float w0_b, float w1_b, float w2_b, float área_dupla, bool bloco_cheio,
    GradienteAresta g0, GradienteAresta g1, GradienteAresta g2,
    EstadoAtributos est_bloco, DerivadasAtributos d,
    const Textura *textura, LuzDirecional luz, bool usar_bilinear
) {
    const int fim_y = (by + TAMANHO_BLOCO_RASTER < máx_y) ? (by + TAMANHO_BLOCO_RASTER) : máx_y;
    const int fim_x = (bx + TAMANHO_BLOCO_RASTER < máx_x) ? (bx + TAMANHO_BLOCO_RASTER) : máx_x;

    float w0_l = w0_b, w1_l = w1_b, w2_l = w2_b;
    EstadoAtributos est_l = est_bloco;

    for (int y = by; y < fim_y; ++y) {
        const size_t linha_offset = (size_t)y * (size_t)tela->largura;
        float w0 = w0_l, w1 = w1_l, w2 = w2_l;
        EstadoAtributos est = est_l;

        for (int x = bx; x < fim_x; ++x) {
            if (bloco_cheio) {
                desenhar_fragmento_bloco(tela, linha_offset + (size_t)x, est, textura, luz, usar_bilinear);
            } else if (x >= mín_x && y >= mín_y) {
                const bool dentro = (área_dupla > 0.0f)
                    ? (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                    : (w0 <= 0.0f && w1 <= 0.0f && w2 <= 0.0f);
                if (dentro) {
                    desenhar_fragmento_bloco(tela, linha_offset + (size_t)x, est, textura, luz, usar_bilinear);
                }
            }
            w0 += g0.passo_x; w1 += g1.passo_x; w2 += g2.passo_x;
            avançar_atributos_x(&est, d, 1.0f);
        }
        w0_l += g0.passo_y; w1_l += g1.passo_y; w2_l += g2.passo_y;
        avançar_atributos_y(&est_l, d, 1.0f);
    }
}

void rasterizar_triângulo_texturizado(
    Tela *tela, VérticeEcrã v0, VérticeEcrã v1, VérticeEcrã v2,
    const Textura *textura, LuzDirecional luz, bool usar_filtro_bilinear
) {
    const Vetor3 p0 = v0.posição_ecrã, p1 = v1.posição_ecrã, p2 = v2.posição_ecrã;
    const float área_dupla = calcular_aresta_tex(p0.x, p0.y, p1.x, p1.y, p2.x, p2.y);
    if (calcular_valor_absoluto(área_dupla) < ÉPSILON) return;

    int mín_x = (int)obter_mínimo(p0.x, obter_mínimo(p1.x, p2.x));
    int mín_y = (int)obter_mínimo(p0.y, obter_mínimo(p1.y, p2.y));
    int máx_x = (int)obter_máximo(p0.x, obter_máximo(p1.x, p2.x)) + 1;
    int máx_y = (int)obter_máximo(p0.y, obter_máximo(p1.y, p2.y)) + 1;

    if (mín_x < 0) mín_x = 0;
    if (mín_y < 0) mín_y = 0;
    if (máx_x > tela->largura) máx_x = tela->largura;
    if (máx_y > tela->altura) máx_y = tela->altura;
    if (mín_x >= máx_x || mín_y >= máx_y) return;

    const float inv_área = 1.0f / área_dupla;
    const int bloco_mín_x = mín_x & ~(TAMANHO_BLOCO_RASTER - 1);
    const int bloco_mín_y = mín_y & ~(TAMANHO_BLOCO_RASTER - 1);
    const float x_base = (float)bloco_mín_x + 0.5f, y_base = (float)bloco_mín_y + 0.5f;

    const GradienteAresta g0 = criar_gradiente_aresta(p1.x, p1.y, p2.x, p2.y, x_base, y_base);
    const GradienteAresta g1 = criar_gradiente_aresta(p2.x, p2.y, p0.x, p0.y, x_base, y_base);
    const GradienteAresta g2 = criar_gradiente_aresta(p0.x, p0.y, p1.x, p1.y, x_base, y_base);
    const DerivadasAtributos d = calcular_derivadas_atributos(g0, g1, g2, v0, v1, v2, inv_área);

    const float b0 = g0.valor_inicial * inv_área, b1 = g1.valor_inicial * inv_área, b2 = g2.valor_inicial * inv_área;
    const Vetor3 n0 = multiplicar_vetor3_escalar(v0.normal, v0.inverso_w);
    const Vetor3 n1 = multiplicar_vetor3_escalar(v1.normal, v1.inverso_w);
    const Vetor3 n2 = multiplicar_vetor3_escalar(v2.normal, v2.inverso_w);

    EstadoAtributos est_linha = {
        .z = b0 * p0.z + b1 * p1.z + b2 * p2.z,
        .invw = b0 * v0.inverso_w + b1 * v1.inverso_w + b2 * v2.inverso_w,
        .u = b0 * v0.uv.x + b1 * v1.uv.x + b2 * v2.uv.x,
        .v = b0 * v0.uv.y + b1 * v1.uv.y + b2 * v2.uv.y,
        .nx = b0 * n0.x + b1 * n1.x + b2 * n2.x,
        .ny = b0 * n0.y + b1 * n1.y + b2 * n2.y,
        .nz = b0 * n0.z + b1 * n1.z + b2 * n2.z
    };

    const float passo = (float)TAMANHO_BLOCO_RASTER, canto = (float)(TAMANHO_BLOCO_RASTER - 1);
    float w0_l = g0.valor_inicial, w1_l = g1.valor_inicial, w2_l = g2.valor_inicial;

    for (int by = bloco_mín_y; by < máx_y; by += TAMANHO_BLOCO_RASTER) {
        float w0_b = w0_l, w1_b = w1_l, w2_b = w2_l;
        EstadoAtributos est_b = est_linha;

        for (int bx = bloco_mín_x; bx < máx_x; bx += TAMANHO_BLOCO_RASTER) {
            const float w0_10 = w0_b + g0.passo_x * canto, w0_01 = w0_b + g0.passo_y * canto, w0_11 = w0_10 + g0.passo_y * canto;
            const float w1_10 = w1_b + g1.passo_x * canto, w1_01 = w1_b + g1.passo_y * canto, w1_11 = w1_10 + g1.passo_y * canto;
            const float w2_10 = w2_b + g2.passo_x * canto, w2_01 = w2_b + g2.passo_y * canto, w2_11 = w2_10 + g2.passo_y * canto;

            if (!bloco_fora_aresta(w0_b, w0_10, w0_01, w0_11, área_dupla) &&
                !bloco_fora_aresta(w1_b, w1_10, w1_01, w1_11, área_dupla) &&
                !bloco_fora_aresta(w2_b, w2_10, w2_01, w2_11, área_dupla)) {

                const bool cheio = (bx >= mín_x && by >= mín_y) &&
                    bloco_dentro_aresta(w0_b, w0_10, w0_01, w0_11, área_dupla) &&
                    bloco_dentro_aresta(w1_b, w1_10, w1_01, w1_11, área_dupla) &&
                    bloco_dentro_aresta(w2_b, w2_10, w2_01, w2_11, área_dupla);

                processar_bloco_8x8(
                    tela, bx, by, mín_x, mín_y, máx_x, máx_y, w0_b, w1_b, w2_b, área_dupla,
                    cheio, g0, g1, g2, est_b, d, textura, luz, usar_filtro_bilinear
                );
            }
            w0_b += g0.passo_x * passo; w1_b += g1.passo_x * passo; w2_b += g2.passo_x * passo;
            avançar_atributos_x(&est_b, d, passo);
        }
        w0_l += g0.passo_y * passo; w1_l += g1.passo_y * passo; w2_l += g2.passo_y * passo;
        avançar_atributos_y(&est_linha, d, passo);
    }
}

/* =========================================================================
 * CARREGAMENTO DE TEXTURAS (.TGA)
 * ========================================================================= */

Textura carregar_textura_tga(const char *caminho_ficheiro) {
    Textura textura = { .píxeis = nullptr, .largura = 0, .altura = 0 };
    if (!caminho_ficheiro) return textura;

    FILE *ficheiro = fopen(caminho_ficheiro, "rb");
    if (!ficheiro) return textura;

    uint8_t cabeçalho[18];
    if (fread(cabeçalho, 1, 18, ficheiro) != 18) {
        fclose(ficheiro);
        return textura;
    }

    const uint8_t tamanho_id = cabeçalho[0];
    const uint8_t tipo_imagem = cabeçalho[2];
    const int largura = (int)cabeçalho[12] | ((int)cabeçalho[13] << 8);
    const int altura  = (int)cabeçalho[14] | ((int)cabeçalho[15] << 8);
    const uint8_t bits_por_píxel = cabeçalho[16];
    const uint8_t descritor = cabeçalho[17];

    /* Suporta apenas tipo 2 (True-Color não comprimido) em 24 ou 32 bits */
    if (tipo_imagem != 2 || largura <= 0 || altura <= 0 ||
        (bits_por_píxel != 24 && bits_por_píxel != 32)) {
        fclose(ficheiro);
        return textura;
    }

    /* Salta o campo de identificação se existir */
    if (tamanho_id > 0 && fseek(ficheiro, tamanho_id, SEEK_CUR) != 0) {
        fclose(ficheiro);
        return textura;
    }

    const size_t bytes_por_píxel = bits_por_píxel / 8;
    const size_t total_píxeis = (size_t)largura * (size_t)altura;
    const size_t total_bytes = total_píxeis * bytes_por_píxel;

    uint8_t *dados_brutos = malloc(total_bytes);
    if (!dados_brutos) {
        fclose(ficheiro);
        return textura;
    }

    if (fread(dados_brutos, 1, total_bytes, ficheiro) != total_bytes) {
        free(dados_brutos);
        fclose(ficheiro);
        return textura;
    }
    fclose(ficheiro);

    textura = criar_textura_vazia(largura, altura);
    if (!textura.píxeis) {
        free(dados_brutos);
        return textura;
    }

    /* Bit 5 do descritor indica origem no topo (1) ou na base (0) */
    const bool origem_no_topo = (descritor & 0x20u) != 0;

    for (int y = 0; y < altura; ++y) {
        const int y_destino = origem_no_topo ? y : (altura - 1 - y);
        const size_t linha_origem = (size_t)y * (size_t)largura * bytes_por_píxel;
        const size_t linha_destino = (size_t)y_destino * (size_t)largura;

        for (int x = 0; x < largura; ++x) {
            const size_t idx_origem = linha_origem + (size_t)x * bytes_por_píxel;

            /* TGA guarda os canais em ordem BGR(A) na memória */
            const uint8_t b = dados_brutos[idx_origem + 0];
            const uint8_t g = dados_brutos[idx_origem + 1];
            const uint8_t r = dados_brutos[idx_origem + 2];
            const uint8_t a = (bytes_por_píxel == 4) ? dados_brutos[idx_origem + 3] : 255u;

            textura.píxeis[linha_destino + (size_t)x] = empacotar_cor_rgba(r, g, b, a);
        }
    }

    free(dados_brutos);
    return textura;
}

/* =========================================================================
 * CARREGAMENTO DE MALHAS (.OBJ WAVEFRONT)
 * ========================================================================= */

static const char *saltar_espaços(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\r') ++p;
    return p;
}

static float ler_float_rápido(const char **cursor) {
    const char *p = saltar_espaços(*cursor);
    float sinal = 1.0f;

    if (*p == '-') {
        sinal = -1.0f;
        ++p;
    } else if (*p == '+') {
        ++p;
    }

    float valor = 0.0f;
    while (*p >= '0' && *p <= '9') {
        valor = valor * 10.0f + (float)(*p - '0');
        ++p;
    }

    if (*p == '.') {
        ++p;
        float divisor = 0.1f;
        while (*p >= '0' && *p <= '9') {
            valor += (float)(*p - '0') * divisor;
            divisor *= 0.1f;
            ++p;
        }
    }

    /* Suporte para notação científica (ex: 1.5e-4) */
    if (*p == 'e' || *p == 'E') {
        ++p;
        int sinal_exp = 1;
        if (*p == '-') { sinal_exp = -1; ++p; }
        else if (*p == '+') { ++p; }

        int exp = 0;
        while (*p >= '0' && *p <= '9') {
            exp = exp * 10 + (*p - '0');
            ++p;
        }

        float fator = 1.0f;
        while (exp-- > 0) fator *= 10.0f;
        valor = (sinal_exp > 0) ? (valor * fator) : (valor / fator);
    }

    *cursor = p;
    return sinal * valor;
}

static int ler_inteiro_rápido(const char **cursor) {
    const char *p = *cursor;
    int sinal = 1;
    if (*p == '-') { sinal = -1; ++p; }
    else if (*p == '+') { ++p; }

    int valor = 0;
    while (*p >= '0' && *p <= '9') {
        valor = valor * 10 + (*p - '0');
        ++p;
    }
    *cursor = p;
    return sinal * valor;
}

static void ler_grupo_face(const char **cursor, int *idx_v, int *idx_vt, int *idx_vn) {
    const char *p = saltar_espaços(*cursor);
    *idx_v = 0;
    *idx_vt = 0;
    *idx_vn = 0;

    if (*p == '\0' || *p == '\n') {
        *cursor = p;
        return;
    }

    *idx_v = ler_inteiro_rápido(&p);
    if (*p == '/') {
        ++p;
        if (*p != '/') {
            *idx_vt = ler_inteiro_rápido(&p);
        }
        if (*p == '/') {
            ++p;
            *idx_vn = ler_inteiro_rápido(&p);
        }
    }

    /* Avança até ao próximo espaço ou fim de linha */
    while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\n' && *p != '\r') ++p;
    *cursor = p;
}

void destruir_malha(Malha *malha) {
    if (!malha) return;
    free(malha->vértices);
    free(malha->triângulos);
    malha->vértices = nullptr;
    malha->triângulos = nullptr;
    malha->contagem_vértices = 0;
    malha->contagem_triângulos = 0;
}

Malha carregar_malha_obj(const char *caminho_ficheiro) {
    Malha malha = { .vértices = nullptr, .triângulos = nullptr, .contagem_vértices = 0, .contagem_triângulos = 0 };
    if (!caminho_ficheiro) return malha;

    FILE *ficheiro = fopen(caminho_ficheiro, "rb");
    if (!ficheiro) return malha;

    size_t num_pos = 0, num_uv = 0, num_norm = 0, num_triângulos = 0;
    char linha[512];

    /* 1.ª Passagem: contar elementos para fazer apenas uma alocação exata */
    while (fgets(linha, sizeof(linha), ficheiro)) {
        const char *p = saltar_espaços(linha);
        if (p[0] == 'v' && (p[1] == ' ' || p[1] == '\t')) {
            ++num_pos;
        } else if (p[0] == 'v' && p[1] == 't' && (p[2] == ' ' || p[2] == '\t')) {
            ++num_uv;
        } else if (p[0] == 'v' && p[1] == 'n' && (p[2] == ' ' || p[2] == '\t')) {
            ++num_norm;
        } else if (p[0] == 'f' && (p[1] == ' ' || p[1] == '\t')) {
            const char *cursor = p + 1;
            int vértices_face = 0;
            while (true) {
                cursor = saltar_espaços(cursor);
                if (*cursor == '\0' || *cursor == '\n') break;
                int iv, ivt, ivn;
                ler_grupo_face(&cursor, &iv, &ivt, &ivn);
                if (iv != 0) ++vértices_face;
            }
            if (vértices_face >= 3) {
                num_triângulos += (size_t)(vértices_face - 2);
            }
        }
    }

    if (num_pos == 0 || num_triângulos == 0) {
        fclose(ficheiro);
        return malha;
    }

    Vetor3 *posições = malloc(num_pos * sizeof(Vetor3));
    Vetor2 *uvs      = malloc((num_uv > 0 ? num_uv : 1) * sizeof(Vetor2));
    Vetor3 *normais  = malloc((num_norm > 0 ? num_norm : 1) * sizeof(Vetor3));

    malha.vértices   = malloc(num_triângulos * 3 * sizeof(VérticeEntrada));
    malha.triângulos = malloc(num_triângulos * sizeof(TriânguloÍndice));

    if (!posições || !uvs || !normais || !malha.vértices || !malha.triângulos) {
        free(posições);
        free(uvs);
        free(normais);
        destruir_malha(&malha);
        fclose(ficheiro);
        return malha;
    }

    /* 2.ª Passagem: preencher dados e expandir vértices por triângulo */
    rewind(ficheiro);
    size_t idx_pos = 0, idx_uv = 0, idx_norm = 0, idx_tri = 0;

    while (fgets(linha, sizeof(linha), ficheiro)) {
        const char *p = saltar_espaços(linha);
        if (p[0] == 'v' && (p[1] == ' ' || p[1] == '\t')) {
            const char *cursor = p + 1;
            const float x = ler_float_rápido(&cursor);
            const float y = ler_float_rápido(&cursor);
            const float z = ler_float_rápido(&cursor);
            posições[idx_pos++] = (Vetor3){ x, y, z };
        } else if (p[0] == 'v' && p[1] == 't' && (p[2] == ' ' || p[2] == '\t')) {
            const char *cursor = p + 2;
            const float u = ler_float_rápido(&cursor);
            /* Inverte V porque OBJ assume origem em baixo e TGA/ecrã assume em cima */
            const float v = 1.0f - ler_float_rápido(&cursor);
            uvs[idx_uv++] = (Vetor2){ u, v };
        } else if (p[0] == 'v' && p[1] == 'n' && (p[2] == ' ' || p[2] == '\t')) {
            const char *cursor = p + 2;
            const float nx = ler_float_rápido(&cursor);
            const float ny = ler_float_rápido(&cursor);
            const float nz = ler_float_rápido(&cursor);
            normais[idx_norm++] = normalizar_vetor3((Vetor3){ nx, ny, nz });
        } else if (p[0] == 'f' && (p[1] == ' ' || p[1] == '\t')) {
            const char *cursor = p + 1;
            VérticeEntrada face[16];
            int contagem_face = 0;

            while (contagem_face < 16) {
                cursor = saltar_espaços(cursor);
                if (*cursor == '\0' || *cursor == '\n') break;

                int iv, ivt, ivn;
                ler_grupo_face(&cursor, &iv, &ivt, &ivn);
                if (iv == 0) break;

                /* Suporta índices negativos relativos do formato OBJ */
                const size_t p_i = (iv > 0) ? (size_t)(iv - 1) : (idx_pos + (size_t)iv);
                const size_t t_i = (ivt > 0) ? (size_t)(ivt - 1) : (idx_uv + (size_t)ivt);
                const size_t n_i = (ivn > 0) ? (size_t)(ivn - 1) : (idx_norm + (size_t)ivn);

                face[contagem_face++] = (VérticeEntrada){
                    .posição = (p_i < idx_pos) ? posições[p_i] : (Vetor3){ 0.0f, 0.0f, 0.0f },
                    .uv      = (ivt != 0 && t_i < idx_uv) ? uvs[t_i] : (Vetor2){ 0.0f, 0.0f },
                    .normal  = (ivn != 0 && n_i < idx_norm) ? normais[n_i] : (Vetor3){ 0.0f, 1.0f, 0.0f },
                    .cor     = COR_BRANCA
                };
            }

            /* Triangularização em leque (Triangle Fan) para polígonos convexos (triângulos, quads) */
            for (int i = 1; i + 1 < contagem_face; ++i) {
                const uint32_t base = (uint32_t)(idx_tri * 3);
                malha.vértices[base + 0] = face[0];
                malha.vértices[base + 1] = face[i];
                malha.vértices[base + 2] = face[i + 1];

                malha.triângulos[idx_tri] = (TriânguloÍndice){ base, base + 1, base + 2 };
                ++idx_tri;
            }
        }
    }

    malha.contagem_vértices = idx_tri * 3;
    malha.contagem_triângulos = idx_tri;

    free(posições);
    free(uvs);
    free(normais);
    fclose(ficheiro);
    return malha;
}

/* =========================================================================
 * GERADORES PROCEDURAIS (Fallback caso não sejam passados ficheiros)
 * ========================================================================= */

static Textura criar_textura_xadrez_procedural(int tamanho) {
    Textura tex = criar_textura_vazia(tamanho, tamanho);
    if (!tex.píxeis) return tex;

    for (int y = 0; y < tamanho; ++y) {
        for (int x = 0; x < tamanho; ++x) {
            const bool casa_clara = (((x / 16) + (y / 16)) % 2) == 0;
            tex.píxeis[(size_t)y * (size_t)tamanho + (size_t)x] =
                casa_clara ? empacotar_cor_rgba(230, 230, 240, 255)
                           : empacotar_cor_rgba(45, 95, 165, 255);
        }
    }
    return tex;
}

static Malha criar_cubo_procedural(void) {
    Malha malha = {
        .vértices = malloc(36 * sizeof(VérticeEntrada)),
        .triângulos = malloc(12 * sizeof(TriânguloÍndice)),
        .contagem_vértices = 36,
        .contagem_triângulos = 12
    };

    if (!malha.vértices || !malha.triângulos) {
        destruir_malha(&malha);
        return malha;
    }

    static const Vetor3 posições[8] = {
        { -0.5f, -0.5f,  0.5f }, {  0.5f, -0.5f,  0.5f },
        {  0.5f,  0.5f,  0.5f }, { -0.5f,  0.5f,  0.5f },
        { -0.5f, -0.5f, -0.5f }, {  0.5f, -0.5f, -0.5f },
        {  0.5f,  0.5f, -0.5f }, { -0.5f,  0.5f, -0.5f }
    };

    static const Vetor3 normais[6] = {
        {  0.0f,  0.0f,  1.0f }, /* Frente (+Z) */
        {  0.0f,  0.0f, -1.0f }, /* Trás (-Z) */
        { -1.0f,  0.0f,  0.0f }, /* Esquerda (-X) */
        {  1.0f,  0.0f,  0.0f }, /* Direita (+X) */
        {  0.0f,  1.0f,  0.0f }, /* Topo (+Y) */
        {  0.0f, -1.0f,  0.0f }  /* Base (-Y) */
    };

    static const int faces[6][4] = {
        { 0, 1, 2, 3 }, /* Frente */
        { 5, 4, 7, 6 }, /* Trás */
        { 4, 0, 3, 7 }, /* Esquerda */
        { 1, 5, 6, 2 }, /* Direita */
        { 3, 2, 6, 7 }, /* Topo */
        { 4, 5, 1, 0 }  /* Base */
    };

    static const Vetor2 uvs[4] = {
        { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f }
    };

    for (int f = 0; f < 6; ++f) {
        const uint32_t base_v = (uint32_t)(f * 6);
        const int idx_quad[6] = { 0, 1, 2, 0, 2, 3 };

        for (int k = 0; k < 6; ++k) {
            const int canto = idx_quad[k];
            malha.vértices[base_v + (uint32_t)k] = (VérticeEntrada){
                .posição = posições[faces[f][canto]],
                .normal  = normais[f],
                .uv      = uvs[canto],
                .cor     = COR_BRANCA
            };
        }

        const uint32_t base_t = (uint32_t)(f * 2);
        malha.triângulos[base_t + 0] = (TriânguloÍndice){ base_v + 0, base_v + 1, base_v + 2 };
        malha.triângulos[base_t + 1] = (TriânguloÍndice){ base_v + 3, base_v + 4, base_v + 5 };
    }

    return malha;
}

/* =========================================================================
 * PIPELINE DE RENDERIZAÇÃO DA MALHA
 * ========================================================================= */

static void renderizar_malha(
    Tela *tela,
    const Malha *malha,
    const Textura *textura,
    Matriz4 matriz_modelo,
    Matriz4 matriz_mvp,
    LuzDirecional luz,
    bool modo_arame,
    bool filtro_bilinear
) {
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const TriânguloÍndice tri = malha->triângulos[i];

        /* 1. Vertex Shader */
        VérticeProjetado tri_clip[3] = {
            executar_shader_vértice(malha->vértices[tri.v0], matriz_modelo, matriz_mvp),
            executar_shader_vértice(malha->vértices[tri.v1], matriz_modelo, matriz_mvp),
            executar_shader_vértice(malha->vértices[tri.v2], matriz_modelo, matriz_mvp)
        };

        /* 2. Clipping completo nos 6 planos do frustum */
        VérticeProjetado recortados[MÁXIMO_VÉRTICES_RECORTE];
        const int num_vértices = recortar_triângulo_frustum(tri_clip, recortados);
        if (num_vértices < 3) continue;

        /* 3. Divisão perspetiva + Viewport + Backface Culling + Rasterização */
        const int num_subtriângulos = num_vértices - 2;
        for (int t = 0; t < num_subtriângulos; ++t) {
            const VérticeEcrã e0 = mapear_para_ecrã(recortados[0], tela->largura, tela->altura);
            const VérticeEcrã e1 = mapear_para_ecrã(recortados[t + 1], tela->largura, tela->altura);
            const VérticeEcrã e2 = mapear_para_ecrã(recortados[t + 2], tela->largura, tela->altura);

            if (verificar_face_traseira(e0.posição_ecrã, e1.posição_ecrã, e2.posição_ecrã)) {
                continue;
            }

            if (modo_arame) {
                desenhar_triângulo_contorno(
                    tela,
                    (int)e0.posição_ecrã.x, (int)e0.posição_ecrã.y,
                    (int)e1.posição_ecrã.x, (int)e1.posição_ecrã.y,
                    (int)e2.posição_ecrã.x, (int)e2.posição_ecrã.y,
                    COR_VERDE
                );
            } else {
                rasterizar_triângulo_texturizado(tela, e0, e1, e2, textura, luz, filtro_bilinear);
            }
        }
    }
}

/* =========================================================================
 * IMPLEMENTAÇÃO DO RECORTE DE FRUSTUM (FRUSTUM CULLING)
 * ========================================================================= */

EsferaEnvolvente calcular_esfera_envolvente_malha(const Malha *malha) {
    if (!malha || !malha->vértices || malha->contagem_vértices == 0) {
        return (EsferaEnvolvente){ .centro = { 0.0f, 0.0f, 0.0f }, .raio = 0.0f };
    }

    Vetor3 soma = { 0.0f, 0.0f, 0.0f };
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        soma = somar_vetores3(soma, malha->vértices[i].posição);
    }
    const Vetor3 centro = multiplicar_vetor3_escalar(soma, 1.0f / (float)malha->contagem_vértices);

    float raio_quadrado_máx = 0.0f;
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        const Vetor3 diff = subtrair_vetores3(malha->vértices[i].posição, centro);
        const float dist_quad = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        if (dist_quad > raio_quadrado_máx) {
            raio_quadrado_máx = dist_quad;
        }
    }

    return (EsferaEnvolvente){
        .centro = centro,
        .raio = calcular_raiz_quadrada(raio_quadrado_máx)
    };
}

EsferaEnvolvente transformar_esfera_envolvente(EsferaEnvolvente local, Matriz4 m) {
    /* Transforma o centro (w = 1.0f) pela matriz row-major */
    const Vetor3 centro_mundo = {
        .x = local.centro.x * m.m[0][0] + local.centro.y * m.m[1][0] + local.centro.z * m.m[2][0] + m.m[3][0],
        .y = local.centro.x * m.m[0][1] + local.centro.y * m.m[1][1] + local.centro.z * m.m[2][1] + m.m[3][1],
        .z = local.centro.x * m.m[0][2] + local.centro.y * m.m[1][2] + local.centro.z * m.m[2][2] + m.m[3][2]
    };

    /* Extrai o fator de escala máximo dos 3 eixos (linhas 0, 1 e 2) */
    const float esc_x2 = m.m[0][0] * m.m[0][0] + m.m[0][1] * m.m[0][1] + m.m[0][2] * m.m[0][2];
    const float esc_y2 = m.m[1][0] * m.m[1][0] + m.m[1][1] * m.m[1][1] + m.m[1][2] * m.m[1][2];
    const float esc_z2 = m.m[2][0] * m.m[2][0] + m.m[2][1] * m.m[2][1] + m.m[2][2] * m.m[2][2];

    const float esc_máx2 = obter_máximo(esc_x2, obter_máximo(esc_y2, esc_z2));

    return (EsferaEnvolvente){
        .centro = centro_mundo,
        .raio = local.raio * calcular_raiz_quadrada(esc_máx2)
    };
}

static inline PlanoFrustum normalizar_plano_frustum(float a, float b, float c, float d) {
    const float comp_quad = a * a + b * b + c * c;
    if (comp_quad < ÉPSILON) {
        return (PlanoFrustum){ .normal = { 0.0f, 0.0f, 0.0f }, .distância = 0.0f };
    }
    const float inv_comp = calcular_inverso_raiz_quadrada(comp_quad);
    return (PlanoFrustum){
        .normal = { a * inv_comp, b * inv_comp, c * inv_comp },
        .distância = d * inv_comp
    };
}

FrustumCâmara extrair_frustum_de_matriz_row_major(Matriz4 vp) {
    FrustumCâmara f;

    f.planos[0] = normalizar_plano_frustum(
        vp.m[0][3] + vp.m[0][0], vp.m[1][3] + vp.m[1][0],
        vp.m[2][3] + vp.m[2][0], vp.m[3][3] + vp.m[3][0]
    );
    f.planos[1] = normalizar_plano_frustum(
        vp.m[0][3] - vp.m[0][0], vp.m[1][3] - vp.m[1][0],
        vp.m[2][3] - vp.m[2][0], vp.m[3][3] - vp.m[3][0]
    );
    f.planos[2] = normalizar_plano_frustum(
        vp.m[0][3] + vp.m[0][1], vp.m[1][3] + vp.m[1][1],
        vp.m[2][3] + vp.m[2][1], vp.m[3][3] + vp.m[3][1]
    );
    f.planos[3] = normalizar_plano_frustum(
        vp.m[0][3] - vp.m[0][1], vp.m[1][3] - vp.m[1][1],
        vp.m[2][3] - vp.m[2][1], vp.m[3][3] - vp.m[3][1]
    );

    /* Plano Próximo para Z em [0, 1]: apenas Coluna 2 (z >= 0) */
    f.planos[4] = normalizar_plano_frustum(
        vp.m[0][2], vp.m[1][2], vp.m[2][2], vp.m[3][2]
    );

    f.planos[5] = normalizar_plano_frustum(
        vp.m[0][3] - vp.m[0][2], vp.m[1][3] - vp.m[1][2],
        vp.m[2][3] - vp.m[2][2], vp.m[3][3] - vp.m[3][2]
    );

    return f;
}

bool esfera_visível_no_frustum(const FrustumCâmara *frustum, EsferaEnvolvente esfera) {
    for (int i = 0; i < 6; ++i) {
        const PlanoFrustum p = frustum->planos[i];
        const float distância_assinada =
            p.normal.x * esfera.centro.x +
            p.normal.y * esfera.centro.y +
            p.normal.z * esfera.centro.z +
            p.distância;

        /* Se estiver completamente atrás de qualquer plano, o objeto está fora do ecrã */
        if (distância_assinada < -esfera.raio) {
            return false;
        }
    }
    return true;
}

/* =========================================================================
 * IMPLEMENTAÇÃO DO MAPEAMENTO DE SOMBRAS
 * ========================================================================= */

MapaSombras criar_mapa_sombras(int largura, int altura) {
    MapaSombras mapa = {
        .profundidade = nullptr,
        .largura = 0,
        .altura = 0,
        .vista_projeção = criar_matriz_identidade()
    };

    if (largura <= 0 || altura <= 0) {
        return mapa;
    }

    const size_t total_téxeis = (size_t)largura * (size_t)altura;
    mapa.profundidade = malloc(total_téxeis * sizeof(float));
    if (!mapa.profundidade) {
        return mapa;
    }

    mapa.largura = largura;
    mapa.altura = altura;
    limpar_mapa_sombras(&mapa);

    return mapa;
}

void destruir_mapa_sombras(MapaSombras *mapa) {
    if (!mapa) return;

    free(mapa->profundidade);
    mapa->profundidade = nullptr;
    mapa->largura = 0;
    mapa->altura = 0;
    mapa->vista_projeção = criar_matriz_identidade();
}

void limpar_mapa_sombras(MapaSombras *mapa) {
    if (!mapa || !mapa->profundidade) return;

    const size_t total_téxeis = (size_t)mapa->largura * (size_t)mapa->altura;
    float *restrict destino = mapa->profundidade;

    for (size_t i = 0; i < total_téxeis; ++i) {
        destino[i] = 1.0f;
    }
}

void configurar_projeção_luz_direcional(
    MapaSombras *mapa,
    LuzDirecional luz,
    Vetor3 centro_cena,
    float raio_cena
) {
    if (!mapa) return;

    /* Posiciona a câmara virtual da luz recuada na direção oposta aos raios */
    const Vetor3 dir_luz = normalizar_vetor3(luz.direção);
    const Vetor3 pos_luz = somar_vetores3(centro_cena, multiplicar_vetor3_escalar(dir_luz, raio_cena * 2.0f));

    /* Evita bloqueio de cardan (gimbal lock) se a luz apontar exatamente na vertical */
    const Vetor3 cima_ref = (calcular_valor_absoluto(dir_luz.y) > 0.99f)
        ? (Vetor3){ 0.0f, 0.0f, 1.0f }
        : (Vetor3){ 0.0f, 1.0f, 0.0f };

    const Matriz4 vista_luz = criar_matriz_câmara(pos_luz, centro_cena, cima_ref);
    const Matriz4 proj_luz = criar_matriz_projeção_ortográfica(
        -raio_cena, raio_cena,
        -raio_cena, raio_cena,
        0.1f, raio_cena * 4.0f
    );

    mapa->vista_projeção = multiplicar_matrizes(vista_luz, proj_luz);
}

void rasterizar_triângulo_profundidade(
    MapaSombras *mapa,
    VérticeEcrã v0,
    VérticeEcrã v1,
    VérticeEcrã v2
) {
    const Vetor3 p0 = v0.posição_ecrã;
    const Vetor3 p1 = v1.posição_ecrã;
    const Vetor3 p2 = v2.posição_ecrã;

    const float área_dupla = calcular_função_aresta(p0.x, p0.y, p1.x, p1.y, p2.x, p2.y);
    if (calcular_valor_absoluto(área_dupla) < ÉPSILON) return;

    const float inv_área = 1.0f / área_dupla;

    int mín_x = (int)obter_mínimo(p0.x, obter_mínimo(p1.x, p2.x));
    int mín_y = (int)obter_mínimo(p0.y, obter_mínimo(p1.y, p2.y));
    int máx_x = (int)obter_máximo(p0.x, obter_máximo(p1.x, p2.x)) + 1;
    int máx_y = (int)obter_máximo(p0.y, obter_máximo(p1.y, p2.y)) + 1;

    if (mín_x < 0) mín_x = 0;
    if (mín_y < 0) mín_y = 0;
    if (máx_x > mapa->largura) máx_x = mapa->largura;
    if (máx_y > mapa->altura) máx_y = mapa->altura;

    for (int y = mín_y; y < máx_y; ++y) {
        const float py = (float)y + 0.5f;
        const size_t deslocamento_linha = (size_t)y * (size_t)mapa->largura;

        for (int x = mín_x; x < máx_x; ++x) {
            const float px = (float)x + 0.5f;

            const float w0 = calcular_função_aresta(p1.x, p1.y, p2.x, p2.y, px, py);
            const float w1 = calcular_função_aresta(p2.x, p2.y, p0.x, p0.y, px, py);
            const float w2 = calcular_função_aresta(p0.x, p0.y, p1.x, p1.y, px, py);

            if ((w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f && área_dupla > 0.0f) ||
                (w0 <= 0.0f && w1 <= 0.0f && w2 <= 0.0f && área_dupla < 0.0f)) {

                const float b0 = w0 * inv_área;
                const float b1 = w1 * inv_área;
                const float b2 = w2 * inv_área;

                /* Na projeção ortográfica da luz, Z é linear no espaço do ecrã */
                const float z = b0 * p0.z + b1 * p1.z + b2 * p2.z;
                const size_t índice = deslocamento_linha + (size_t)x;

                if (z < mapa->profundidade[índice]) {
                    mapa->profundidade[índice] = z;
                }
            }
        }
    }
}

void renderizar_malha_mapa_sombras(
    MapaSombras *mapa,
    const Malha *malha,
    Matriz4 matriz_modelo
) {
    if (!mapa || !mapa->profundidade || !malha) return;

    const Matriz4 mvp_luz = multiplicar_matrizes(matriz_modelo, mapa->vista_projeção);

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const TriânguloÍndice tri = malha->triângulos[i];

        VérticeProjetado tri_clip[3] = {
            executar_shader_vértice(malha->vértices[tri.v0], matriz_modelo, mvp_luz),
            executar_shader_vértice(malha->vértices[tri.v1], matriz_modelo, mvp_luz),
            executar_shader_vértice(malha->vértices[tri.v2], matriz_modelo, mvp_luz)
        };

        VérticeProjetado recortados[MÁXIMO_VÉRTICES_RECORTE];
        const int num_vértices = recortar_triângulo_frustum(tri_clip, recortados);
        if (num_vértices < 3) continue;

        const int num_subtriângulos = num_vértices - 2;
        for (int t = 0; t < num_subtriângulos; ++t) {
            const VérticeEcrã e0 = mapear_para_ecrã(recortados[0], mapa->largura, mapa->altura);
            const VérticeEcrã e1 = mapear_para_ecrã(recortados[t + 1], mapa->largura, mapa->altura);
            const VérticeEcrã e2 = mapear_para_ecrã(recortados[t + 2], mapa->largura, mapa->altura);

            if (verificar_face_traseira(e0.posição_ecrã, e1.posição_ecrã, e2.posição_ecrã)) {
                continue;
            }

            rasterizar_triângulo_profundidade(mapa, e0, e1, e2);
        }
    }
}

float calcular_fator_sombra_pcf(
    const MapaSombras *mapa,
    Vetor3 posição_mundo,
    Vetor3 normal_mundo,
    LuzDirecional luz
) {
    if (!mapa || !mapa->profundidade) return 1.0f;

    /* Transforma a posição do mundo para o espaço de recorte da luz */
    const Vetor4 pos_clip = multiplicar_vetor_por_matriz(
        converter_vetor3_para_vetor4(posição_mundo, 1.0f),
        mapa->vista_projeção
    );

    if (calcular_valor_absoluto(pos_clip.w) < ÉPSILON) return 1.0f;

    const float inv_w = 1.0f / pos_clip.w;
    const float ndc_x = pos_clip.x * inv_w;
    const float ndc_y = pos_clip.y * inv_w;
    const float prof_atual = pos_clip.z * inv_w;

    /* Fora do volume ortográfico da luz não projeta sombra */
    if (ndc_x < -1.0f || ndc_x > 1.0f ||
        ndc_y < -1.0f || ndc_y > 1.0f ||
        prof_atual < 0.0f || prof_atual > 1.0f) {
        return 1.0f;
    }

    /* Converte NDC [-1, 1] para coordenadas de téxel do mapa de sombras */
    const float u = (ndc_x + 1.0f) * 0.5f;
    const float v = (1.0f - ndc_y) * 0.5f;
    const int centro_x = (int)(u * (float)mapa->largura);
    const int centro_y = (int)(v * (float)mapa->altura);

    /* Viés dinâmico baseado no ângulo entre a normal e a luz para evitar shadow acne */
    const float cos_ângulo = obter_máximo(calcular_produto_escalar3(normal_mundo, luz.direção), 0.0f);
    const float viés = obter_máximo(0.005f * (1.0f - cos_ângulo), 0.0005f);

    /* Filtro PCF 3x3 (9 amostras vizinhas para suavizar os contornos) */
    float iluminação_acumulada = 0.0f;
    for (int dy = -1; dy <= 1; ++dy) {
        const int py = limitar_inteiro(centro_y + dy, 0, mapa->altura - 1);
        const size_t linha = (size_t)py * (size_t)mapa->largura;

        for (int dx = -1; dx <= 1; ++dx) {
            const int px = limitar_inteiro(centro_x + dx, 0, mapa->largura - 1);
            const float prof_mapa = mapa->profundidade[linha + (size_t)px];

            iluminação_acumulada += ((prof_atual - viés) <= prof_mapa) ? 1.0f : 0.0f;
        }
    }

    return iluminação_acumulada / 9.0f;
}

/* =========================================================================
 * ESPAÇO TANGENTE E MAPEAMENTO DE NORMAIS (NORMAL MAPPING)
 * ========================================================================= */

void calcular_tangentes_malha(Malha *malha) {
    if (!malha || !malha->vértices || !malha->triângulos ||
        malha->contagem_vértices == 0 || malha->contagem_triângulos == 0) {
        return;
    }

    /* 1. Zera os acumuladores de tangentes em todos os vértices */
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        malha->vértices[i].tangente = (Vetor3){ 0.0f, 0.0f, 0.0f };
    }

    /* 2. Calcula a tangente de cada triângulo e acumula nos seus 3 vértices */
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const TriânguloÍndice tri = malha->triângulos[i];

        VérticeEntrada *v0 = &malha->vértices[tri.v0];
        VérticeEntrada *v1 = &malha->vértices[tri.v1];
        VérticeEntrada *v2 = &malha->vértices[tri.v2];

        /* Arestas no espaço do objeto */
        const Vetor3 aresta1 = subtrair_vetores3(v1->posição, v0->posição);
        const Vetor3 aresta2 = subtrair_vetores3(v2->posição, v0->posição);

        /* Diferenças nas coordenadas de textura (UV) */
        const Vetor2 delta_uv1 = subtrair_vetores2(v1->uv, v0->uv);
        const Vetor2 delta_uv2 = subtrair_vetores2(v2->uv, v0->uv);

        /* Determinante do sistema 2x2 de coordenadas UV */
        const float determinante = delta_uv1.x * delta_uv2.y - delta_uv2.x * delta_uv1.y;

        Vetor3 tangente_triângulo;
        if (calcular_valor_absoluto(determinante) > ÉPSILON) {
            const float inv_det = 1.0f / determinante;
            tangente_triângulo = (Vetor3){
                .x = inv_det * (delta_uv2.y * aresta1.x - delta_uv1.y * aresta2.x),
                .y = inv_det * (delta_uv2.y * aresta1.y - delta_uv1.y * aresta2.y),
                .z = inv_det * (delta_uv2.y * aresta1.z - delta_uv1.y * aresta2.z)
            };
        } else {
            /* Fallback caso o triângulo tenha UVs degeneradas ou colineares */
            tangente_triângulo = (Vetor3){ 1.0f, 0.0f, 0.0f };
        }

        v0->tangente = somar_vetores3(v0->tangente, tangente_triângulo);
        v1->tangente = somar_vetores3(v1->tangente, tangente_triângulo);
        v2->tangente = somar_vetores3(v2->tangente, tangente_triângulo);
    }

    /* 3. Ortogonalização de Gram-Schmidt e normalização por vértice */
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        const Vetor3 n = normalizar_vetor3(malha->vértices[i].normal);
        const Vetor3 t = malha->vértices[i].tangente;

        /* T' = normalize(T - N * dot(N, T)) */
        const float projeção = calcular_produto_escalar3(n, t);
        const Vetor3 t_ortogonal = subtrair_vetores3(t, multiplicar_vetor3_escalar(n, projeção));

        if (calcular_comprimento_quadrado3(t_ortogonal) > ÉPSILON) {
            malha->vértices[i].tangente = normalizar_vetor3(t_ortogonal);
        } else {
            /* Gera um eixo perpendicular arbitrário se a tangente coincidir com a normal */
            const Vetor3 eixo_ref = (calcular_valor_absoluto(n.x) < 0.9f)
                ? (Vetor3){ 1.0f, 0.0f, 0.0f }
                : (Vetor3){ 0.0f, 1.0f, 0.0f };
            malha->vértices[i].tangente = normalizar_vetor3(calcular_produto_vetorial3(n, eixo_ref));
        }
    }
}

Matriz3 construir_matriz_tbn(Vetor3 tangente, Vetor3 normal) {
    /* Garante ortogonalidade após interpolação baricêntrica */
    const Vetor3 n = normalizar_vetor3(normal);
    const float proj = calcular_produto_escalar3(n, tangente);
    const Vetor3 t = normalizar_vetor3(subtrair_vetores3(tangente, multiplicar_vetor3_escalar(n, proj)));
    const Vetor3 b = calcular_produto_vetorial3(n, t);

    /* Matriz row-major: cada linha é um eixo da base TBN no espaço do mundo */
    return (Matriz3){
        .m = {
            { t.x, t.y, t.z },
            { b.x, b.y, b.z },
            { n.x, n.y, n.z }
        }
    };
}

Vetor3 multiplicar_vetor3_por_matriz3(Vetor3 v, Matriz3 m) {
    /* Multiplicação vetor-linha à esquerda (row-major): v * TBN */
    return (Vetor3){
        .x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
        .y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
        .z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]
    };
}

Vetor3 amostrar_mapa_normais(const Textura *mapa_normais, float u, float v, bool usar_bilinear) {
    const uint32_t cor = usar_bilinear
        ? amostrar_textura_bilinear(mapa_normais, u, v)
        : amostrar_textura_vizinho_próximo(mapa_normais, u, v);

    /* Desempacota RGB [0..255] e remapeia para [-1.0, 1.0] */
    const float inv_127_5 = 2.0f / 255.0f;
    const Vetor3 normal_tangente = {
        .x = (float)((cor >> 24) & 0xFFu) * inv_127_5 - 1.0f,
        .y = (float)((cor >> 16) & 0xFFu) * inv_127_5 - 1.0f,
        .z = (float)((cor >> 8)  & 0xFFu) * inv_127_5 - 1.0f
    };

    return normalizar_vetor3(normal_tangente);
}

/* =========================================================================
 * PONTO DE ENTRADA E CICLO PRINCIPAL (SDL3)
 * ========================================================================= */

int main(int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "Erro ao inicializar SDL3: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    int largura = 960;
    int altura = 540;

    SDL_Window *janela = SDL_CreateWindow(
        "Motor 3D por Software (C23)",
        largura,
        altura,
        SDL_WINDOW_RESIZABLE
    );
    if (!janela) {
        fprintf(stderr, "Erro ao criar janela: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Renderer *renderizador = SDL_CreateRenderer(janela, nullptr);
    if (!renderizador) {
        fprintf(stderr, "Erro ao criar renderizador SDL: %s\n", SDL_GetError());
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Texture *textura_ecrã = SDL_CreateTexture(
        renderizador,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        largura,
        altura
    );
    if (!textura_ecrã) {
        fprintf(stderr, "Erro ao criar textura streaming: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderizador);
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    Tela tela = criar_tela(largura, altura);

    /* Carrega malha e textura dos argumentos ou gera recursos procedurais */
    Malha malha = (argc >= 2) ? carregar_malha_obj(argv[1]) : criar_cubo_procedural();
    if (!malha.vértices) {
        fprintf(stderr, "Aviso: falha ao carregar '%s', a usar cubo procedural.\n", argv[1]);
        malha = criar_cubo_procedural();
    }

    Textura textura = (argc >= 3) ? carregar_textura_tga(argv[2]) : criar_textura_xadrez_procedural(128);
    if (!textura.píxeis) {
        fprintf(stderr, "Aviso: falha ao carregar '%s', a usar textura procedural.\n", argv[2]);
        textura = criar_textura_xadrez_procedural(128);
    }

    /* Configuração da iluminação e estado da cena */
    LuzDirecional luz = {
        .direção              = normalizar_vetor3((Vetor3){ 0.6f, 0.8f, 0.7f }),
        .cor_luz              = COR_BRANCA,
        .intensidade_ambiente = 0.22f,
        .força_especular      = 0.55f,
        .brilho_especular     = 32.0f
    };

    Câmara câmara = criar_câmara_orbital(
        (Vetor3){ 0.0f, 0.0f, 0.0f }, /* Alvo na origem */
        2.8f,                         /* Distância inicial */
        0.0f,                         /* Guinada (Yaw) */
        -0.35f                        /* Arfagem (Pitch) ligeiramente de cima */
    );

    bool a_arrastar_rato = false;
    bool rotação_automática = true;
    bool modo_arame = false;
    bool filtro_bilinear = true;

    uint64_t tempo_anterior = SDL_GetPerformanceCounter();
    const double freq_contador = (double)SDL_GetPerformanceFrequency();
    double acumulador_fps = 0.0;
    int fotogramas = 0;

    bool em_execução = true;
    while (em_execução) {
        const uint64_t tempo_atual = SDL_GetPerformanceCounter();
        const float delta_tempo = (float)((double)(tempo_atual - tempo_anterior) / freq_contador);
        tempo_anterior = tempo_atual;

        SDL_Event evento;
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT) {
                em_execução = false;
            } else if (evento.type == SDL_EVENT_KEY_DOWN) {
                switch (evento.key.key) {
                    case SDLK_ESCAPE: em_execução = false; break;
                    case SDLK_SPACE:  rotação_automática = !rotação_automática; break;
                    case SDLK_W:      modo_arame = !modo_arame; break;
                    case SDLK_B:      filtro_bilinear = !filtro_bilinear; break;
                    case SDLK_R:      /* Repõe a vista orbital inicial */
                        câmara = criar_câmara_orbital((Vetor3){ 0.0f, 0.0f, 0.0f }, 2.8f, 0.0f, -0.35f);
                        break;
                    default: break;
                }
            } else if (evento.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (evento.button.button == SDL_BUTTON_LEFT) {
                    a_arrastar_rato = true;
                    rotação_automática = false; /* Pausa a órbita automática ao agarrar com o rato */
                }
            } else if (evento.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                if (evento.button.button == SDL_BUTTON_LEFT) {
                    a_arrastar_rato = false;
                }
            } else if (evento.type == SDL_EVENT_MOUSE_MOTION) {
                if (a_arrastar_rato || (evento.motion.state & SDL_BUTTON_LMASK)) {
                    const float delta_guinada = -evento.motion.xrel * câmara.sensibilidade_rotação;
                    const float delta_arfagem = -evento.motion.yrel * câmara.sensibilidade_rotação;
                    rodar_câmara(&câmara, delta_guinada, delta_arfagem);
                }
            } else if (evento.type == SDL_EVENT_MOUSE_WHEEL) {
                aproximar_câmara_orbital(&câmara, -evento.wheel.y * 0.35f);
            } else if (evento.type == SDL_EVENT_WINDOW_RESIZED) {
                largura = evento.window.data1;
                altura = evento.window.data2;
                if (largura > 0 && altura > 0 && redimensionar_tela(&tela, largura, altura)) {
                    SDL_DestroyTexture(textura_ecrã);
                    textura_ecrã = SDL_CreateTexture(
                        renderizador,
                        SDL_PIXELFORMAT_RGBA8888,
                        SDL_TEXTUREACCESS_STREAMING,
                        largura,
                        altura
                    );
                }
            }
        }

        /* Controlo orbital contínuo por teclado */
        const bool *teclas = SDL_GetKeyboardState(nullptr);
        const float vel_rotação = 1.8f * delta_tempo;
        if (teclas[SDL_SCANCODE_LEFT])  rodar_câmara(&câmara,  vel_rotação, 0.0f);
        if (teclas[SDL_SCANCODE_RIGHT]) rodar_câmara(&câmara, -vel_rotação, 0.0f);
        if (teclas[SDL_SCANCODE_UP])    rodar_câmara(&câmara, 0.0f, -vel_rotação);
        if (teclas[SDL_SCANCODE_DOWN])  rodar_câmara(&câmara, 0.0f,  vel_rotação);

        if (rotação_automática && !a_arrastar_rato) {
            rodar_câmara(&câmara, 0.85f * delta_tempo, 0.0f);
        }

        /* 1. Limpar Framebuffer e Z-Buffer */
        limpar_tela_e_profundidade(&tela, empacotar_cor_rgba(24, 28, 36, 255));

        /* 2. Construir Matrizes Row-Major (Modelo -> Câmara Orbital -> Projeção) */
        const Matriz4 matriz_modelo = criar_matriz_identidade();
        const Matriz4 matriz_vista  = obter_matriz_vista_câmara(&câmara);

        const float aspeto = (float)tela.largura / (float)tela.altura;
        const Matriz4 matriz_projeção = criar_matriz_projeção_perspetiva(
            PI / 3.0f, /* 60 graus em radianos */
            aspeto,
            0.1f,
            100.0f
        );

        const Matriz4 matriz_mv  = multiplicar_matrizes(matriz_modelo, matriz_vista);
        const Matriz4 matriz_mvp = multiplicar_matrizes(matriz_mv, matriz_projeção);

        /* 3. Renderizar Cena */
        renderizar_malha(
            &tela,
            &malha,
            &textura,
            matriz_modelo,
            matriz_mvp,
            luz,
            modo_arame,
            filtro_bilinear
        );

        /* 4. Transferir Framebuffer para a GPU via SDL3 */
        SDL_UpdateTexture(textura_ecrã, nullptr, tela.píxeis, tela.largura * (int)sizeof(uint32_t));
        SDL_RenderTexture(renderizador, textura_ecrã, nullptr, nullptr);
        SDL_RenderPresent(renderizador);

        /* 5. Atualizar FPS no título da janela */
        acumulador_fps += (double)delta_tempo;
        ++fotogramas;
        if (acumulador_fps >= 0.5) {
            char título[128];
            snprintf(
                título,
                sizeof(título),
                "Motor 3D Software (C23) | %dx%d | %.1f FPS | Filtro: %s | [W] Arame [R] Repor Câmara [B] Bilinear [Espaço] Pausa",
                tela.largura,
                tela.altura,
                (double)fotogramas / acumulador_fps,
                filtro_bilinear ? "Bilinear" : "Vizinho"
            );
            SDL_SetWindowTitle(janela, título);
            acumulador_fps = 0.0;
            fotogramas = 0;
        }
    }

    /* Libertação limpa de todos os recursos (zero fugas no LeakSanitizer) */
    destruir_malha(&malha);
    destruir_textura(&textura);
    destruir_tela(&tela);

    SDL_DestroyTexture(textura_ecrã);
    SDL_DestroyRenderer(renderizador);
    SDL_DestroyWindow(janela);
    SDL_Quit();

    return EXIT_SUCCESS;
}
