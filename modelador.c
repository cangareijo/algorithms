#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdckdint.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef union Cor_RGBA {
    uint32_t valor;
    struct {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a;
    };
} Cor_RGBA;

typedef struct Vetor2 { float x, y; } Vetor2;
typedef struct Vetor3 { float x, y, z; } Vetor3;
typedef struct Vetor4 { float x, y, z, w; } Vetor4;
typedef struct Matriz4 { float m[4][4]; } Matriz4;
typedef struct Raio { Vetor3 origem; Vetor3 direção; } Raio;

typedef struct Vértice {
    Vetor3 posição;
    Vetor3 normal;
    Vetor2 uv;
    bool selecionado;
} Vértice;

typedef struct Triângulo {
    uint32_t índices[3];
    Vetor3 normal_face;
    Cor_RGBA cor;
    bool selecionado;
} Triângulo;

typedef struct {
    Vetor4 pos;
    Vetor3 normal;
} VérticeClip;

typedef struct {
    Vetor4 ecrã;
    float inv_w;
    Vetor3 normal;
} VérticeProjetado;

typedef struct {
    float passo_x0, passo_y0;
    float passo_x1, passo_y1;
    float passo_x2, passo_y2;
    float linha_w0, linha_w1, linha_w2;

    float passo_zx, passo_zy, linha_z;
    float passo_inv_wx, passo_inv_wy, linha_inv_w;
    Vetor3 passo_nx, passo_ny, linha_n;
} Interpolador_Suave;

typedef struct Aresta {
    uint32_t v0;
    uint32_t v1;
    bool selecionada;
} Aresta;

typedef struct {
    uint32_t origem;
    uint32_t destino;
    bool usada;
} Aresta_Fronteira;

typedef struct {
    uint32_t v0;
    uint32_t v1;
    uint32_t índice_médio;
} Aresta_Dividida;

typedef struct {
    uint32_t v0;
    uint32_t v1;
    uint32_t oposto_a;
    uint32_t oposto_b;
    uint32_t índice_médio;
    uint8_t contagem_faces;
} Aresta_Suave;

typedef struct Aresta_Adjacência {
    uint32_t v_mín;
    uint32_t v_máx;
    uint32_t triângulo;
    uint8_t sentido; /* 0 se v0->v1 é v_mín->v_máx, 1 se inverso */
} Aresta_Adjacência;

typedef struct {
    Vetor3 soma_vizinhos;
    Vetor3 soma_fronteira;
    uint32_t valência;
    uint32_t valência_fronteira;
} Acumulador_Vértice_Suave;

typedef struct Caixa_AABB {
    Vetor3 mínimo;
    Vetor3 máximo;
} Caixa_AABB;

typedef struct Nó_BVH {
    Caixa_AABB caixa;
    uint32_t esquerda;
    uint32_t direita;
    uint32_t início_triângulos;
    uint32_t contagem_triângulos;
} Nó_BVH;

typedef struct Árvore_BVH {
    Nó_BVH *nós;
    size_t contagem_nós;
    size_t capacidade_nós;
    uint32_t *índices_triângulos;
    size_t capacidade_índices;
} Árvore_BVH;

typedef struct Malha {
    Vértice *vértices;
    size_t contagem_vértices;
    size_t capacidade_vértices;

    Aresta *arestas;
    size_t contagem_arestas;
    size_t capacidade_arestas;

    Triângulo *triângulos;
    size_t contagem_triângulos;
    size_t capacidade_triângulos;

    /* Topologia Persistente (Adjacência de Cantos / Half-Edge Plano) */
    uint32_t *meia_aresta_gémea;   /* 3 * contagem_triângulos: canto oposto ou UINT32_MAX */
    uint32_t *meia_aresta_aresta;  /* 3 * contagem_triângulos: índice em malha->arestas */
    uint32_t *vértice_meia_aresta; /* contagem_vértices: um canto que parte do vértice */
    size_t capacidade_cantos;
    size_t capacidade_topo_vértices;
    bool topologia_suja;

    /* Buffer reutilizável para evitar calloc/free a cada fotograma */
    bool *máscara_trabalho;
    size_t capacidade_máscara;

    Árvore_BVH bvh;
    bool bvh_suja;
} Malha;

typedef struct {
    char nome[64];
    Vértice *vértices;
    size_t contagem_vértices;
    Triângulo *triângulos;
    size_t contagem_triângulos;
    Vetor3 posição;
    Vetor3 rotação_rad;
    Vetor3 escala;
    bool selecionado;
    bool visível;
} Instantâneo_Objeto;

typedef struct {
    char nome[64];
    Malha malha;
    Vetor3 posição;
    Vetor3 rotação_rad;
    Vetor3 escala;
    bool selecionado;
    bool visível;
} Objeto_3D;

typedef struct Câmara {
    Vetor3 posição;
    Vetor3 alvo;
    Vetor3 cima;
    float fov_radianos;
    float plano_próximo;
    float plano_distante;
    float distância_órbita;
    float guinada_rad;
    float arfagem_rad;
    bool ortográfica;
} Câmara;

typedef struct Tela {
    uint32_t *píxeis;
    float *profundidade;
    uint32_t largura;
    uint32_t altura;
} Tela;

typedef enum Pincel_Escultura : uint8_t {
    PINCEL_INSUFLAR = 0,
    PINCEL_SUAVIZAR,
    PINCEL_AGARRAR,
} Pincel_Escultura;

typedef struct {
    Pincel_Escultura pincel;
    float raio;
    float força;
    bool inverter;
    bool traço_ativo;
    bool centro_válido;
    Vetor3 centro_mundo;
    Vetor3 normal_mundo;
    Vetor3 centro_local_início;
    Vetor3 plano_agarrar_ponto;
    Vetor3 plano_agarrar_normal;
    Vetor3 *posições_iniciais;
    float *pesos_agarrar;
    size_t contagem_capturada;
} Estado_Escultura;

typedef enum Modo_Edição : uint8_t {
    MODO_OBJETO,
    MODO_VÉRTICE,
    MODO_FACE,
    MODO_ARESTA,
    MODO_ESCULTURA,
} Modo_Edição;

typedef enum Ferramenta : uint8_t {
    FERRAMENTA_SELECIONAR,
    FERRAMENTA_MOVER,
    FERRAMENTA_RODAR,
    FERRAMENTA_ESCALAR,
    FERRAMENTA_EXTRUDIR,
} Ferramenta;

typedef struct Estado_Rato {
    int32_t x, y;
    int32_t delta_x, delta_y;
    float roda;
    bool botão_esquerdo;
    bool botão_direito;
    bool botão_meio;
    bool shift_pressionado; /* Novo: permite acumular seleção com Shift */
} Estado_Rato;

typedef struct Caixa_Seleção {
    bool ativa;
    int32_t início_x, início_y;
    int32_t atual_x, atual_y;
} Caixa_Seleção;

typedef enum Eixo_Gizmo : uint8_t {
    EIXO_NENHUM = 0,
    EIXO_X,
    EIXO_Y,
    EIXO_Z
} Eixo_Gizmo;

typedef enum Modo_Visualização : uint8_t {
    VISTA_SÓLIDO_ARAME = 0,
    VISTA_SÓLIDO,
    VISTA_ARAME,
    VISTA_RAIO_X,
    VISTA_NORMAIS,
    VISTA_CONTAGEM
} Modo_Visualização;

typedef struct {
    bool ativo;
    Eixo_Gizmo eixo;
    bool recorte_central;
    float tolerância_fusão;
} Configuração_Espelho;

typedef struct {
    Instantâneo_Objeto *objetos;
    size_t contagem_objetos;
    size_t índice_ativo;
    Modo_Edição modo;
    Configuração_Espelho espelho;
} Estado_Cena;

#define MÁXIMO_HISTÓRICO 32

typedef struct {
    Estado_Cena estados[MÁXIMO_HISTÓRICO];
    size_t início;
    size_t contagem;
    size_t atual;
} Histórico_Cena;

typedef enum Modo_Atração : uint8_t {
    ATRAÇÃO_GRELHA = 0,
    ATRAÇÃO_VÉRTICE,
} Modo_Atração;

typedef struct {
    bool ativo;
    Modo_Atração modo;
    float passo_grelha;
    float raio_vértice;
    bool tem_alvo_visual;
    Vetor3 alvo_mundo;
} Configuração_Atração;

typedef struct {
    bool visível;
    Vetor3 origem;
    Vetor3 origem_início_arrasto;
    float comprimento;
    Eixo_Gizmo eixo_sob_rato;
    Eixo_Gizmo eixo_ativo;
    float parâmetro_início_arrasto;
    float parâmetro_anterior;
} Estado_Gizmo;

constexpr int32_t ALTURA_BARRA_SUPERIOR = 32;
constexpr int32_t ALTURA_BARRA_ESTADO = 22;
constexpr int32_t LARGURA_PAINEL_LATERAL = 250;

typedef struct {
    Objeto_3D *objetos;
    size_t contagem_objetos;
    size_t capacidade_objetos;
    size_t índice_ativo;

    Histórico_Cena histórico;
    Câmara câmara;
    Tela tela;
    Estado_Rato rato;
    Estado_Gizmo gizmo;
    Caixa_Seleção caixa_seleção;
    Configuração_Espelho espelho;
    Configuração_Atração atração;
    Estado_Escultura escultura;
    Modo_Edição modo;
    Modo_Visualização modo_visualização;
    Ferramenta ferramenta;
    bool em_execução;
    bool sombreamento_suave;

    bool extrusão_interativa;
    Vetor3 extrusão_direção_mundo;
    Vetor3 extrusão_ponto_início;
    Vetor3 extrusão_plano_normal;
    Vetor3 extrusão_desloc_aplicado;
    Eixo_Gizmo extrusão_eixo_bloqueado;

    char mensagem_estado[96];
    uint64_t tempo_mensagem_ms;
} Modelador;

typedef struct {
    bool ativo;
    Ferramenta ferramenta;
    Eixo_Gizmo eixo;
    char texto[32];
    size_t comprimento;
} Entrada_Numérica;

typedef enum Ação_Barra : uint8_t {
    AÇÃO_NENHUMA = 0,
    AÇÃO_MODO_OBJETO,
    AÇÃO_MODO_FACE,
    AÇÃO_MODO_VÉRTICE,
    AÇÃO_MODO_ARESTA,
    AÇÃO_MODO_ESCULTURA,
    AÇÃO_FERRAMENTA_MOVER,
    AÇÃO_FERRAMENTA_RODAR,
    AÇÃO_FERRAMENTA_ESCALAR,
    AÇÃO_ALTERNAR_VISTA,
    AÇÃO_ALTERNAR_PROJEÇÃO,
    AÇÃO_ALTERNAR_ESPELHO,
    AÇÃO_ALTERNAR_ATRAÇÃO,
    AÇÃO_ADICIONAR_CUBO,
    AÇÃO_ADICIONAR_PLANO,
    AÇÃO_ADICIONAR_CILINDRO,
    AÇÃO_ADICIONAR_ESFERA,
} Ação_Barra;

typedef enum Vista_Rápida : uint8_t {
    VISTA_RÁPIDA_FRENTE = 0,
    VISTA_RÁPIDA_TRÁS,
    VISTA_RÁPIDA_DIREITA,
    VISTA_RÁPIDA_ESQUERDA,
    VISTA_RÁPIDA_TOPO,
    VISTA_RÁPIDA_BASE,
} Vista_Rápida;

typedef struct {
    int32_t x, y, largura, altura;
    const char *rótulo;
    Ação_Barra ação;
    bool ativo;
} Botão_Barra;

typedef enum Tipo_Campo_Painel : uint8_t {
    CAMPO_NENHUM = 0,
    CAMPO_POS_X, CAMPO_POS_Y, CAMPO_POS_Z,
    CAMPO_ROT_X, CAMPO_ROT_Y, CAMPO_ROT_Z,
    CAMPO_ESC_X, CAMPO_ESC_Y, CAMPO_ESC_Z,
    CAMPO_ESCULTURA_RAIO,
    CAMPO_ESCULTURA_FORÇA,
} Tipo_Campo_Painel;

typedef struct {
    Tipo_Campo_Painel campo_ativo;
    char texto[24];
    size_t comprimento;
} Edição_Painel;

typedef struct {
    SDL_Window *janela;
    SDL_Renderer *renderizador_sdl;
    SDL_Texture *textura_ecrã;
    Modelador modelador;
    Eixo_Gizmo eixo_gizmo_anterior;
    bool traço_escultura_anterior;
    Entrada_Numérica entrada_numérica;
    Edição_Painel edição_painel;
    size_t deslocamento_outliner;
    size_t índice_renomear_outliner;
    char texto_renomear[64];
    size_t comprimento_renomear;
    uint64_t último_clique_outliner_ms;
    size_t último_índice_clicado_outliner;
    char último_caminho_obj[512];
} Aplicação;

typedef struct {
    int32_t y_início;
    int32_t y_fim;
    float x_esq;
    float dx_esq;
    float x_dir;
    float dx_dir;
} Faixa_Scanline;

constexpr double PI = 3.14159265358979323846;
constexpr double DOIS_PI = 6.28318530717958647692;
constexpr double MEIO_PI = 1.57079632679489661923;
constexpr float  ÉPSILON = 1e-6f;

void memória_copiar(void *destino, const void *origem, size_t bytes);
void memória_zerar(void *destino, size_t bytes);

float matemática_absoluto(float x);
float matemática_mínimo(float a, float b);
float matemática_máximo(float a, float b);
float matemática_limitar(float valor, float mínimo, float máximo);
int32_t matemática_chão(float x);
int32_t matemática_teto(float x);
float matemática_raiz_quadrada(float x);
float matemática_inverso_raiz_quadrada(float x);
float matemática_normalizar_ângulo(float radianos);
float matemática_seno(float radianos);
float matemática_cosseno(float radianos);
float matemática_tangente(float radianos);

Vetor3 vetor3_somar(Vetor3 a, Vetor3 b);
Vetor3 vetor3_subtrair(Vetor3 a, Vetor3 b);
Vetor3 vetor3_escalar(Vetor3 v, float fator);
float  vetor3_produto_escalar(Vetor3 a, Vetor3 b);
Vetor3 vetor3_produto_vetorial(Vetor3 a, Vetor3 b);
float  vetor3_comprimento(Vetor3 v);
Vetor3 vetor3_normalizar(Vetor3 v);

Vetor4 vetor4_interpolar(Vetor4 a, Vetor4 b, float t);

Matriz4 matriz4_identidade(void);
Matriz4 matriz4_multiplicar(Matriz4 a, Matriz4 b);
Vetor4  matriz4_multiplicar_vetor4(Matriz4 m, Vetor4 v);
Matriz4 matriz4_translação(Vetor3 deslocamento);
Matriz4 matriz4_escala(Vetor3 escala);
Matriz4 matriz4_rotação_x(float ângulo_rad);
Matriz4 matriz4_rotação_y(float ângulo_rad);
Matriz4 matriz4_rotação_z(float ângulo_rad);
Matriz4 matriz4_olhar_para(Vetor3 posição, Vetor3 alvo, Vetor3 cima);
Matriz4 matriz4_perspetiva(float fov_rad, float aspeto, float próximo, float distante);
Matriz4 matriz4_ortográfica(float meia_largura, float meia_altura, float próximo, float distante);

bool raio_interseta_segmento(Raio raio, Vetor3 p0, Vetor3 p1, float raio_tolerância, float *distância_saída);
bool raio_interseta_triângulo(Raio raio, Vetor3 v0, Vetor3 v1, Vetor3 v2, float *distância_saída);
bool raio_interseta_esfera(Raio raio, Vetor3 centro, float raio_esfera, float *distância_saída);

void malha_inicializar(Malha *malha);
void malha_libertar(Malha *malha);
void malha_recalcular_normais(Malha *malha);
void malha_reconstruir_arestas(Malha *malha);
void malha_mover_seleção(Malha *malha, Vetor3 deslocamento, Configuração_Espelho espelho);
void malha_rodar_seleção(Malha *malha, Vetor3 pivô, Eixo_Gizmo eixo, float ângulo_rad);
void malha_extrudir_faces_selecionadas(Malha *malha, float distância);
bool malha_subdividir(Malha *malha, bool apenas_selecionados);
bool malha_subdividir_suave(Malha *malha);
void malha_escalar_seleção(Malha *malha, Vetor3 pivô, Eixo_Gizmo eixo, float fator, Configuração_Espelho espelho);
bool malha_apagar_seleção(Malha *malha, Modo_Edição modo);
void malha_limpar_seleção(Malha *malha);
size_t malha_fundir_vértices_próximos(Malha *malha, float distância_máxima, bool apenas_selecionados);
bool malha_inserir_faces_selecionadas(Malha *malha, float fator_inserção);
void malha_criar_plano(Malha *malha, float tamanho);
void malha_criar_cubo(Malha *malha, float tamanho);
void malha_criar_cilindro(Malha *malha, float raio, float altura, uint32_t segmentos);
void malha_criar_esfera_uv(Malha *malha, float raio, uint32_t fatias, uint32_t anéis);
bool malha_importar_obj(Malha *malha, const char *caminho);
bool malha_exportar_obj(const Malha *malha, const char *caminho_ficheiro);
bool malha_aplicar_espelho(Malha *malha, Configuração_Espelho espelho);
bool malha_preencher_buracos(Malha *malha, bool apenas_selecionados);
bool malha_duplicar_seleção(Malha *malha, Modo_Edição modo, Vetor3 deslocamento);
bool malha_colapsar_arestas_selecionadas(Malha *malha);
bool malha_dissolver_seleção(Malha *malha, Modo_Edição modo);

void histórico_registar(Modelador *modelador);
bool histórico_desfazer(Modelador *modelador);
bool histórico_refazer(Modelador *modelador);
void histórico_libertar(Histórico_Cena *histórico);

bool tela_inicializar(Tela *tela, uint32_t largura, uint32_t altura);
void tela_libertar(Tela *tela);
void tela_limpar(Tela *tela, Cor_RGBA cor_fundo);
void tela_desenhar_píxel(Tela *tela, int32_t x, int32_t y, float z, Cor_RGBA cor);
void tela_desenhar_linha(Tela *tela, int32_t x0, int32_t y0, int32_t x1, int32_t y1, Cor_RGBA cor);
void tela_desenhar_linha_z(Tela *tela, int32_t x0, int32_t y0, float z0, int32_t x1, int32_t y1, float z1, Cor_RGBA cor);
void tela_desenhar_triângulo(Tela *tela, Vetor4 v0, Vetor4 v1, Vetor4 v2, Cor_RGBA cor_base, float intensidade_luz);
void tela_desenhar_triângulo_suave(Tela *tela, VérticeProjetado v0, VérticeProjetado v1, VérticeProjetado v2, Cor_RGBA cor_base, Vetor3 dir_luz);
void tela_desenhar_retângulo_tracejado(Tela *tela, int32_t x0, int32_t y0, int32_t x1, int32_t y1, Cor_RGBA cor);
void tela_desenhar_segmento_3d(Tela *tela, Matriz4 vp, float plano_próximo, Vetor3 p0, Vetor3 p1, Cor_RGBA cor);
bool tela_redimensionar(Tela *tela, uint32_t nova_largura, uint32_t nova_altura);
void tela_desenhar_triângulo_transparente(Tela *tela, Vetor4 v0, Vetor4 v1, Vetor4 v2, Cor_RGBA cor_base, float intensidade_luz, uint8_t opacidade);

void câmara_atualizar_órbita(Câmara *câmara, Estado_Rato rato);
void câmara_inicializar(Câmara *câmara, Vetor3 alvo, float distância_órbita);
Raio câmara_gerar_raio(const Câmara *câmara, float rato_x, float rato_y, uint32_t largura, uint32_t altura);
Matriz4 câmara_matriz_projeção(const Câmara *câmara, float aspeto);
void câmara_definir_vista_rápida(Câmara *câmara, Vista_Rápida vista);

void modelador_renderizar_cena(Modelador *modelador);
void modelador_aplicar_seleção_caixa(Modelador *modelador);
void modelador_processar_interação(Modelador *modelador);



void memória_copiar(void *destino, const void *origem, size_t bytes) {
    uint8_t *d = (uint8_t *)destino;
    const uint8_t *o = (const uint8_t *)origem;
    for (size_t i = 0; i < bytes; ++i) {
        d[i] = o[i];
    }
}

void memória_zerar(void *destino, size_t bytes) {
    uint8_t *d = (uint8_t *)destino;
    for (size_t i = 0; i < bytes; ++i) {
        d[i] = 0;
    }
}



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

/* ============================================================================
 * SECÇÃO 2: ÁLGEBRA LINEAR (ROW-MAJOR, RADIANOS)
 * ============================================================================ */

/* --- Operações com Vetor3 --- */

Vetor3 vetor3_somar(Vetor3 a, Vetor3 b) {
    return (Vetor3){ a.x + b.x, a.y + b.y, a.z + b.z };
}

Vetor3 vetor3_subtrair(Vetor3 a, Vetor3 b) {
    return (Vetor3){ a.x - b.x, a.y - b.y, a.z - b.z };
}

Vetor3 vetor3_escalar(Vetor3 v, float fator) {
    return (Vetor3){ v.x * fator, v.y * fator, v.z * fator };
}

float vetor3_produto_escalar(Vetor3 a, Vetor3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vetor3 vetor3_produto_vetorial(Vetor3 a, Vetor3 b) {
    return (Vetor3){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float vetor3_comprimento(Vetor3 v) {
    return matemática_raiz_quadrada(vetor3_produto_escalar(v, v));
}

Vetor3 vetor3_normalizar(Vetor3 v) {
    float comp_sq = vetor3_produto_escalar(v, v);
    if (comp_sq < ÉPSILON * ÉPSILON) {
        return (Vetor3){ 0.0f, 0.0f, 0.0f };
    }
    float inv_comp = matemática_inverso_raiz_quadrada(comp_sq);
    return vetor3_escalar(v, inv_comp);
}

static Vetor3 vetor3_espelhar(Vetor3 v, Eixo_Gizmo eixo) {
    if (eixo == EIXO_X) v.x = -v.x;
    else if (eixo == EIXO_Y) v.y = -v.y;
    else if (eixo == EIXO_Z) v.z = -v.z;
    return v;
}

static float vetor3_obter_eixo(Vetor3 v, Eixo_Gizmo eixo) {
    if (eixo == EIXO_X) return v.x;
    if (eixo == EIXO_Y) return v.y;
    return v.z;
}

static Vetor3 vetor3_definir_eixo(Vetor3 v, Eixo_Gizmo eixo, float valor) {
    if (eixo == EIXO_X) v.x = valor;
    else if (eixo == EIXO_Y) v.y = valor;
    else v.z = valor;
    return v;
}

static Vetor3 aplicar_recorte_espelho(Vetor3 pos_anterior, Vetor3 pos_nova, Configuração_Espelho espelho) {
    if (!espelho.ativo || !espelho.recorte_central) {
        return pos_nova;
    }
    float c_ant = vetor3_obter_eixo(pos_anterior, espelho.eixo);
    float c_nov = vetor3_obter_eixo(pos_nova, espelho.eixo);

    if (matemática_absoluto(c_ant) <= espelho.tolerância_fusão || (c_ant * c_nov) < 0.0f) {
        return vetor3_definir_eixo(pos_nova, espelho.eixo, 0.0f);
    }
    return pos_nova;
}

/* --- Operações com Vetor4 --- */

Vetor4 vetor4_interpolar(Vetor4 a, Vetor4 b, float t) {
    return (Vetor4){
        .x = a.x + t * (b.x - a.x),
        .y = a.y + t * (b.y - a.y),
        .z = a.z + t * (b.z - a.z),
        .w = a.w + t * (b.w - a.w)
    };
}

/* --- Operações com Matriz4 (Row-Major) --- */

Matriz4 matriz4_identidade(void) {
    return (Matriz4){ .m = {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_multiplicar(Matriz4 a, Matriz4 b) {
    Matriz4 resultado = { 0 };
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            resultado.m[i][j] =
                a.m[i][0] * b.m[0][j] +
                a.m[i][1] * b.m[1][j] +
                a.m[i][2] * b.m[2][j] +
                a.m[i][3] * b.m[3][j];
        }
    }
    return resultado;
}

/* Multiplicação de vetor linha por matriz: v' = v * M */
Vetor4 matriz4_multiplicar_vetor4(Matriz4 m, Vetor4 v) {
    return (Vetor4){
        v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + v.w * m.m[3][0],
        v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + v.w * m.m[3][1],
        v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + v.w * m.m[3][2],
        v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + v.w * m.m[3][3]
    };
}

Matriz4 matriz4_translação(Vetor3 d) {
    Matriz4 m = matriz4_identidade();
    m.m[3][0] = d.x;
    m.m[3][1] = d.y;
    m.m[3][2] = d.z;
    return m;
}

Matriz4 matriz4_escala(Vetor3 e) {
    Matriz4 m = { 0 };
    m.m[0][0] = e.x;
    m.m[1][1] = e.y;
    m.m[2][2] = e.z;
    m.m[3][3] = 1.0f;
    return m;
}

Matriz4 matriz4_rotação_x(float ângulo_rad) {
    float c = matemática_cosseno(ângulo_rad);
    float s = matemática_seno(ângulo_rad);
    return (Matriz4){ .m = {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f,    c,    s, 0.0f },
        { 0.0f,   -s,    c, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_y(float ângulo_rad) {
    float c = matemática_cosseno(ângulo_rad);
    float s = matemática_seno(ângulo_rad);
    return (Matriz4){ .m = {
        {    c, 0.0f,   -s, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        {    s, 0.0f,    c, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_z(float ângulo_rad) {
    float c = matemática_cosseno(ângulo_rad);
    float s = matemática_seno(ângulo_rad);
    return (Matriz4){ .m = {
        {    c,    s, 0.0f, 0.0f },
        {   -s,    c, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

/* Sistema de coordenadas mão direita (Right-Handed), câmara olha para -Z */
Matriz4 matriz4_olhar_para(Vetor3 posição, Vetor3 alvo, Vetor3 cima) {
    Vetor3 eixo_z = vetor3_normalizar(vetor3_subtrair(posição, alvo)); /* Para trás */
    Vetor3 eixo_x = vetor3_normalizar(vetor3_produto_vetorial(cima, eixo_z)); /* Direita */
    Vetor3 eixo_y = vetor3_produto_vetorial(eixo_z, eixo_x); /* Cima real */

    return (Matriz4){ .m = {
        { eixo_x.x, eixo_y.x, eixo_z.x, 0.0f },
        { eixo_x.y, eixo_y.y, eixo_z.y, 0.0f },
        { eixo_x.z, eixo_y.z, eixo_z.z, 0.0f },
        { -vetor3_produto_escalar(eixo_x, posição),
          -vetor3_produto_escalar(eixo_y, posição),
          -vetor3_produto_escalar(eixo_z, posição),
          1.0f }
    }};
}

/* Projeção em perspetiva (profundidade Z mapeada para) */
Matriz4 matriz4_perspetiva(float fov_rad, float aspeto, float próximo, float distante) {
    float tan_meio_fov = matemática_tangente(fov_rad * 0.5f);
    float f = 1.0f / tan_meio_fov;
    float alcance = próximo - distante;

    return (Matriz4){ .m = {
        { f / aspeto, 0.0f, 0.0f, 0.0f },
        { 0.0f,       f,    0.0f, 0.0f },
        { 0.0f,       0.0f, distante / alcance, -1.0f },
        { 0.0f,       0.0f, (próximo * distante) / alcance, 0.0f }
    }};
}

Matriz4 matriz4_ortográfica(float meia_largura, float meia_altura, float próximo, float distante) {
    float alcance = próximo - distante;
    return (Matriz4){ .m = {
        { 1.0f / meia_largura, 0.0f,                0.0f,              0.0f },
        { 0.0f,                1.0f / meia_altura,  0.0f,              0.0f },
        { 0.0f,                0.0f,                1.0f / alcance,    0.0f },
        { 0.0f,                0.0f,                próximo / alcance, 1.0f }
    }};
}

/* Projeta um ponto 3D do mundo para coordenadas de píxel no ecrã */
static bool ponto_3d_para_ecrã(Matriz4 vp, Vetor3 ponto, uint32_t largura, uint32_t altura, int32_t *x_saída, int32_t *y_saída) {
    Vetor4 clip = matriz4_multiplicar_vetor4(vp, (Vetor4){ ponto.x, ponto.y, ponto.z, 1.0f });
    if (clip.w <= 0.0001f) {
        return false;
    }

    float inv_w = 1.0f / clip.w;
    float ndc_x = clip.x * inv_w;
    float ndc_y = clip.y * inv_w;

    *x_saída = (int32_t)((ndc_x + 1.0f) * 0.5f * (float)largura);
    *y_saída = (int32_t)((1.0f - ndc_y) * 0.5f * (float)altura);
    return true;
}

static bool ponto_dentro_caixa(int32_t px, int32_t py, int32_t mín_x, int32_t mín_y, int32_t máx_x, int32_t máx_y) {
    return px >= mín_x && px <= máx_x && py >= mín_y && py <= máx_y;
}

/* --- Interseção e Ray Picking --- */

Raio câmara_gerar_raio(const Câmara *câmara, float rato_x, float rato_y, uint32_t largura, uint32_t altura) {
    float ndc_x = (2.0f * rato_x) / (float)largura - 1.0f;
    float ndc_y = 1.0f - (2.0f * rato_y) / (float)altura;

    float aspeto = (float)largura / (float)altura;
    float tan_meio_fov = matemática_tangente(câmara->fov_radianos * 0.5f);

    Vetor3 frente = vetor3_normalizar(vetor3_subtrair(câmara->alvo, câmara->posição));
    Vetor3 direita = vetor3_normalizar(vetor3_produto_vetorial(frente, câmara->cima));
    Vetor3 cima_real = vetor3_produto_vetorial(direita, frente);

    if (câmara->ortográfica) {
        float meia_altura = câmara->distância_órbita * tan_meio_fov;
        float meia_largura = meia_altura * aspeto;
        Vetor3 desl_x = vetor3_escalar(direita, ndc_x * meia_largura);
        Vetor3 desl_y = vetor3_escalar(cima_real, ndc_y * meia_altura);

        return (Raio){
            .origem = vetor3_somar(câmara->posição, vetor3_somar(desl_x, desl_y)),
            .direção = frente
        };
    }

    Vetor3 dir_câmara = { ndc_x * aspeto * tan_meio_fov, ndc_y * tan_meio_fov, -1.0f };
    Vetor3 dir_mundo = vetor3_somar(
        vetor3_somar(vetor3_escalar(direita, dir_câmara.x), vetor3_escalar(cima_real, dir_câmara.y)),
        frente
    );

    return (Raio){
        .origem = câmara->posição,
        .direção = vetor3_normalizar(dir_mundo)
    };
}

bool raio_interseta_segmento(Raio raio, Vetor3 p0, Vetor3 p1, float raio_tolerância, float *distância_saída) {
    Vetor3 u = vetor3_subtrair(p1, p0);
    Vetor3 v = raio.direção;
    Vetor3 w = vetor3_subtrair(p0, raio.origem);

    float a = vetor3_produto_escalar(u, u);
    float b = vetor3_produto_escalar(u, v);
    float c = vetor3_produto_escalar(v, v);
    float d = vetor3_produto_escalar(u, w);
    float e = vetor3_produto_escalar(v, w);

    float denominador = a * c - b * b;
    float sc = 0.0f;
    float tc = 0.0f;

    if (denominador < ÉPSILON) {
        sc = 0.0f;
        tc = (b > c ? d / b : e / c);
    } else {
        sc = (b * e - c * d) / denominador;
        tc = (a * e - b * d) / denominador;
    }

    if (sc < 0.0f) {
        sc = 0.0f;
        tc = e / c;
    } else if (sc > 1.0f) {
        sc = 1.0f;
        tc = (e + b) / c;
    }

    if (tc < ÉPSILON) {
        return false;
    }

    Vetor3 ponto_seg = vetor3_somar(p0, vetor3_escalar(u, sc));
    Vetor3 ponto_raio = vetor3_somar(raio.origem, vetor3_escalar(v, tc));
    float dist = vetor3_comprimento(vetor3_subtrair(ponto_seg, ponto_raio));

    if (dist <= raio_tolerância) {
        if (distância_saída) {
            *distância_saída = tc;
        }
        return true;
    }

    return false;
}

/* Algoritmo de Möller–Trumbore para interseção Raio-Triângulo */
bool raio_interseta_triângulo(Raio raio, Vetor3 v0, Vetor3 v1, Vetor3 v2, float *distância_saída) {
    Vetor3 aresta1 = vetor3_subtrair(v1, v0);
    Vetor3 aresta2 = vetor3_subtrair(v2, v0);
    Vetor3 h = vetor3_produto_vetorial(raio.direção, aresta2);
    float a = vetor3_produto_escalar(aresta1, h);

    /* Se 'a' for próximo de zero, o raio é paralelo ao triângulo */
    if (matemática_absoluto(a) < ÉPSILON) {
        return false;
    }

    float f = 1.0f / a;
    Vetor3 s = vetor3_subtrair(raio.origem, v0);
    float u = f * vetor3_produto_escalar(s, h);

    if (u < 0.0f || u > 1.0f) {
        return false;
    }

    Vetor3 q = vetor3_produto_vetorial(s, aresta1);
    float v = f * vetor3_produto_escalar(raio.direção, q);

    if (v < 0.0f || u + v > 1.0f) {
        return false;
    }

    /* Calcular distância 't' ao longo do raio até ao ponto de interseção */
    float t = f * vetor3_produto_escalar(aresta2, q);
    if (t > ÉPSILON) {
        if (distância_saída) {
            *distância_saída = t;
        }
        return true;
    }

    return false;
}

/* Útil para selecionar vértices individuais no ecrã */
bool raio_interseta_esfera(Raio raio, Vetor3 centro, float raio_esfera, float *distância_saída) {
    Vetor3 oc = vetor3_subtrair(raio.origem, centro);
    float b = vetor3_produto_escalar(oc, raio.direção);
    float c = vetor3_produto_escalar(oc, oc) - raio_esfera * raio_esfera;
    float discriminante = b * b - c;

    if (discriminante < 0.0f) {
        return false;
    }

    float t = -b - matemática_raiz_quadrada(discriminante);
    if (t > ÉPSILON) {
        if (distância_saída) {
            *distância_saída = t;
        }
        return true;
    }

    return false;
}

static void triângulo_inverter_sentido(Triângulo *tri) {
    uint32_t temp = tri->índices[1];
    tri->índices[1] = tri->índices[2];
    tri->índices[2] = temp;
    tri->normal_face = vetor3_escalar(tri->normal_face, -1.0f);
}

static Caixa_AABB aabb_vazia(void) {
    return (Caixa_AABB){
        .mínimo = {  1e30f,  1e30f,  1e30f },
        .máximo = { -1e30f, -1e30f, -1e30f }
    };
}

static Caixa_AABB aabb_expandir_ponto(Caixa_AABB caixa, Vetor3 ponto) {
    return (Caixa_AABB){
        .mínimo = {
            matemática_mínimo(caixa.mínimo.x, ponto.x),
            matemática_mínimo(caixa.mínimo.y, ponto.y),
            matemática_mínimo(caixa.mínimo.z, ponto.z)
        },
        .máximo = {
            matemática_máximo(caixa.máximo.x, ponto.x),
            matemática_máximo(caixa.máximo.y, ponto.y),
            matemática_máximo(caixa.máximo.z, ponto.z)
        }
    };
}

static Caixa_AABB aabb_unir(Caixa_AABB a, Caixa_AABB b) {
    return (Caixa_AABB){
        .mínimo = {
            matemática_mínimo(a.mínimo.x, b.mínimo.x),
            matemática_mínimo(a.mínimo.y, b.mínimo.y),
            matemática_mínimo(a.mínimo.z, b.mínimo.z)
        },
        .máximo = {
            matemática_máximo(a.máximo.x, b.máximo.x),
            matemática_máximo(a.máximo.y, b.máximo.y),
            matemática_máximo(a.máximo.z, b.máximo.z)
        }
    };
}

static bool raio_interseta_aabb(Raio raio, Caixa_AABB caixa, float t_máx_atual) {
    float t_mín = 0.0f;
    float t_máx = t_máx_atual;

    const float origens[3]   = { raio.origem.x, raio.origem.y, raio.origem.z };
    const float direções[3]  = { raio.direção.x, raio.direção.y, raio.direção.z };
    const float mínimos[3]   = { caixa.mínimo.x, caixa.mínimo.y, caixa.mínimo.z };
    const float máximos[3]   = { caixa.máximo.x, caixa.máximo.y, caixa.máximo.z };

    for (int i = 0; i < 3; ++i) {
        if (matemática_absoluto(direções[i]) < ÉPSILON) {
            if (origens[i] < mínimos[i] || origens[i] > máximos[i]) {
                return false;
            }
        } else {
            float inv_d = 1.0f / direções[i];
            float t1 = (mínimos[i] - origens[i]) * inv_d;
            float t2 = (máximos[i] - origens[i]) * inv_d;
            if (t1 > t2) {
                float temp = t1;
                t1 = t2;
                t2 = temp;
            }
            if (t1 > t_mín) t_mín = t1;
            if (t2 < t_máx) t_máx = t2;
            if (t_mín > t_máx) {
                return false;
            }
        }
    }
    return true;
}

static void bvh_libertar(Árvore_BVH *bvh) {
    free(bvh->nós);
    free(bvh->índices_triângulos);
    *bvh = (Árvore_BVH){ 0 };
}

static uint32_t bvh_alocar_nó(Árvore_BVH *bvh) {
    if (bvh->contagem_nós >= bvh->capacidade_nós) {
        size_t nova_cap = bvh->capacidade_nós == 0 ? 128 : bvh->capacidade_nós * 2;
        size_t bytes = 0;
        if (ckd_mul(&bytes, nova_cap, sizeof(Nó_BVH))) {
            return UINT32_MAX;
        }
        Nó_BVH *novo_bloco = realloc(bvh->nós, bytes);
        if (!novo_bloco) {
            return UINT32_MAX;
        }
        bvh->nós = novo_bloco;
        bvh->capacidade_nós = nova_cap;
    }
    uint32_t índice = (uint32_t)bvh->contagem_nós++;
    bvh->nós[índice] = (Nó_BVH){ .esquerda = UINT32_MAX, .direita = UINT32_MAX };
    return índice;
}

static uint32_t bvh_construir_recursivo(
    Árvore_BVH *bvh,
    const Caixa_AABB *caixas_tri,
    const Vetor3 *centroides_tri,
    uint32_t início,
    uint32_t contagem,
    uint32_t profundidade
) {
    uint32_t índice_nó = bvh_alocar_nó(bvh);
    if (índice_nó == UINT32_MAX) {
        return UINT32_MAX;
    }

    Caixa_AABB caixa_nó = aabb_vazia();
    Caixa_AABB caixa_centroides = aabb_vazia();

    for (uint32_t i = 0; i < contagem; ++i) {
        uint32_t id_tri = bvh->índices_triângulos[início + i];
        caixa_nó = aabb_unir(caixa_nó, caixas_tri[id_tri]);
        caixa_centroides = aabb_expandir_ponto(caixa_centroides, centroides_tri[id_tri]);
    }

    bvh->nós[índice_nó].caixa = caixa_nó;

    if (contagem <= 4 || profundidade >= 24) {
        bvh->nós[índice_nó].início_triângulos = início;
        bvh->nós[índice_nó].contagem_triângulos = contagem;
        return índice_nó;
    }

    Vetor3 extensão = vetor3_subtrair(caixa_centroides.máximo, caixa_centroides.mínimo);
    int eixo = 0;
    if (extensão.y > extensão.x && extensão.y > extensão.z) eixo = 1;
    else if (extensão.z > extensão.x) eixo = 2;

    float min_c = (eixo == 0) ? caixa_centroides.mínimo.x : (eixo == 1 ? caixa_centroides.mínimo.y : caixa_centroides.mínimo.z);
    float max_c = (eixo == 0) ? caixa_centroides.máximo.x : (eixo == 1 ? caixa_centroides.máximo.y : caixa_centroides.máximo.z);

    if ((max_c - min_c) < ÉPSILON) {
        bvh->nós[índice_nó].início_triângulos = início;
        bvh->nós[índice_nó].contagem_triângulos = contagem;
        return índice_nó;
    }

    float corte = 0.5f * (min_c + max_c);
    uint32_t esq = início;
    uint32_t dir = início + contagem - 1;

    while (esq <= dir) {
        uint32_t id_tri = bvh->índices_triângulos[esq];
        float val = (eixo == 0) ? centroides_tri[id_tri].x : (eixo == 1 ? centroides_tri[id_tri].y : centroides_tri[id_tri].z);
        if (val < corte) {
            esq++;
        } else {
            uint32_t temp = bvh->índices_triângulos[esq];
            bvh->índices_triângulos[esq] = bvh->índices_triângulos[dir];
            bvh->índices_triângulos[dir] = temp;
            if (dir == 0) break;
            dir--;
        }
    }

    uint32_t contagem_esq = esq - início;
    if (contagem_esq == 0 || contagem_esq == contagem) {
        contagem_esq = contagem / 2;
    }

    uint32_t filho_esq = bvh_construir_recursivo(bvh, caixas_tri, centroides_tri, início, contagem_esq, profundidade + 1);
    uint32_t filho_dir = bvh_construir_recursivo(bvh, caixas_tri, centroides_tri, início + contagem_esq, contagem - contagem_esq, profundidade + 1);

    bvh->nós[índice_nó].esquerda = filho_esq;
    bvh->nós[índice_nó].direita = filho_dir;
    return índice_nó;
}

static size_t malha_contar_triângulos_selecionados(const Malha *malha) {
    if (!malha) return 0;
    size_t contagem = 0;
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        if (malha->triângulos[i].selecionado) {
            contagem++;
        }
    }
    return contagem;
}

static void malha_inverter_normais_seleção(Malha *malha, bool apenas_selecionados) {
    if (!malha || malha->contagem_triângulos == 0) return;

    bool alterou = false;
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        if (!apenas_selecionados || malha->triângulos[i].selecionado) {
            triângulo_inverter_sentido(&malha->triângulos[i]);
            alterou = true;
        }
    }

    if (alterou) {
        malha_recalcular_normais(malha);
    }
}

static void radix_sort_passo_aresta(
    const Aresta_Adjacência *origem,
    Aresta_Adjacência *destino,
    size_t contagem,
    unsigned int deslocamento_bits
) {
    size_t baldes[256] = { 0 };

    for (size_t i = 0; i < contagem; ++i) {
        uint64_t chave = ((uint64_t)origem[i].v_mín << 32) | (uint64_t)origem[i].v_máx;
        uint8_t byte = (uint8_t)((chave >> deslocamento_bits) & 0xFFu);
        baldes[byte]++;
    }

    size_t acumulado = 0;
    for (size_t b = 0; b < 256; ++b) {
        size_t atual = baldes[b];
        baldes[b] = acumulado;
        acumulado += atual;
    }

    for (size_t i = 0; i < contagem; ++i) {
        uint64_t chave = ((uint64_t)origem[i].v_mín << 32) | (uint64_t)origem[i].v_máx;
        uint8_t byte = (uint8_t)((chave >> deslocamento_bits) & 0xFFu);
        destino[baldes[byte]++] = origem[i];
    }
}

static void ordenar_arestas_adjacência(Aresta_Adjacência *lista, size_t contagem) {
    if (!lista || contagem < 2) {
        return;
    }

    /* Para listas muito pequenas, o Insertion Sort evita alocações */
    if (contagem <= 32) {
        for (size_t i = 1; i < contagem; ++i) {
            Aresta_Adjacência chave = lista[i];
            size_t j = i;
            while (j > 0 && (lista[j - 1].v_mín > chave.v_mín ||
                  (lista[j - 1].v_mín == chave.v_mín && lista[j - 1].v_máx > chave.v_máx))) {
                lista[j] = lista[j - 1];
                j--;
            }
            lista[j] = chave;
        }
        return;
    }

    size_t bytes = 0;
    if (ckd_mul(&bytes, contagem, sizeof(Aresta_Adjacência))) {
        return;
    }

    Aresta_Adjacência *auxiliar = malloc(bytes);
    if (!auxiliar) {
        return;
    }

    /* 8 passagens (64 bits: 32 bits inferiores de v_máx + 32 bits superiores de v_mín) */
    for (unsigned int passagem = 0; passagem < 8; ++passagem) {
        unsigned int deslocamento = passagem * 8u;
        if ((passagem & 1u) == 0u) {
            radix_sort_passo_aresta(lista, auxiliar, contagem, deslocamento);
        } else {
            radix_sort_passo_aresta(auxiliar, lista, contagem, deslocamento);
        }
    }

    free(auxiliar);
}

static void malha_construir_grafo_vizinhos(const Malha *malha, uint32_t *vizinhos, uint8_t *sentidos_relativos) {
    size_t n_tri = malha->contagem_triângulos;
    size_t n_itens = n_tri * 3;

    for (size_t i = 0; i < n_itens; ++i) {
        vizinhos[i] = UINT32_MAX;
        sentidos_relativos[i] = 0;
    }

    Aresta_Adjacência *lista = malloc(n_itens * sizeof(Aresta_Adjacência));
    if (!lista) return;

    for (size_t t = 0; t < n_tri; ++t) {
        for (int a = 0; a < 3; ++a) {
            uint32_t va = malha->triângulos[t].índices[a];
            uint32_t vb = malha->triângulos[t].índices[(a + 1) % 3];
            size_t idx = t * 3 + (size_t)a;
            if (va < vb) {
                lista[idx] = (Aresta_Adjacência){ va, vb, (uint32_t)t, 0 };
            } else {
                lista[idx] = (Aresta_Adjacência){ vb, va, (uint32_t)t, 1 };
            }
        }
    }

    ordenar_arestas_adjacência(lista, n_itens);

    size_t i = 0;
    while (i < n_itens) {
        size_t j = i + 1;
        while (j < n_itens && lista[j].v_mín == lista[i].v_mín && lista[j].v_máx == lista[i].v_máx) {
            j++;
        }
        if (j - i == 2) {
            uint32_t t0 = lista[i].triângulo;
            uint32_t t1 = lista[i + 1].triângulo;
            uint8_t mesmo_sentido = (lista[i].sentido == lista[i + 1].sentido) ? 1 : 0;

            for (int k = 0; k < 3; ++k) {
                if (vizinhos[t0 * 3 + (size_t)k] == UINT32_MAX) {
                    vizinhos[t0 * 3 + (size_t)k] = t1;
                    sentidos_relativos[t0 * 3 + (size_t)k] = mesmo_sentido;
                    break;
                }
            }
            for (int k = 0; k < 3; ++k) {
                if (vizinhos[t1 * 3 + (size_t)k] == UINT32_MAX) {
                    vizinhos[t1 * 3 + (size_t)k] = t0;
                    sentidos_relativos[t1 * 3 + (size_t)k] = mesmo_sentido;
                    break;
                }
            }
        }
        i = j;
    }

    free(lista);
}

static float triângulo_volume_com_sinal(const Malha *malha, uint32_t idx_tri) {
    Vetor3 v0 = malha->vértices[malha->triângulos[idx_tri].índices[0]].posição;
    Vetor3 v1 = malha->vértices[malha->triângulos[idx_tri].índices[1]].posição;
    Vetor3 v2 = malha->vértices[malha->triângulos[idx_tri].índices[2]].posição;
    return vetor3_produto_escalar(v0, vetor3_produto_vetorial(v1, v2)) / 6.0f;
}

static void malha_recalcular_normais_exterior(Malha *malha) {
    if (!malha || malha->contagem_triângulos == 0) return;

    size_t n_tri = malha->contagem_triângulos;
    uint32_t *vizinhos = malloc(n_tri * 3 * sizeof(uint32_t));
    uint8_t *sentidos_rel = malloc(n_tri * 3 * sizeof(uint8_t));
    uint8_t *estado = calloc(n_tri, sizeof(uint8_t)); /* 0: não visitado, 1: manter, 2: inverter */
    uint32_t *fila = malloc(n_tri * sizeof(uint32_t));

    if (!vizinhos || !sentidos_rel || !estado || !fila) {
        free(vizinhos);
        free(sentidos_rel);
        free(estado);
        free(fila);
        return;
    }

    malha_construir_grafo_vizinhos(malha, vizinhos, sentidos_rel);

    for (size_t início = 0; início < n_tri; ++início) {
        if (estado[início] != 0) continue;

        size_t cabeça = 0;
        size_t cauda = 0;
        estado[início] = 1;
        fila[cauda++] = (uint32_t)início;

        while (cabeça < cauda) {
            uint32_t atual = fila[cabeça++];
            bool atual_invertido = (estado[atual] == 2);

            for (int k = 0; k < 3; ++k) {
                uint32_t viz = vizinhos[atual * 3 + (size_t)k];
                if (viz == UINT32_MAX || estado[viz] != 0) continue;

                bool aresta_conflituosa = (sentidos_rel[atual * 3 + (size_t)k] == 1);
                bool viz_deve_inverter = atual_invertido ^ aresta_conflituosa;

                estado[viz] = viz_deve_inverter ? 2 : 1;
                fila[cauda++] = viz;
            }
        }

        float volume_componente = 0.0f;
        for (size_t i = 0; i < cauda; ++i) {
            uint32_t t = fila[i];
            if (estado[t] == 2) {
                triângulo_inverter_sentido(&malha->triângulos[t]);
            }
            volume_componente += triângulo_volume_com_sinal(malha, t);
        }

        if (volume_componente < 0.0f) {
            for (size_t i = 0; i < cauda; ++i) {
                triângulo_inverter_sentido(&malha->triângulos[fila[i]]);
            }
        }
    }

    free(vizinhos);
    free(sentidos_rel);
    free(estado);
    free(fila);

    malha_recalcular_normais(malha);
}

static void malha_garantir_bvh(Malha *malha) {
    if (!malha || !malha->bvh_suja) {
        return;
    }

    size_t n_tri = malha->contagem_triângulos;
    malha->bvh.contagem_nós = 0;

    if (n_tri == 0) {
        malha->bvh_suja = false;
        return;
    }

    if (malha->bvh.capacidade_índices < n_tri) {
        uint32_t *novos = realloc(malha->bvh.índices_triângulos, n_tri * sizeof(uint32_t));
        if (!novos) return;
        malha->bvh.índices_triângulos = novos;
        malha->bvh.capacidade_índices = n_tri;
    }

    Caixa_AABB *caixas = malloc(n_tri * sizeof(Caixa_AABB));
    Vetor3 *centroides = malloc(n_tri * sizeof(Vetor3));
    if (!caixas || !centroides) {
        free(caixas);
        free(centroides);
        return;
    }

    for (size_t i = 0; i < n_tri; ++i) {
        malha->bvh.índices_triângulos[i] = (uint32_t)i;
        Vetor3 v0 = malha->vértices[malha->triângulos[i].índices[0]].posição;
        Vetor3 v1 = malha->vértices[malha->triângulos[i].índices[1]].posição;
        Vetor3 v2 = malha->vértices[malha->triângulos[i].índices[2]].posição;

        Caixa_AABB c = aabb_vazia();
        c = aabb_expandir_ponto(c, v0);
        c = aabb_expandir_ponto(c, v1);
        c = aabb_expandir_ponto(c, v2);
        caixas[i] = c;
        centroides[i] = vetor3_escalar(vetor3_somar(vetor3_somar(v0, v1), v2), 1.0f / 3.0f);
    }

    bvh_construir_recursivo(&malha->bvh, caixas, centroides, 0, (uint32_t)n_tri, 0);

    free(caixas);
    free(centroides);
    malha->bvh_suja = false;
}

static bool malha_intersetar_raio_bvh(
    Malha *malha,
    Raio raio_local,
    float *menor_dist,
    uint32_t *triângulo_atingido
) {
    malha_garantir_bvh(malha);
    if (malha->bvh.contagem_nós == 0) {
        return false;
    }

    uint32_t pilha[64];
    size_t topo = 0;
    pilha[topo++] = 0;

    bool acertou = false;

    while (topo > 0) {
        uint32_t idx_nó = pilha[--topo];
        const Nó_BVH *nó = &malha->bvh.nós[idx_nó];

        if (!raio_interseta_aabb(raio_local, nó->caixa, *menor_dist)) {
            continue;
        }

        if (nó->contagem_triângulos > 0) {
            for (uint32_t i = 0; i < nó->contagem_triângulos; ++i) {
                uint32_t id_tri = malha->bvh.índices_triângulos[nó->início_triângulos + i];
                const Triângulo *tri = &malha->triângulos[id_tri];
                Vetor3 v0 = malha->vértices[tri->índices[0]].posição;
                Vetor3 v1 = malha->vértices[tri->índices[1]].posição;
                Vetor3 v2 = malha->vértices[tri->índices[2]].posição;

                float dist = 0.0f;
                if (raio_interseta_triângulo(raio_local, v0, v1, v2, &dist) && dist < *menor_dist) {
                    *menor_dist = dist;
                    if (triângulo_atingido) {
                        *triângulo_atingido = id_tri;
                    }
                    acertou = true;
                }
            }
        } else {
            if (nó->esquerda != UINT32_MAX && topo < 64) pilha[topo++] = nó->esquerda;
            if (nó->direita != UINT32_MAX && topo < 64)  pilha[topo++] = nó->direita;
        }
    }

    return acertou;
}

static Vetor3 transformar_ponto(Matriz4 m, Vetor3 p) {
    Vetor4 r = matriz4_multiplicar_vetor4(m, (Vetor4){ p.x, p.y, p.z, 1.0f });
    return (Vetor3){ r.x, r.y, r.z };
}

static Vetor3 transformar_ponto_inverso_objeto(const Objeto_3D *obj, Vetor3 ponto_mundo) {
    Vetor3 rel = vetor3_subtrair(ponto_mundo, obj->posição);
    Matriz4 rz = matriz4_rotação_z(-obj->rotação_rad.z);
    Matriz4 ry = matriz4_rotação_y(-obj->rotação_rad.y);
    Matriz4 rx = matriz4_rotação_x(-obj->rotação_rad.x);
    Matriz4 rot_inv = matriz4_multiplicar(matriz4_multiplicar(rz, ry), rx);
    Vetor3 sem_rot = transformar_ponto(rot_inv, rel);

    return (Vetor3){
        .x = (matemática_absoluto(obj->escala.x) > ÉPSILON) ? (sem_rot.x / obj->escala.x) : 0.0f,
        .y = (matemática_absoluto(obj->escala.y) > ÉPSILON) ? (sem_rot.y / obj->escala.y) : 0.0f,
        .z = (matemática_absoluto(obj->escala.z) > ÉPSILON) ? (sem_rot.z / obj->escala.z) : 0.0f
    };
}

static Raio raio_para_espaço_local_objeto(const Objeto_3D *obj, Raio raio_mundo) {
    Vetor3 origem_local = transformar_ponto_inverso_objeto(obj, raio_mundo.origem);
    Vetor3 ponto_destino_mundo = vetor3_somar(raio_mundo.origem, raio_mundo.direção);
    Vetor3 ponto_destino_local = transformar_ponto_inverso_objeto(obj, ponto_destino_mundo);

    return (Raio){
        .origem = origem_local,
        .direção = vetor3_subtrair(ponto_destino_local, origem_local)
    };
}

/* Calcula o parâmetro 't' na reta (origem_reta + t * dir_reta) mais próximo do raio */
static float reta_ponto_mais_próximo_do_raio(Vetor3 origem_reta, Vetor3 dir_reta, Raio raio, float *distância_entre_retas) {
    Vetor3 w0 = vetor3_subtrair(origem_reta, raio.origem);
    float a = vetor3_produto_escalar(dir_reta, dir_reta);
    float b = vetor3_produto_escalar(dir_reta, raio.direção);
    float c = vetor3_produto_escalar(raio.direção, raio.direção);
    float d = vetor3_produto_escalar(dir_reta, w0);
    float e = vetor3_produto_escalar(raio.direção, w0);

    float denominador = a * c - b * b;
    float t_reta = 0.0f;
    float t_raio = 0.0f;

    if (denominador < ÉPSILON) {
        t_reta = 0.0f;
        t_raio = b > c ? (d / b) : (e / c);
    } else {
        t_reta = (b * e - c * d) / denominador;
        t_raio = (a * e - b * d) / denominador;
    }

    if (distância_entre_retas) {
        if (t_raio < 0.0f) {
            t_raio = 0.0f;
        }
        Vetor3 p_reta = vetor3_somar(origem_reta, vetor3_escalar(dir_reta, t_reta));
        Vetor3 p_raio = vetor3_somar(raio.origem, vetor3_escalar(raio.direção, t_raio));
        *distância_entre_retas = vetor3_comprimento(vetor3_subtrair(p_reta, p_raio));
    }

    return t_reta;
}

static Vetor3 gizmo_direção_eixo(Eixo_Gizmo eixo) {
    switch (eixo) {
        case EIXO_X: return (Vetor3){ 1.0f, 0.0f, 0.0f };
        case EIXO_Y: return (Vetor3){ 0.0f, 1.0f, 0.0f };
        case EIXO_Z: return (Vetor3){ 0.0f, 0.0f, 1.0f };
        default:     return (Vetor3){ 0.0f, 0.0f, 0.0f };
    }
}

/* ============================================================================
 * SECÇÃO 3: GESTÃO DE MALHA E MODELAÇÃO
 * ============================================================================ */

void malha_inicializar(Malha *malha) {
    *malha = (Malha){ 0 };
}

void malha_libertar(Malha *malha) {
    free(malha->vértices);
    free(malha->arestas);
    free(malha->triângulos);
    free(malha->meia_aresta_gémea);
    free(malha->meia_aresta_aresta);
    free(malha->vértice_meia_aresta);
    free(malha->máscara_trabalho);
    bvh_libertar(&malha->bvh);
    *malha = (Malha){ 0 };
}

static bool malha_adicionar_vértice(Malha *malha, Vértice vértice, uint32_t *índice_saída) {
    if (malha->contagem_vértices >= malha->capacidade_vértices) {
        size_t nova_capacidade = malha->capacidade_vértices == 0 ? 64 : malha->capacidade_vértices * 2;
        size_t bytes_necessários = 0;

        if (ckd_mul(&bytes_necessários, nova_capacidade, sizeof(Vértice))) {
            return false;
        }

        Vértice *novo_bloco = realloc(malha->vértices, bytes_necessários);
        if (!novo_bloco) {
            return false;
        }

        malha->vértices = novo_bloco;
        malha->capacidade_vértices = nova_capacidade;
    }

    uint32_t índice = (uint32_t)malha->contagem_vértices;
    malha->vértices[índice] = vértice;
    malha->contagem_vértices++;

    if (índice_saída) {
        *índice_saída = índice;
    }
    return true;
}

static bool malha_adicionar_triângulo(Malha *malha, Triângulo triângulo) {
    if (malha->contagem_triângulos >= malha->capacidade_triângulos) {
        size_t nova_capacidade = malha->capacidade_triângulos == 0 ? 64 : malha->capacidade_triângulos * 2;
        size_t bytes_necessários = 0;

        if (ckd_mul(&bytes_necessários, nova_capacidade, sizeof(Triângulo))) {
            return false;
        }

        Triângulo *novo_bloco = realloc(malha->triângulos, bytes_necessários);
        if (!novo_bloco) {
            return false;
        }

        malha->triângulos = novo_bloco;
        malha->capacidade_triângulos = nova_capacidade;
    }

    malha->triângulos[malha->contagem_triângulos] = triângulo;
    malha->contagem_triângulos++;
    return true;
}

void malha_recalcular_normais(Malha *malha) {
    malha->bvh_suja = true;

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        malha->vértices[i].normal = (Vetor3){ 0.0f, 0.0f, 0.0f };
    }

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        Triângulo *tri = &malha->triângulos[i];

        uint32_t i0 = tri->índices[0];
        uint32_t i1 = tri->índices[1];
        uint32_t i2 = tri->índices[2];

        Vetor3 v0 = malha->vértices[i0].posição;
        Vetor3 v1 = malha->vértices[i1].posição;
        Vetor3 v2 = malha->vértices[i2].posição;

        Vetor3 aresta1 = vetor3_subtrair(v1, v0);
        Vetor3 aresta2 = vetor3_subtrair(v2, v0);

        Vetor3 normal_bruta = vetor3_produto_vetorial(aresta1, aresta2);
        tri->normal_face = vetor3_normalizar(normal_bruta);

        malha->vértices[i0].normal = vetor3_somar(malha->vértices[i0].normal, tri->normal_face);
        malha->vértices[i1].normal = vetor3_somar(malha->vértices[i1].normal, tri->normal_face);
        malha->vértices[i2].normal = vetor3_somar(malha->vértices[i2].normal, tri->normal_face);
    }

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        malha->vértices[i].normal = vetor3_normalizar(malha->vértices[i].normal);
    }
}

static uint64_t dispersão_aresta_64(uint32_t menor, uint32_t maior) {
    uint64_t chave = ((uint64_t)menor << 32) | (uint64_t)maior;
    chave ^= chave >> 33;
    chave *= 0xff51afd7ed558ccdULL;
    chave ^= chave >> 33;
    chave *= 0xc4ceb9fe1a85ec53ULL;
    chave ^= chave >> 33;
    return chave == 0 ? 1 : chave; /* 0 fica reservado para espaço vazio */
}

static bool malha_garantir_buffers_topologia(Malha *malha) {
    size_t n_v = malha->contagem_vértices;
    size_t n_cantos = malha->contagem_triângulos * 3;

    if (n_v > malha->capacidade_topo_vértices) {
        size_t bytes = 0;
        if (ckd_mul(&bytes, n_v, sizeof(uint32_t))) return false;
        uint32_t *novo_v = realloc(malha->vértice_meia_aresta, bytes);
        if (!novo_v) return false;
        malha->vértice_meia_aresta = novo_v;
        malha->capacidade_topo_vértices = n_v;
    }

    if (n_cantos > malha->capacidade_cantos) {
        size_t bytes = 0;
        if (ckd_mul(&bytes, n_cantos, sizeof(uint32_t))) return false;
        uint32_t *novas_gémeas = realloc(malha->meia_aresta_gémea, bytes);
        if (!novas_gémeas) return false;
        malha->meia_aresta_gémea = novas_gémeas;

        uint32_t *novas_arestas = realloc(malha->meia_aresta_aresta, bytes);
        if (!novas_arestas) return false;
        malha->meia_aresta_aresta = novas_arestas;
        malha->capacidade_cantos = n_cantos;
    }

    for (size_t i = 0; i < n_v; ++i) {
        malha->vértice_meia_aresta[i] = UINT32_MAX;
    }
    for (size_t i = 0; i < n_cantos; ++i) {
        malha->meia_aresta_gémea[i] = UINT32_MAX;
        malha->meia_aresta_aresta[i] = UINT32_MAX;
    }
    return true;
}

static void malha_emparelhar_cantos_ordenados(
    Malha *malha,
    const Aresta_Adjacência *lista,
    size_t n_cantos
) {
    size_t i = 0;
    while (i < n_cantos) {
        size_t j = i + 1;
        while (j < n_cantos && lista[j].v_mín == lista[i].v_mín && lista[j].v_máx == lista[i].v_máx) {
            j++;
        }

        uint32_t idx_aresta = UINT32_MAX;
        if (malha->contagem_arestas >= malha->capacidade_arestas) {
            size_t nova_cap = malha->capacidade_arestas == 0 ? 64 : malha->capacidade_arestas * 2;
            size_t bytes = 0;
            if (!ckd_mul(&bytes, nova_cap, sizeof(Aresta))) {
                Aresta *bloco = realloc(malha->arestas, bytes);
                if (bloco) {
                    malha->arestas = bloco;
                    malha->capacidade_arestas = nova_cap;
                }
            }
        }

        if (malha->contagem_arestas < malha->capacidade_arestas) {
            idx_aresta = (uint32_t)malha->contagem_arestas++;
            malha->arestas[idx_aresta] = (Aresta){
                .v0 = lista[i].v_mín,
                .v1 = lista[i].v_máx,
                .selecionada = false
            };
        }

        for (size_t k = i; k < j; ++k) {
            malha->meia_aresta_aresta[lista[k].triângulo] = idx_aresta;
        }

        if (j - i == 2 && lista[i].sentido != lista[i + 1].sentido) {
            uint32_t c0 = lista[i].triângulo;
            uint32_t c1 = lista[i + 1].triângulo;
            malha->meia_aresta_gémea[c0] = c1;
            malha->meia_aresta_gémea[c1] = c0;
        }
        i = j;
    }
}

void malha_reconstruir_arestas(Malha *malha) {
    if (!malha) return;

    malha->contagem_arestas = 0;
    size_t n_tri = malha->contagem_triângulos;
    size_t n_cantos = n_tri * 3;

    if (n_tri == 0 || !malha_garantir_buffers_topologia(malha)) {
        malha->topologia_suja = false;
        return;
    }

    Aresta_Adjacência *lista = malloc(n_cantos * sizeof(Aresta_Adjacência));
    if (!lista) return;

    for (size_t t = 0; t < n_tri; ++t) {
        const uint32_t *idx = malha->triângulos[t].índices;
        for (uint32_t a = 0; a < 3; ++a) {
            uint32_t va = idx[a];
            uint32_t vb = idx[(a + 1) % 3];
            uint32_t canto = (uint32_t)(t * 3 + a);

            if (malha->vértice_meia_aresta[va] == UINT32_MAX) {
                malha->vértice_meia_aresta[va] = canto;
            }
            if (va < vb) {
                lista[canto] = (Aresta_Adjacência){ va, vb, canto, 0 };
            } else {
                lista[canto] = (Aresta_Adjacência){ vb, va, canto, 1 };
            }
        }
    }

    ordenar_arestas_adjacência(lista, n_cantos);
    malha_emparelhar_cantos_ordenados(malha, lista, n_cantos);

    /* Priorizar cantos de fronteira em vértice_meia_aresta para travessias completas */
    for (size_t c = 0; c < n_cantos; ++c) {
        if (malha->meia_aresta_gémea[c] == UINT32_MAX) {
            uint32_t v_origem = malha->triângulos[c / 3].índices[c % 3];
            malha->vértice_meia_aresta[v_origem] = (uint32_t)c;
        }
    }

    free(lista);
    malha->topologia_suja = false;
}

static void malha_garantir_topologia(Malha *malha) {
    if (malha && malha->topologia_suja) {
        malha_reconstruir_arestas(malha);
    }
}

void malha_criar_plano(Malha *malha, float tamanho) {
    if (!malha) return;

    malha->contagem_vértices = 0;
    malha->contagem_triângulos = 0;
    malha->contagem_arestas = 0;

    float m = tamanho * 0.5f;
    Cor_RGBA cor = { .r = 185, .g = 190, .b = 200, .a = 255 };

    Vetor3 pos[4] = {
        { -m, 0.0f,  m },
        {  m, 0.0f,  m },
        {  m, 0.0f, -m },
        { -m, 0.0f, -m }
    };

    uint32_t idx[4];
    for (int i = 0; i < 4; ++i) {
        malha_adicionar_vértice(malha, (Vértice){ .posição = pos[i] }, &idx[i]);
    }

    malha_adicionar_triângulo(malha, (Triângulo){ .índices = { idx[0], idx[1], idx[2] }, .cor = cor });
    malha_adicionar_triângulo(malha, (Triângulo){ .índices = { idx[0], idx[2], idx[3] }, .cor = cor });

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
}

void malha_criar_cubo(Malha *malha, float tamanho) {
    /* Reiniciar contagens sem libertar a capacidade já alocada */
    malha->contagem_vértices = 0;
    malha->contagem_arestas = 0;
    malha->contagem_triângulos = 0;

    float m = tamanho * 0.5f;

    /* Os 8 vértices do cubo (Z+ aponta para a frente, Y+ para cima, X+ para a direita) */
    const Vetor3 posições[8] = {
        { -m, -m,  m }, /* 0: Frente - Inferior - Esquerda */
        {  m, -m,  m }, /* 1: Frente - Inferior - Direita  */
        {  m,  m,  m }, /* 2: Frente - Superior - Direita  */
        { -m,  m,  m }, /* 3: Frente - Superior - Esquerda */
        { -m, -m, -m }, /* 4: Trás   - Inferior - Esquerda */
        {  m, -m, -m }, /* 5: Trás   - Inferior - Direita  */
        {  m,  m, -m }, /* 6: Trás   - Superior - Direita  */
        { -m,  m, -m }  /* 7: Trás   - Superior - Esquerda */
    };

    for (uint32_t i = 0; i < 8; ++i) {
        Vértice v = {
            .posição = posições[i],
            .normal = { 0.0f, 0.0f, 0.0f },
            .uv = { 0.0f, 0.0f },
            .selecionado = false
        };
        if (!malha_adicionar_vértice(malha, v, nullptr)) {
            return;
        }
    }

    /* 12 triângulos em sentido anti-horário (CCW) vistos de fora */
    const uint32_t faces[12][3] = {
        /* Frente (+Z) */
        { 0, 1, 2 }, { 0, 2, 3 },
        /* Direita (+X) */
        { 1, 5, 6 }, { 1, 6, 2 },
        /* Trás (-Z) */
        { 5, 4, 7 }, { 5, 7, 6 },
        /* Esquerda (-X) */
        { 4, 0, 3 }, { 4, 3, 7 },
        /* Topo (+Y) */
        { 3, 2, 6 }, { 3, 6, 7 },
        /* Base (-Y) */
        { 4, 5, 1 }, { 4, 1, 0 }
    };

    const Cor_RGBA cor_padrão = { .r = 180, .g = 180, .b = 190, .a = 255 };

    for (uint32_t i = 0; i < 12; ++i) {
        Triângulo tri = {
            .índices = { faces[i][0], faces[i][1], faces[i][2] },
            .normal_face = { 0.0f, 0.0f, 0.0f },
            .cor = cor_padrão,
            .selecionado = false
        };
        if (!malha_adicionar_triângulo(malha, tri)) {
            return;
        }
    }

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
}

void malha_criar_cilindro(Malha *malha, float raio, float altura, uint32_t segmentos) {
    if (!malha || segmentos < 3) return;

    malha->contagem_vértices = 0;
    malha->contagem_triângulos = 0;
    malha->contagem_arestas = 0;

    float meia_altura = altura * 0.5f;
    Cor_RGBA cor = { .r = 185, .g = 190, .b = 200, .a = 255 };

    uint32_t centro_topo = 0, centro_base = 0;
    malha_adicionar_vértice(malha, (Vértice){ .posição = { 0.0f,  meia_altura, 0.0f } }, &centro_topo);
    malha_adicionar_vértice(malha, (Vértice){ .posição = { 0.0f, -meia_altura, 0.0f } }, &centro_base);

    uint32_t início_anel = (uint32_t)malha->contagem_vértices;

    for (uint32_t i = 0; i < segmentos; ++i) {
        float ângulo = (2.0f * (float)PI * (float)i) / (float)segmentos;
        float x = raio * matemática_cosseno(ângulo);
        float z = raio * matemática_seno(ângulo);

        uint32_t v_topo = 0, v_base = 0;
        malha_adicionar_vértice(malha, (Vértice){ .posição = { x,  meia_altura, z } }, &v_topo);
        malha_adicionar_vértice(malha, (Vértice){ .posição = { x, -meia_altura, z } }, &v_base);
    }

    for (uint32_t i = 0; i < segmentos; ++i) {
        uint32_t próx = (i + 1) % segmentos;

        uint32_t t0 = início_anel + i * 2;
        uint32_t b0 = início_anel + i * 2 + 1;
        uint32_t t1 = início_anel + próx * 2;
        uint32_t b1 = início_anel + próx * 2 + 1;

        /* Tampa superior e base inferior */
        malha_adicionar_triângulo(malha, (Triângulo){ .índices = { centro_topo, t1, t0 }, .cor = cor });
        malha_adicionar_triângulo(malha, (Triângulo){ .índices = { centro_base, b0, b1 }, .cor = cor });

        /* Parede lateral (2 triângulos) */
        malha_adicionar_triângulo(malha, (Triângulo){ .índices = { t0, t1, b1 }, .cor = cor });
        malha_adicionar_triângulo(malha, (Triângulo){ .índices = { t0, b1, b0 }, .cor = cor });
    }

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
}

void malha_criar_esfera_uv(Malha *malha, float raio, uint32_t fatias, uint32_t anéis) {
    if (!malha || fatias < 3 || anéis < 2) return;

    malha->contagem_vértices = 0;
    malha->contagem_triângulos = 0;
    malha->contagem_arestas = 0;

    Cor_RGBA cor = { .r = 185, .g = 190, .b = 200, .a = 255 };

    uint32_t polo_norte = 0, polo_sul = 0;
    malha_adicionar_vértice(malha, (Vértice){ .posição = { 0.0f,  raio, 0.0f } }, &polo_norte);

    uint32_t início_anéis = (uint32_t)malha->contagem_vértices;

    for (uint32_t a = 1; a < anéis; ++a) {
        float phi = ((float)PI * (float)a) / (float)anéis;
        float y = raio * matemática_cosseno(phi);
        float r_anel = raio * matemática_seno(phi);

        for (uint32_t f = 0; f < fatias; ++f) {
            float theta = (2.0f * (float)PI * (float)f) / (float)fatias;
            float x = r_anel * matemática_cosseno(theta);
            float z = r_anel * matemática_seno(theta);

            uint32_t idx = 0;
            malha_adicionar_vértice(malha, (Vértice){ .posição = { x, y, z } }, &idx);
        }
    }

    malha_adicionar_vértice(malha, (Vértice){ .posição = { 0.0f, -raio, 0.0f } }, &polo_sul);

    /* Calota superior */
    for (uint32_t f = 0; f < fatias; ++f) {
        uint32_t próx_f = (f + 1) % fatias;
        uint32_t v0 = início_anéis + f;
        uint32_t v1 = início_anéis + próx_f;
        malha_adicionar_triângulo(malha, (Triângulo){ .índices = { polo_norte, v1, v0 }, .cor = cor });
    }

    /* Faixas intermédias */
    for (uint32_t a = 0; a + 2 < anéis; ++a) {
        uint32_t linha_atual = início_anéis + a * fatias;
        uint32_t linha_próx  = início_anéis + (a + 1) * fatias;

        for (uint32_t f = 0; f < fatias; ++f) {
            uint32_t próx_f = (f + 1) % fatias;
            uint32_t v00 = linha_atual + f;
            uint32_t v01 = linha_atual + próx_f;
            uint32_t v10 = linha_próx + f;
            uint32_t v11 = linha_próx + próx_f;

            malha_adicionar_triângulo(malha, (Triângulo){ .índices = { v00, v01, v11 }, .cor = cor });
            malha_adicionar_triângulo(malha, (Triângulo){ .índices = { v00, v11, v10 }, .cor = cor });
        }
    }

    /* Calota inferior */
    uint32_t último_anel = início_anéis + (anéis - 2) * fatias;
    for (uint32_t f = 0; f < fatias; ++f) {
        uint32_t próx_f = (f + 1) % fatias;
        uint32_t v0 = último_anel + f;
        uint32_t v1 = último_anel + próx_f;
        malha_adicionar_triângulo(malha, (Triângulo){ .índices = { polo_sul, v0, v1 }, .cor = cor });
    }

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
}

static bool *malha_obter_máscara_vértices_selecionados(Malha *malha) {
    if (malha->contagem_vértices == 0) {
        return nullptr;
    }

    if (malha->capacidade_máscara < malha->contagem_vértices) {
        bool *novo_bloco = realloc(malha->máscara_trabalho, malha->contagem_vértices * sizeof(bool));
        if (!novo_bloco) {
            return nullptr;
        }
        malha->máscara_trabalho = novo_bloco;
        malha->capacidade_máscara = malha->contagem_vértices;
    }

    bool *marcados = malha->máscara_trabalho;
    memória_zerar(marcados, malha->contagem_vértices * sizeof(bool));

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (malha->vértices[i].selecionado) {
            marcados[i] = true;
        }
    }

    for (size_t i = 0; i < malha->contagem_arestas; ++i) {
        if (malha->arestas[i].selecionada) {
            marcados[malha->arestas[i].v0] = true;
            marcados[malha->arestas[i].v1] = true;
        }
    }

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        if (malha->triângulos[i].selecionado) {
            marcados[malha->triângulos[i].índices[0]] = true;
            marcados[malha->triângulos[i].índices[1]] = true;
            marcados[malha->triângulos[i].índices[2]] = true;
        }
    }

    return marcados;
}

void malha_mover_seleção(Malha *malha, Vetor3 deslocamento, Configuração_Espelho espelho) {
    bool *marcados = malha_obter_máscara_vértices_selecionados(malha);
    if (!marcados) {
        return;
    }

    bool houve_alteração = false;
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (marcados[i]) {
            Vetor3 pos_ant = malha->vértices[i].posição;
            Vetor3 pos_nov = vetor3_somar(pos_ant, deslocamento);
            malha->vértices[i].posição = aplicar_recorte_espelho(pos_ant, pos_nov, espelho);
            houve_alteração = true;
        }
    }

    if (houve_alteração) {
        malha_recalcular_normais(malha);
    }
}

void malha_rodar_seleção(Malha *malha, Vetor3 pivô, Eixo_Gizmo eixo, float ângulo_rad) {
    bool *marcados = malha_obter_máscara_vértices_selecionados(malha);
    if (!marcados) {
        return;
    }

    Matriz4 rot = matriz4_identidade();
    if (eixo == EIXO_X)      rot = matriz4_rotação_x(ângulo_rad);
    else if (eixo == EIXO_Y) rot = matriz4_rotação_y(ângulo_rad);
    else if (eixo == EIXO_Z) rot = matriz4_rotação_z(ângulo_rad);

    bool houve_alteração = false;
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (marcados[i]) {
            Vetor3 rel = vetor3_subtrair(malha->vértices[i].posição, pivô);
            Vetor4 res = matriz4_multiplicar_vetor4(rot, (Vetor4){ rel.x, rel.y, rel.z, 1.0f });
            malha->vértices[i].posição = vetor3_somar(pivô, (Vetor3){ res.x, res.y, res.z });
            houve_alteração = true;
        }
    }

    if (houve_alteração) {
        malha_recalcular_normais(malha);
    }
}

void malha_escalar_seleção(Malha *malha, Vetor3 pivô, Eixo_Gizmo eixo, float fator, Configuração_Espelho espelho) {
    bool *marcados = malha_obter_máscara_vértices_selecionados(malha);
    if (!marcados) {
        return;
    }

    Vetor3 escala = {
        .x = (eixo == EIXO_X) ? fator : 1.0f,
        .y = (eixo == EIXO_Y) ? fator : 1.0f,
        .z = (eixo == EIXO_Z) ? fator : 1.0f
    };
    Matriz4 mat_escala = matriz4_escala(escala);

    bool houve_alteração = false;
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (marcados[i]) {
            Vetor3 pos_ant = malha->vértices[i].posição;
            Vetor3 rel = vetor3_subtrair(pos_ant, pivô);
            Vetor4 res = matriz4_multiplicar_vetor4(mat_escala, (Vetor4){ rel.x, rel.y, rel.z, 1.0f });
            Vetor3 pos_nov = vetor3_somar(pivô, (Vetor3){ res.x, res.y, res.z });
            malha->vértices[i].posição = aplicar_recorte_espelho(pos_ant, pos_nov, espelho);
            houve_alteração = true;
        }
    }

    if (houve_alteração) {
        malha_recalcular_normais(malha);
    }
}

static void marcar_triângulos_para_apagar(const Malha *malha, Modo_Edição modo, bool *triângulos_a_apagar) {
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const Triângulo *tri = &malha->triângulos[i];
        uint32_t i0 = tri->índices[0];
        uint32_t i1 = tri->índices[1];
        uint32_t i2 = tri->índices[2];

        if (modo == MODO_FACE) {
            if (tri->selecionado) {
                triângulos_a_apagar[i] = true;
            }
        } else if (modo == MODO_VÉRTICE) {
            if (malha->vértices[i0].selecionado ||
                malha->vértices[i1].selecionado ||
                malha->vértices[i2].selecionado) {
                triângulos_a_apagar[i] = true;
            }
        } else if (modo == MODO_ARESTA) {
            for (size_t a = 0; a < malha->contagem_arestas; ++a) {
                if (!malha->arestas[a].selecionada) continue;
                uint32_t v0 = malha->arestas[a].v0;
                uint32_t v1 = malha->arestas[a].v1;

                bool tem_v0 = (i0 == v0 || i1 == v0 || i2 == v0);
                bool tem_v1 = (i0 == v1 || i1 == v1 || i2 == v1);
                if (tem_v0 && tem_v1) {
                    triângulos_a_apagar[i] = true;
                    break;
                }
            }
        }
    }
}

bool malha_apagar_seleção(Malha *malha, Modo_Edição modo) {
    if (!malha || malha->contagem_triângulos == 0) {
        return false;
    }

    bool *triângulos_a_apagar = calloc(malha->contagem_triângulos, sizeof(bool));
    if (!triângulos_a_apagar) {
        return false;
    }

    marcar_triângulos_para_apagar(malha, modo, triângulos_a_apagar);

    /* 1. Compactar os triângulos sobreviventes */
    size_t nova_contagem_t = 0;
    bool houve_remoção = false;

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        if (triângulos_a_apagar[i]) {
            houve_remoção = true;
            continue;
        }
        malha->triângulos[nova_contagem_t++] = malha->triângulos[i];
    }

    free(triângulos_a_apagar);

    if (!houve_remoção) {
        return false;
    }

    malha->contagem_triângulos = nova_contagem_t;

    /* 2. Identificar vértices que ainda pertencem a pelo menos um triângulo */
    bool *vértices_em_uso = calloc(malha->contagem_vértices, sizeof(bool));
    uint32_t *mapa_vértices = malloc(malha->contagem_vértices * sizeof(uint32_t));
    if (!vértices_em_uso || !mapa_vértices) {
        free(vértices_em_uso);
        free(mapa_vértices);
        malha_reconstruir_arestas(malha);
        malha_recalcular_normais(malha);
        return true;
    }

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        vértices_em_uso[malha->triângulos[i].índices[0]] = true;
        vértices_em_uso[malha->triângulos[i].índices[1]] = true;
        vértices_em_uso[malha->triângulos[i].índices[2]] = true;
    }

    /* 3. Compactar vértices em uso e construir tabela de remapeamento */
    size_t nova_contagem_v = 0;
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (vértices_em_uso[i]) {
            mapa_vértices[i] = (uint32_t)nova_contagem_v;
            malha->vértices[nova_contagem_v] = malha->vértices[i];
            malha->vértices[nova_contagem_v].selecionado = false;
            ++nova_contagem_v;
        }
    }

    malha->contagem_vértices = nova_contagem_v;

    /* 4. Atualizar índices dos triângulos */
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        malha->triângulos[i].índices[0] = mapa_vértices[malha->triângulos[i].índices[0]];
        malha->triângulos[i].índices[1] = mapa_vértices[malha->triângulos[i].índices[1]];
        malha->triângulos[i].índices[2] = mapa_vértices[malha->triângulos[i].índices[2]];
        malha->triângulos[i].selecionado = false;
    }

    free(vértices_em_uso);
    free(mapa_vértices);

    /* 5. Reconstruir topologia limpa */
    malha_reconstruir_arestas(malha);
    malha_recalcular_normais(malha);

    return true;
}

static size_t dispersão_célula_3d(int32_t cx, int32_t cy, int32_t cz, size_t máscara) {
    uint64_t h = (uint64_t)(uint32_t)cx * 73856093ULL;
    h ^= (uint64_t)(uint32_t)cy * 19349663ULL;
    h ^= (uint64_t)(uint32_t)cz * 83492791ULL;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    return (size_t)h & máscara;
}

static size_t procurar_vértice_na_grelha(
    const Malha *malha,
    const uint32_t *cabeças_célula,
    const uint32_t *próximo_vértice,
    size_t máscara_tabela,
    Vetor3 pos,
    float inv_célula,
    float dist_quadrada_máx,
    bool apenas_selecionados
) {
    int32_t cx = matemática_chão(pos.x * inv_célula);
    int32_t cy = matemática_chão(pos.y * inv_célula);
    int32_t cz = matemática_chão(pos.z * inv_célula);

    for (int32_t dx = -1; dx <= 1; ++dx) {
        for (int32_t dy = -1; dy <= 1; ++dy) {
            for (int32_t dz = -1; dz <= 1; ++dz) {
                size_t balde = dispersão_célula_3d(cx + dx, cy + dy, cz + dz, máscara_tabela);
                for (uint32_t j = cabeças_célula[balde]; j != UINT32_MAX; j = próximo_vértice[j]) {
                    Vértice v_destino = malha->vértices[j];
                    if (apenas_selecionados && !v_destino.selecionado) {
                        continue;
                    }
                    Vetor3 dif = vetor3_subtrair(pos, v_destino.posição);
                    if (vetor3_produto_escalar(dif, dif) <= dist_quadrada_máx) {
                        return (size_t)j;
                    }
                }
            }
        }
    }
    return SIZE_MAX;
}

static size_t mapear_vértices_grelha(
    Malha *malha,
    size_t *mapa_índices,
    float distância_máxima,
    bool apenas_selecionados,
    size_t *vértices_fundidos_saída
) {
    size_t total_v = malha->contagem_vértices;
    size_t capacidade_tabela = 64;
    while (capacidade_tabela < total_v * 2) {
        capacidade_tabela *= 2;
    }

    uint32_t *cabeças_célula = malloc(capacidade_tabela * sizeof(uint32_t));
    uint32_t *próximo_vértice = malloc(total_v * sizeof(uint32_t));
    if (!cabeças_célula || !próximo_vértice) {
        free(cabeças_célula);
        free(próximo_vértice);
        return 0;
    }

    for (size_t i = 0; i < capacidade_tabela; ++i) {
        cabeças_célula[i] = UINT32_MAX;
    }

    float célula = distância_máxima > ÉPSILON ? distância_máxima : ÉPSILON;
    float inv_célula = 1.0f / célula;
    float dist_quadrada_máx = distância_máxima * distância_máxima;
    size_t máscara_tabela = capacidade_tabela - 1;

    size_t nova_contagem_v = 0;
    size_t fundidos = 0;

    for (size_t i = 0; i < total_v; ++i) {
        Vértice v_atual = malha->vértices[i];
        size_t j = SIZE_MAX;

        if (!apenas_selecionados || v_atual.selecionado) {
            j = procurar_vértice_na_grelha(
                malha, cabeças_célula, próximo_vértice, máscara_tabela,
                v_atual.posição, inv_célula, dist_quadrada_máx, apenas_selecionados
            );
        }

        if (j != SIZE_MAX) {
            mapa_índices[i] = j;
            if (v_atual.selecionado) {
                malha->vértices[j].selecionado = true;
            }
            ++fundidos;
        } else {
            uint32_t novo_idx = (uint32_t)nova_contagem_v++;
            mapa_índices[i] = novo_idx;
            malha->vértices[novo_idx] = v_atual;

            int32_t cx = matemática_chão(v_atual.posição.x * inv_célula);
            int32_t cy = matemática_chão(v_atual.posição.y * inv_célula);
            int32_t cz = matemática_chão(v_atual.posição.z * inv_célula);
            size_t balde = dispersão_célula_3d(cx, cy, cz, máscara_tabela);

            próximo_vértice[novo_idx] = cabeças_célula[balde];
            cabeças_célula[balde] = novo_idx;
        }
    }

    free(cabeças_célula);
    free(próximo_vértice);
    *vértices_fundidos_saída = fundidos;
    return nova_contagem_v;
}

size_t malha_fundir_vértices_próximos(Malha *malha, float distância_máxima, bool apenas_selecionados) {
    if (!malha || malha->contagem_vértices < 2) {
        return 0;
    }

    size_t *mapa_índices = malloc(malha->contagem_vértices * sizeof(size_t));
    if (!mapa_índices) {
        return 0;
    }

    size_t vértices_fundidos = 0;
    size_t nova_contagem_v = mapear_vértices_grelha(
        malha, mapa_índices, distância_máxima, apenas_selecionados, &vértices_fundidos
    );

    if (vértices_fundidos == 0 || nova_contagem_v == 0) {
        free(mapa_índices);
        return 0;
    }

    malha->contagem_vértices = nova_contagem_v;

    size_t nova_contagem_t = 0;
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        Triângulo tri = malha->triângulos[i];
        uint32_t i0 = (uint32_t)mapa_índices[tri.índices[0]];
        uint32_t i1 = (uint32_t)mapa_índices[tri.índices[1]];
        uint32_t i2 = (uint32_t)mapa_índices[tri.índices[2]];

        if (i0 == i1 || i1 == i2 || i2 == i0) {
            continue;
        }

        tri.índices[0] = i0;
        tri.índices[1] = i1;
        tri.índices[2] = i2;
        malha->triângulos[nova_contagem_t++] = tri;
    }

    malha->contagem_triângulos = nova_contagem_t;
    free(mapa_índices);

    malha_reconstruir_arestas(malha);
    malha_recalcular_normais(malha);

    return vértices_fundidos;
}

static bool criar_vértices_inseridos(
    Malha *malha,
    size_t contagem_tri_inicial,
    size_t contagem_vért_inicial,
    Vetor3 centroide,
    float fator_inserção,
    uint32_t *mapa_vértices
) {
    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (!malha->triângulos[i].selecionado) {
            continue;
        }

        for (int k = 0; k < 3; ++k) {
            uint32_t idx_antigo = malha->triângulos[i].índices[k];
            if (idx_antigo >= contagem_vért_inicial || mapa_vértices[idx_antigo] != UINT32_MAX) {
                continue;
            }

            Vértice novo_v = malha->vértices[idx_antigo];
            Vetor3 direção_centro = vetor3_subtrair(centroide, novo_v.posição);
            novo_v.posição = vetor3_somar(novo_v.posição, vetor3_escalar(direção_centro, fator_inserção));
            novo_v.selecionado = true;

            uint32_t idx_novo = 0;
            if (!malha_adicionar_vértice(malha, novo_v, &idx_novo)) {
                return false;
            }
            mapa_vértices[idx_antigo] = idx_novo;
        }
    }
    return true;
}

static uint64_t *tabela_arestas_dir_criar(size_t estimativa_arestas, size_t *máscara_saída) {
    size_t capacidade = 64;
    size_t mínimo_slots = estimativa_arestas * 2 + 8;
    while (capacidade < mínimo_slots) {
        if (ckd_mul(&capacidade, capacidade, 2)) {
            return nullptr;
        }
    }

    uint64_t *tabela = calloc(capacidade, sizeof(uint64_t));
    if (!tabela) {
        return nullptr;
    }

    *máscara_saída = capacidade - 1;
    return tabela;
}

static void tabela_arestas_dir_inserir(uint64_t *tabela, size_t máscara, uint32_t origem, uint32_t destino) {
    if (!tabela || origem == destino) {
        return;
    }

    uint64_t chave = ((uint64_t)origem << 32) | (uint64_t)destino;
    if (chave == 0) {
        chave = UINT64_MAX;
    }

    size_t idx = (size_t)dispersão_aresta_64(origem, destino) & máscara;
    while (tabela[idx] != 0) {
        if (tabela[idx] == chave) {
            return;
        }
        idx = (idx + 1) & máscara;
    }
    tabela[idx] = chave;
}

static bool tabela_arestas_dir_contém(const uint64_t *tabela, size_t máscara, uint32_t origem, uint32_t destino) {
    if (!tabela || origem == destino) {
        return false;
    }

    uint64_t chave = ((uint64_t)origem << 32) | (uint64_t)destino;
    if (chave == 0) {
        chave = UINT64_MAX;
    }

    size_t idx = (size_t)dispersão_aresta_64(origem, destino) & máscara;
    while (tabela[idx] != 0) {
        if (tabela[idx] == chave) {
            return true;
        }
        idx = (idx + 1) & máscara;
    }
    return false;
}

static void construir_paredes_fronteira_seleção(
    Malha *malha,
    size_t contagem_tri_inicial,
    const uint32_t *mapa_vértices,
    const uint64_t *tabela_sel,
    size_t máscara_tabela
) {
    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (!malha->triângulos[i].selecionado) {
            continue;
        }

        const uint32_t v[3] = {
            malha->triângulos[i].índices[0],
            malha->triângulos[i].índices[1],
            malha->triângulos[i].índices[2]
        };
        Cor_RGBA cor_parede = malha->triângulos[i].cor;

        for (int aresta = 0; aresta < 3; ++aresta) {
            uint32_t a0 = v[aresta];
            uint32_t a1 = v[(aresta + 1) % 3];

            if (!tabela_arestas_dir_contém(tabela_sel, máscara_tabela, a1, a0)) {
                uint32_t b0 = mapa_vértices[a0];
                uint32_t b1 = mapa_vértices[a1];

                malha_adicionar_triângulo(malha, (Triângulo){
                    .índices = { a0, a1, b1 },
                    .cor = cor_parede,
                    .selecionado = false
                });
                malha_adicionar_triângulo(malha, (Triângulo){
                    .índices = { a0, b1, b0 },
                    .cor = cor_parede,
                    .selecionado = false
                });
            }
        }
    }
}

bool malha_inserir_faces_selecionadas(Malha *malha, float fator_inserção) {
    if (!malha || malha->contagem_triângulos == 0) {
        return false;
    }

    float fator = matemática_limitar(fator_inserção, 0.01f, 0.99f);
    size_t contagem_tri_inicial = malha->contagem_triângulos;
    size_t contagem_vért_inicial = malha->contagem_vértices;

    bool *marcados = malha_obter_máscara_vértices_selecionados(malha);
    if (!marcados) {
        return false;
    }

    memória_zerar(marcados, contagem_vért_inicial * sizeof(bool));
    Vetor3 soma = { 0.0f, 0.0f, 0.0f };
    size_t total_vértices_sel = 0;
    size_t total_faces_sel = 0;

    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (!malha->triângulos[i].selecionado) continue;
        total_faces_sel++;
        for (int k = 0; k < 3; ++k) {
            uint32_t idx = malha->triângulos[i].índices[k];
            if (!marcados[idx]) {
                marcados[idx] = true;
                soma = vetor3_somar(soma, malha->vértices[idx].posição);
                total_vértices_sel++;
            }
        }
    }

    if (total_vértices_sel == 0) {
        return false;
    }

    size_t máscara_tabela = 0;
    uint64_t *tabela_sel = tabela_arestas_dir_criar(total_faces_sel * 3, &máscara_tabela);
    uint32_t *mapa_vértices = malloc(contagem_vért_inicial * sizeof(uint32_t));
    if (!tabela_sel || !mapa_vértices) {
        free(tabela_sel);
        free(mapa_vértices);
        return false;
    }

    for (size_t i = 0; i < contagem_vért_inicial; ++i) {
        mapa_vértices[i] = UINT32_MAX;
    }
    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (!malha->triângulos[i].selecionado) continue;
        const uint32_t *u = malha->triângulos[i].índices;
        tabela_arestas_dir_inserir(tabela_sel, máscara_tabela, u[0], u[1]);
        tabela_arestas_dir_inserir(tabela_sel, máscara_tabela, u[1], u[2]);
        tabela_arestas_dir_inserir(tabela_sel, máscara_tabela, u[2], u[0]);
    }

    Vetor3 centroide = vetor3_escalar(soma, 1.0f / (float)total_vértices_sel);
    if (!criar_vértices_inseridos(malha, contagem_tri_inicial, contagem_vért_inicial, centroide, fator, mapa_vértices)) {
        free(tabela_sel);
        free(mapa_vértices);
        return false;
    }

    construir_paredes_fronteira_seleção(malha, contagem_tri_inicial, mapa_vértices, tabela_sel, máscara_tabela);

    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (malha->triângulos[i].selecionado) {
            malha->triângulos[i].índices[0] = mapa_vértices[malha->triângulos[i].índices[0]];
            malha->triângulos[i].índices[1] = mapa_vértices[malha->triângulos[i].índices[1]];
            malha->triângulos[i].índices[2] = mapa_vértices[malha->triângulos[i].índices[2]];
        }
    }

    free(tabela_sel);
    free(mapa_vértices);
    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
    return true;
}

void malha_extrudir_faces_selecionadas(Malha *malha, float distância) {
    if (malha->contagem_triângulos == 0) {
        return;
    }

    size_t contagem_tri_inicial = malha->contagem_triângulos;
    size_t contagem_vért_inicial = malha->contagem_vértices;

    Vetor3 normal_média = { 0.0f, 0.0f, 0.0f };
    size_t total_selecionados = 0;

    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (malha->triângulos[i].selecionado) {
            normal_média = vetor3_somar(normal_média, malha->triângulos[i].normal_face);
            total_selecionados++;
        }
    }

    if (total_selecionados == 0) {
        return;
    }

    size_t máscara_tabela = 0;
    uint64_t *tabela_sel = tabela_arestas_dir_criar(total_selecionados * 3, &máscara_tabela);
    uint32_t *mapa_vértices = malloc(contagem_vért_inicial * sizeof(uint32_t));
    if (!tabela_sel || !mapa_vértices) {
        free(tabela_sel);
        free(mapa_vértices);
        return;
    }

    for (size_t i = 0; i < contagem_vért_inicial; ++i) {
        mapa_vértices[i] = UINT32_MAX;
    }

    Vetor3 deslocamento = vetor3_escalar(vetor3_normalizar(normal_média), distância);

    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (!malha->triângulos[i].selecionado) {
            continue;
        }

        const uint32_t *u = malha->triângulos[i].índices;
        tabela_arestas_dir_inserir(tabela_sel, máscara_tabela, u[0], u[1]);
        tabela_arestas_dir_inserir(tabela_sel, máscara_tabela, u[1], u[2]);
        tabela_arestas_dir_inserir(tabela_sel, máscara_tabela, u[2], u[0]);

        for (int k = 0; k < 3; ++k) {
            uint32_t idx_antigo = u[k];
            if (mapa_vértices[idx_antigo] == UINT32_MAX) {
                Vértice novo_v = malha->vértices[idx_antigo];
                novo_v.posição = vetor3_somar(novo_v.posição, deslocamento);
                novo_v.selecionado = true;

                uint32_t idx_novo = 0;
                if (!malha_adicionar_vértice(malha, novo_v, &idx_novo)) {
                    free(tabela_sel);
                    free(mapa_vértices);
                    return;
                }
                mapa_vértices[idx_antigo] = idx_novo;
            }
        }
    }

    construir_paredes_fronteira_seleção(malha, contagem_tri_inicial, mapa_vértices, tabela_sel, máscara_tabela);

    for (size_t i = 0; i < contagem_tri_inicial; ++i) {
        if (malha->triângulos[i].selecionado) {
            malha->triângulos[i].índices[0] = mapa_vértices[malha->triângulos[i].índices[0]];
            malha->triângulos[i].índices[1] = mapa_vértices[malha->triângulos[i].índices[1]];
            malha->triângulos[i].índices[2] = mapa_vértices[malha->triângulos[i].índices[2]];
        }
    }

    free(tabela_sel);
    free(mapa_vértices);
    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
}

static const char *ignorar_espaços(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
        ++p;
    }
    return p;
}

static bool ler_float_manual(const char **cursor, float *saída) {
    const char *p = ignorar_espaços(*cursor);
    if (*p == '\0') return false;

    float sinal = 1.0f;
    if (*p == '-') {
        sinal = -1.0f;
        ++p;
    } else if (*p == '+') {
        ++p;
    }

    bool tem_dígitos = false;
    double valor = 0.0;

    while (*p >= '0' && *p <= '9') {
        valor = valor * 10.0 + (double)(*p - '0');
        tem_dígitos = true;
        ++p;
    }

    if (*p == '.') {
        ++p;
        double escala = 0.1;
        while (*p >= '0' && *p <= '9') {
            valor += (double)(*p - '0') * escala;
            escala *= 0.1;
            tem_dígitos = true;
            ++p;
        }
    }

    if (!tem_dígitos) return false;

    /* Notação científica opcional (ex.: 1.5e-3) */
    if (*p == 'e' || *p == 'E') {
        ++p;
        int sinal_exp = 1;
        if (*p == '-') {
            sinal_exp = -1;
            ++p;
        } else if (*p == '+') {
            ++p;
        }

        int exp = 0;
        while (*p >= '0' && *p <= '9') {
            exp = exp * 10 + (*p - '0');
            ++p;
        }

        double fator_exp = 1.0;
        for (int i = 0; i < exp; ++i) {
            fator_exp *= 10.0;
        }
        if (sinal_exp < 0) valor /= fator_exp;
        else               valor *= fator_exp;
    }

    *saída = (float)(valor * sinal);
    *cursor = p;
    return true;
}

static bool ler_vértice_e_normal_face_obj(const char **cursor, int32_t *índice_v, int32_t *índice_vn) {
    const char *p = ignorar_espaços(*cursor);
    if (*p == '\0') return false;

    *índice_vn = 0;

    int32_t sinal_v = 1;
    if (*p == '-') { sinal_v = -1; ++p; }
    else if (*p == '+') { ++p; }

    if (*p < '0' || *p > '9') return false;

    int32_t valor_v = 0;
    while (*p >= '0' && *p <= '9') {
        valor_v = valor_v * 10 + (*p - '0');
        ++p;
    }
    *índice_v = valor_v * sinal_v;

    if (*p == '/') {
        ++p;
        if (*p == '-' || *p == '+') ++p;
        while (*p >= '0' && *p <= '9') ++p;

        if (*p == '/') {
            ++p;
            int32_t sinal_vn = 1;
            if (*p == '-') { sinal_vn = -1; ++p; }
            else if (*p == '+') { ++p; }

            if (*p >= '0' && *p <= '9') {
                int32_t valor_vn = 0;
                while (*p >= '0' && *p <= '9') {
                    valor_vn = valor_vn * 10 + (*p - '0');
                    ++p;
                }
                *índice_vn = valor_vn * sinal_vn;
            }
        }
    }

    while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
        ++p;
    }

    *cursor = p;
    return true;
}

static bool ler_cor_material_obj(const char *p, Cor_RGBA *cor_saída) {
    p = ignorar_espaços(p);
    const char *prefixo = "cor_";
    for (size_t i = 0; prefixo[i] != '\0'; ++i) {
        if (p[i] != prefixo[i]) return false;
    }
    p += 4;

    uint8_t nibbles[8] = { 0 };
    size_t contagem = 0;
    while (contagem < 8) {
        char c = p[contagem];
        if (c >= '0' && c <= '9') nibbles[contagem] = (uint8_t)(c - '0');
        else if (c >= 'a' && c <= 'f') nibbles[contagem] = (uint8_t)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') nibbles[contagem] = (uint8_t)(c - 'A' + 10);
        else break;
        contagem++;
    }

    if (contagem != 6 && contagem != 8) return false;

    *cor_saída = (Cor_RGBA){
        .r = (uint8_t)((nibbles[0] << 4) | nibbles[1]),
        .g = (uint8_t)((nibbles[2] << 4) | nibbles[3]),
        .b = (uint8_t)((nibbles[4] << 4) | nibbles[5]),
        .a = (contagem == 8) ? (uint8_t)((nibbles[6] << 4) | nibbles[7]) : 255
    };
    return true;
}

static bool processar_face_obj(
    Malha *malha,
    const char *cursor_face,
    const Vetor3 *normais_lidas,
    size_t contagem_normais,
    Cor_RGBA cor_atual,
    bool *tem_normais_importadas
) {
    const char *c = cursor_face;
    uint32_t índices_v[64];
    int32_t índices_vn[64];
    size_t contagem = 0;

    int32_t v_bruto = 0;
    int32_t vn_bruto = 0;
    while (contagem < 64 && ler_vértice_e_normal_face_obj(&c, &v_bruto, &vn_bruto)) {
        int32_t v_final = (v_bruto > 0) ? (v_bruto - 1) : ((int32_t)malha->contagem_vértices + v_bruto);
        if (v_final < 0 || (size_t)v_final >= malha->contagem_vértices) continue;

        int32_t vn_final = -1;
        if (vn_bruto != 0 && contagem_normais > 0) {
            int32_t idx_n = (vn_bruto > 0) ? (vn_bruto - 1) : ((int32_t)contagem_normais + vn_bruto);
            if (idx_n >= 0 && (size_t)idx_n < contagem_normais) {
                vn_final = idx_n;
                *tem_normais_importadas = true;
            }
        }

        índices_v[contagem] = (uint32_t)v_final;
        índices_vn[contagem] = vn_final;
        contagem++;
    }

    for (size_t i = 0; i < contagem; ++i) {
        if (índices_vn[i] >= 0) {
            malha->vértices[índices_v[i]].normal = vetor3_somar(
                malha->vértices[índices_v[i]].normal,
                normais_lidas[índices_vn[i]]
            );
        }
    }

    for (size_t i = 1; i + 1 < contagem; ++i) {
        uint32_t i0 = índices_v[0], i1 = índices_v[i], i2 = índices_v[i + 1];
        Vetor3 aresta1 = vetor3_subtrair(malha->vértices[i1].posição, malha->vértices[i0].posição);
        Vetor3 aresta2 = vetor3_subtrair(malha->vértices[i2].posição, malha->vértices[i0].posição);
        Triângulo tri = {
            .índices = { i0, i1, i2 },
            .normal_face = vetor3_normalizar(vetor3_produto_vetorial(aresta1, aresta2)),
            .cor = cor_atual,
            .selecionado = false
        };
        malha_adicionar_triângulo(malha, tri);
    }

    return contagem >= 3;
}

bool malha_importar_obj(Malha *malha, const char *caminho) {
    if (!malha || !caminho) return false;

    FILE *ficheiro = fopen(caminho, "r");
    if (!ficheiro) return false;

    Malha nova_malha = { 0 };
    malha_inicializar(&nova_malha);

    Vetor3 *normais_lidas = nullptr;
    size_t contagem_normais = 0;
    size_t capacidade_normais = 0;
    bool tem_normais_importadas = false;

    Cor_RGBA cor_atual = { .r = 185, .g = 190, .b = 200, .a = 255 };
    char linha[1024];

    while (fgets(linha, sizeof(linha), ficheiro)) {
        const char *p = ignorar_espaços(linha);
        if (*p == '\0' || *p == '#') continue;

        if (p[0] == 'v' && (p[1] == ' ' || p[1] == '\t')) {
            const char *c = p + 2;
            float x = 0.0f, y = 0.0f, z = 0.0f;
            if (ler_float_manual(&c, &x) && ler_float_manual(&c, &y) && ler_float_manual(&c, &z)) {
                malha_adicionar_vértice(&nova_malha, (Vértice){ .posição = { x, y, z } }, nullptr);
            }
        } else if (p[0] == 'v' && p[1] == 'n' && (p[2] == ' ' || p[2] == '\t')) {
            const char *c = p + 3;
            float nx = 0.0f, ny = 0.0f, nz = 0.0f;
            if (ler_float_manual(&c, &nx) && ler_float_manual(&c, &ny) && ler_float_manual(&c, &nz)) {
                if (contagem_normais >= capacidade_normais) {
                    size_t nova_cap = capacidade_normais == 0 ? 64 : capacidade_normais * 2;
                    Vetor3 *bloco = realloc(normais_lidas, nova_cap * sizeof(Vetor3));
                    if (bloco) {
                        normais_lidas = bloco;
                        capacidade_normais = nova_cap;
                    }
                }
                if (contagem_normais < capacidade_normais) {
                    normais_lidas[contagem_normais++] = vetor3_normalizar((Vetor3){ nx, ny, nz });
                }
            }
        } else if (p[0] == 'u' && p[1] == 's' && p[2] == 'e' && p[3] == 'm' &&
                   p[4] == 't' && p[5] == 'l' && (p[6] == ' ' || p[6] == '\t')) {
            ler_cor_material_obj(p + 7, &cor_atual);
        } else if (p[0] == 'f' && (p[1] == ' ' || p[1] == '\t')) {
            processar_face_obj(&nova_malha, p + 2, normais_lidas, contagem_normais, cor_atual, &tem_normais_importadas);
        }
    }

    fclose(ficheiro);
    free(normais_lidas);

    if (nova_malha.contagem_vértices == 0 || nova_malha.contagem_triângulos == 0) {
        malha_libertar(&nova_malha);
        return false;
    }

    malha_libertar(malha);
    *malha = nova_malha;

    if (tem_normais_importadas) {
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            malha->vértices[i].normal = vetor3_normalizar(malha->vértices[i].normal);
        }
        malha->bvh_suja = true;
    } else {
        malha_recalcular_normais(malha);
    }

    malha_reconstruir_arestas(malha);
    return true;
}

bool malha_exportar_obj(const Malha *malha, const char *caminho_ficheiro) {
    if (!malha || !caminho_ficheiro) {
        return false;
    }

    FILE *ficheiro = fopen(caminho_ficheiro, "w");
    if (!ficheiro) {
        return false;
    }

    fprintf(ficheiro, "# Exportado pelo Modelador\n");
    fprintf(ficheiro, "o Objeto_Modelado\n\n");

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        Vetor3 p = malha->vértices[i].posição;
        fprintf(ficheiro, "v %.6f %.6f %.6f\n", (double)p.x, (double)p.y, (double)p.z);
    }

    fprintf(ficheiro, "\n");

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        Vetor3 n = malha->vértices[i].normal;
        fprintf(ficheiro, "vn %.6f %.6f %.6f\n", (double)n.x, (double)n.y, (double)n.z);
    }

    fprintf(ficheiro, "\n");

    uint32_t última_cor = 0;
    bool tem_cor_ativa = false;

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        Cor_RGBA cor = malha->triângulos[i].cor;
        if (!tem_cor_ativa || cor.valor != última_cor) {
            fprintf(ficheiro, "usemtl cor_%02X%02X%02X%02X\n", cor.r, cor.g, cor.b, cor.a);
            última_cor = cor.valor;
            tem_cor_ativa = true;
        }

        uint32_t i0 = malha->triângulos[i].índices[0] + 1;
        uint32_t i1 = malha->triângulos[i].índices[1] + 1;
        uint32_t i2 = malha->triângulos[i].índices[2] + 1;
        fprintf(ficheiro, "f %u//%u %u//%u %u//%u\n", i0, i0, i1, i1, i2, i2);
    }

    fclose(ficheiro);
    return true;
}

bool malha_aplicar_espelho(Malha *malha, Configuração_Espelho espelho) {
    if (!malha || !espelho.ativo || malha->contagem_vértices == 0) {
        return false;
    }

    size_t n_vértices_orig = malha->contagem_vértices;
    size_t n_triângulos_orig = malha->contagem_triângulos;

    uint32_t *mapa_espelho = malloc(n_vértices_orig * sizeof(uint32_t));
    if (!mapa_espelho) {
        return false;
    }

    float limiar_plano = espelho.recorte_central ? espelho.tolerância_fusão : ÉPSILON;

    for (size_t i = 0; i < n_vértices_orig; ++i) {
        Vértice v = malha->vértices[i];
        float coord_eixo = vetor3_obter_eixo(v.posição, espelho.eixo);

        if (matemática_absoluto(coord_eixo) <= limiar_plano) {
            if (espelho.recorte_central) {
                malha->vértices[i].posição = vetor3_definir_eixo(v.posição, espelho.eixo, 0.0f);
            }
            mapa_espelho[i] = (uint32_t)i;
            continue;
        }

        v.posição = vetor3_espelhar(v.posição, espelho.eixo);
        v.normal = vetor3_espelhar(v.normal, espelho.eixo);
        v.selecionado = false;

        uint32_t novo_índice = 0;
        if (!malha_adicionar_vértice(malha, v, &novo_índice)) {
            free(mapa_espelho);
            return false;
        }
        mapa_espelho[i] = novo_índice;
    }

    for (size_t i = 0; i < n_triângulos_orig; ++i) {
        Triângulo orig = malha->triângulos[i];
        uint32_t i0 = mapa_espelho[orig.índices[0]];
        uint32_t i1 = mapa_espelho[orig.índices[2]];
        uint32_t i2 = mapa_espelho[orig.índices[1]];

        if (i0 == i1 || i1 == i2 || i2 == i0) {
            continue;
        }

        Triângulo esp = {
            .índices = { i0, i1, i2 },
            .cor = orig.cor,
            .selecionado = false
        };
        if (!malha_adicionar_triângulo(malha, esp)) {
            free(mapa_espelho);
            return false;
        }
    }

    free(mapa_espelho);

    if (espelho.recorte_central) {
        malha_fundir_vértices_próximos(malha, espelho.tolerância_fusão, false);
    } else {
        malha_recalcular_normais(malha);
        malha_reconstruir_arestas(malha);
    }

    return true;
}

static uint32_t obter_ou_criar_vértice_médio(
    Malha *malha,
    uint32_t v0,
    uint32_t v1,
    Aresta_Dividida *registo,
    size_t *contagem_registo
) {
    /* Ordenar índices para que (A, B) e (B, A) sejam tratados como a mesma aresta */
    uint32_t mín_v = v0 < v1 ? v0 : v1;
    uint32_t máx_v = v0 > v1 ? v0 : v1;

    for (size_t i = 0; i < *contagem_registo; ++i) {
        if (registo[i].v0 == mín_v && registo[i].v1 == máx_v) {
            return registo[i].índice_médio;
        }
    }

    Vetor3 p0 = malha->vértices[mín_v].posição;
    Vetor3 p1 = malha->vértices[máx_v].posição;

    Vértice novo_vértice = {
        .posição = {
            .x = (p0.x + p1.x) * 0.5f,
            .y = (p0.y + p1.y) * 0.5f,
            .z = (p0.z + p1.z) * 0.5f
        },
        .selecionado = malha->vértices[mín_v].selecionado && malha->vértices[máx_v].selecionado
    };

    uint32_t novo_índice = 0;
    if (!malha_adicionar_vértice(malha, novo_vértice, &novo_índice)) {
        return mín_v;
    }

    registo[*contagem_registo] = (Aresta_Dividida){
        .v0 = mín_v,
        .v1 = máx_v,
        .índice_médio = novo_índice
    };
    (*contagem_registo)++;

    return novo_índice;
}

bool malha_subdividir(Malha *malha, bool apenas_selecionados) {
    if (!malha || malha->contagem_triângulos == 0) {
        return false;
    }

    size_t triângulos_a_dividir = 0;
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        if (!apenas_selecionados || malha->triângulos[i].selecionado) {
            triângulos_a_dividir++;
        }
    }

    if (triângulos_a_dividir == 0) {
        return false;
    }

    size_t máximo_arestas = triângulos_a_dividir * 3;
    Aresta_Dividida *registo = malloc(máximo_arestas * sizeof(Aresta_Dividida));
    if (!registo) {
        return false;
    }
    size_t contagem_registo = 0;

    size_t contagem_original = malha->contagem_triângulos;
    Triângulo *triângulos_originais = malloc(contagem_original * sizeof(Triângulo));
    if (!triângulos_originais) {
        free(registo);
        return false;
    }
    for (size_t i = 0; i < contagem_original; ++i) {
        triângulos_originais[i] = malha->triângulos[i];
    }

    malha->contagem_triângulos = 0;

    for (size_t i = 0; i < contagem_original; ++i) {
        Triângulo t = triângulos_originais[i];

        if (apenas_selecionados && !t.selecionado) {
            t.selecionado = false;
            malha_adicionar_triângulo(malha, t);
            continue;
        }

        uint32_t v0 = t.índices[0];
        uint32_t v1 = t.índices[1];
        uint32_t v2 = t.índices[2];

        uint32_t m01 = obter_ou_criar_vértice_médio(malha, v0, v1, registo, &contagem_registo);
        uint32_t m12 = obter_ou_criar_vértice_médio(malha, v1, v2, registo, &contagem_registo);
        uint32_t m20 = obter_ou_criar_vértice_médio(malha, v2, v0, registo, &contagem_registo);

        uint32_t sub_índices[4][3] = {
            { v0,  m01, m20 },
            { m01, v1,  m12 },
            { m20, m12, v2  },
            { m01, m12, m20 }
        };

        for (int k = 0; k < 4; ++k) {
            Triângulo sub_triângulo = {
                .índices = { sub_índices[k][0], sub_índices[k][1], sub_índices[k][2] },
                .cor = t.cor,
                .selecionado = t.selecionado
            };
            malha_adicionar_triângulo(malha, sub_triângulo);
        }
    }

    free(triângulos_originais);
    free(registo);

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);

    return true;
}

static void acumular_topologia_suave(
    const Malha *malha,
    const Aresta_Suave *arestas,
    size_t contagem_arestas,
    Acumulador_Vértice_Suave *acumuladores
) {
    for (size_t i = 0; i < contagem_arestas; ++i) {
        uint32_t v0 = arestas[i].v0;
        uint32_t v1 = arestas[i].v1;
        Vetor3 p0 = malha->vértices[v0].posição;
        Vetor3 p1 = malha->vértices[v1].posição;

        acumuladores[v0].soma_vizinhos = vetor3_somar(acumuladores[v0].soma_vizinhos, p1);
        acumuladores[v0].valência++;

        acumuladores[v1].soma_vizinhos = vetor3_somar(acumuladores[v1].soma_vizinhos, p0);
        acumuladores[v1].valência++;

        if (arestas[i].contagem_faces == 1) {
            acumuladores[v0].soma_fronteira = vetor3_somar(acumuladores[v0].soma_fronteira, p1);
            acumuladores[v0].valência_fronteira++;

            acumuladores[v1].soma_fronteira = vetor3_somar(acumuladores[v1].soma_fronteira, p0);
            acumuladores[v1].valência_fronteira++;
        }
    }
}

static bool criar_vértices_arestas_suaves(
    Malha *malha,
    const Vértice *vértices_originais,
    Aresta_Suave *arestas,
    size_t contagem_arestas
) {
    for (size_t i = 0; i < contagem_arestas; ++i) {
        uint32_t v0 = arestas[i].v0;
        uint32_t v1 = arestas[i].v1;
        Vetor3 p0 = vértices_originais[v0].posição;
        Vetor3 p1 = vértices_originais[v1].posição;
        Vetor3 pos_média;

        if (arestas[i].contagem_faces == 2 && arestas[i].oposto_b != UINT32_MAX) {
            Vetor3 pa = vértices_originais[arestas[i].oposto_a].posição;
            Vetor3 pb = vértices_originais[arestas[i].oposto_b].posição;
            Vetor3 soma_extremos = vetor3_escalar(vetor3_somar(p0, p1), 0.375f);
            Vetor3 soma_opostos = vetor3_escalar(vetor3_somar(pa, pb), 0.125f);
            pos_média = vetor3_somar(soma_extremos, soma_opostos);
        } else {
            pos_média = vetor3_escalar(vetor3_somar(p0, p1), 0.5f);
        }

        Vértice novo_v = {
            .posição = pos_média,
            .selecionado = vértices_originais[v0].selecionado && vértices_originais[v1].selecionado
        };

        if (!malha_adicionar_vértice(malha, novo_v, &arestas[i].índice_médio)) {
            return false;
        }
    }
    return true;
}

static void suavizar_vértices_originais(
    Malha *malha,
    const Vértice *vértices_originais,
    size_t contagem_originais,
    const Acumulador_Vértice_Suave *acumuladores
) {
    for (size_t i = 0; i < contagem_originais; ++i) {
        Vetor3 pos_antiga = vértices_originais[i].posição;
        Acumulador_Vértice_Suave ac = acumuladores[i];

        if (ac.valência == 0) {
            continue;
        }

        if (ac.valência_fronteira >= 2) {
            Vetor3 centro = vetor3_escalar(pos_antiga, 0.75f);
            Vetor3 borda = vetor3_escalar(ac.soma_fronteira, 0.125f);
            malha->vértices[i].posição = vetor3_somar(centro, borda);
            continue;
        }

        float n = (float)ac.valência;
        float beta = (ac.valência == 3) ? (3.0f / 16.0f) : (3.0f / (8.0f * n));
        float peso_próprio = 1.0f - (n * beta);

        Vetor3 termo_próprio = vetor3_escalar(pos_antiga, peso_próprio);
        Vetor3 termo_vizinhos = vetor3_escalar(ac.soma_vizinhos, beta);
        malha->vértices[i].posição = vetor3_somar(termo_próprio, termo_vizinhos);
    }
}

static void reconstruir_triângulos_suaves(
    Malha *malha,
    const Triângulo *triângulos_originais,
    size_t contagem_triângulos,
    const uint32_t (*arestas_por_triângulo)[3],
    const Aresta_Suave *arestas
) {
    malha->contagem_triângulos = 0;

    for (size_t i = 0; i < contagem_triângulos; ++i) {
        Triângulo t = triângulos_originais[i];
        uint32_t v0 = t.índices[0];
        uint32_t v1 = t.índices[1];
        uint32_t v2 = t.índices[2];

        uint32_t m01 = arestas[arestas_por_triângulo[i][0]].índice_médio;
        uint32_t m12 = arestas[arestas_por_triângulo[i][1]].índice_médio;
        uint32_t m20 = arestas[arestas_por_triângulo[i][2]].índice_médio;

        uint32_t sub_índices[4][3] = {
            { v0,  m01, m20 },
            { m01, v1,  m12 },
            { m20, m12, v2  },
            { m01, m12, m20 }
        };

        for (int k = 0; k < 4; ++k) {
            Triângulo sub = {
                .índices = { sub_índices[k][0], sub_índices[k][1], sub_índices[k][2] },
                .cor = t.cor,
                .selecionado = t.selecionado
            };
            malha_adicionar_triângulo(malha, sub);
        }
    }
}

static uint32_t registar_aresta_suave_dispersão(
    Aresta_Suave *arestas,
    size_t *contagem_arestas,
    uint32_t *tabela_slots,
    size_t máscara_tabela,
    uint32_t v0,
    uint32_t v1,
    uint32_t oposto
) {
    uint32_t mín_v = v0 < v1 ? v0 : v1;
    uint32_t máx_v = v0 > v1 ? v0 : v1;
    size_t slot = (size_t)dispersão_aresta_64(mín_v, máx_v) & máscara_tabela;

    while (tabela_slots[slot] != UINT32_MAX) {
        uint32_t idx = tabela_slots[slot];
        if (arestas[idx].v0 == mín_v && arestas[idx].v1 == máx_v) {
            if (arestas[idx].contagem_faces == 1) {
                arestas[idx].oposto_b = oposto;
            }
            arestas[idx].contagem_faces++;
            return idx;
        }
        slot = (slot + 1) & máscara_tabela;
    }

    uint32_t novo_idx = (uint32_t)(*contagem_arestas);
    arestas[novo_idx] = (Aresta_Suave){
        .v0 = mín_v,
        .v1 = máx_v,
        .oposto_a = oposto,
        .oposto_b = UINT32_MAX,
        .índice_médio = UINT32_MAX,
        .contagem_faces = 1
    };
    tabela_slots[slot] = novo_idx;
    (*contagem_arestas)++;
    return novo_idx;
}

static bool mapear_arestas_malha_suave(
    const Triângulo *triângulos_orig,
    size_t n_triângulos,
    Aresta_Suave *arestas,
    size_t *contagem_arestas_saída,
    uint32_t (*arestas_tri)[3]
) {
    size_t capacidade_tabela = 64;
    size_t mínimo_slots = n_triângulos * 6 + 8;
    while (capacidade_tabela < mínimo_slots) {
        if (ckd_mul(&capacidade_tabela, capacidade_tabela, 2)) {
            return false;
        }
    }

    uint32_t *tabela_slots = malloc(capacidade_tabela * sizeof(uint32_t));
    if (!tabela_slots) {
        return false;
    }

    for (size_t i = 0; i < capacidade_tabela; ++i) {
        tabela_slots[i] = UINT32_MAX;
    }

    size_t máscara = capacidade_tabela - 1;
    size_t contagem_arestas = 0;

    for (size_t i = 0; i < n_triângulos; ++i) {
        uint32_t v0 = triângulos_orig[i].índices[0];
        uint32_t v1 = triângulos_orig[i].índices[1];
        uint32_t v2 = triângulos_orig[i].índices[2];

        arestas_tri[i][0] = registar_aresta_suave_dispersão(arestas, &contagem_arestas, tabela_slots, máscara, v0, v1, v2);
        arestas_tri[i][1] = registar_aresta_suave_dispersão(arestas, &contagem_arestas, tabela_slots, máscara, v1, v2, v0);
        arestas_tri[i][2] = registar_aresta_suave_dispersão(arestas, &contagem_arestas, tabela_slots, máscara, v2, v0, v1);
    }

    free(tabela_slots);
    *contagem_arestas_saída = contagem_arestas;
    return true;
}

bool malha_subdividir_suave(Malha *malha) {
    if (!malha || malha->contagem_triângulos == 0 || malha->contagem_vértices == 0) {
        return false;
    }

    size_t n_vértices = malha->contagem_vértices;
    size_t n_triângulos = malha->contagem_triângulos;

    Vértice *vértices_orig = malloc(n_vértices * sizeof(Vértice));
    Triângulo *triângulos_orig = malloc(n_triângulos * sizeof(Triângulo));
    Aresta_Suave *arestas = malloc(n_triângulos * 3 * sizeof(Aresta_Suave));
    uint32_t (*arestas_tri)[3] = malloc(n_triângulos * sizeof(*arestas_tri));
    Acumulador_Vértice_Suave *acumuladores = calloc(n_vértices, sizeof(Acumulador_Vértice_Suave));

    if (!vértices_orig || !triângulos_orig || !arestas || !arestas_tri || !acumuladores) {
        free(vértices_orig); free(triângulos_orig); free(arestas); free(arestas_tri); free(acumuladores);
        return false;
    }

    memória_copiar(vértices_orig, malha->vértices, n_vértices * sizeof(Vértice));
    memória_copiar(triângulos_orig, malha->triângulos, n_triângulos * sizeof(Triângulo));

    size_t contagem_arestas = 0;
    bool sucesso = mapear_arestas_malha_suave(triângulos_orig, n_triângulos, arestas, &contagem_arestas, arestas_tri);

    if (sucesso) {
        acumular_topologia_suave(malha, arestas, contagem_arestas, acumuladores);
        sucesso = criar_vértices_arestas_suaves(malha, vértices_orig, arestas, contagem_arestas);
    }

    if (sucesso) {
        suavizar_vértices_originais(malha, vértices_orig, n_vértices, acumuladores);
        reconstruir_triângulos_suaves(malha, triângulos_orig, n_triângulos, arestas_tri, arestas);
        malha_recalcular_normais(malha);
        malha_reconstruir_arestas(malha);
    }

    free(vértices_orig); free(triângulos_orig); free(arestas); free(arestas_tri); free(acumuladores);
    return sucesso;
}

static Matriz4 objeto_matriz_modelo(const Objeto_3D *obj) {
    Matriz4 s = matriz4_escala(obj->escala);
    Matriz4 rx = matriz4_rotação_x(obj->rotação_rad.x);
    Matriz4 ry = matriz4_rotação_y(obj->rotação_rad.y);
    Matriz4 rz = matriz4_rotação_z(obj->rotação_rad.z);
    Matriz4 t = matriz4_translação(obj->posição);

    Matriz4 rot = matriz4_multiplicar(matriz4_multiplicar(rx, ry), rz);
    return matriz4_multiplicar(matriz4_multiplicar(s, rot), t);
}

static Matriz4 objeto_matriz_rotação(const Objeto_3D *obj) {
    Matriz4 rx = matriz4_rotação_x(obj->rotação_rad.x);
    Matriz4 ry = matriz4_rotação_y(obj->rotação_rad.y);
    Matriz4 rz = matriz4_rotação_z(obj->rotação_rad.z);
    return matriz4_multiplicar(matriz4_multiplicar(rx, ry), rz);
}

static Vetor3 transformar_direção(Matriz4 m, Vetor3 d) {
    Vetor4 r = matriz4_multiplicar_vetor4(m, (Vetor4){ d.x, d.y, d.z, 0.0f });
    return vetor3_normalizar((Vetor3){ r.x, r.y, r.z });
}

static void estado_cena_libertar(Estado_Cena *estado) {
    if (!estado) return;
    if (estado->objetos) {
        for (size_t i = 0; i < estado->contagem_objetos; ++i) {
            free(estado->objetos[i].vértices);
            free(estado->objetos[i].triângulos);
        }
        free(estado->objetos);
    }
    *estado = (Estado_Cena){ 0 };
}

static bool instantâneo_objeto_clonar(Instantâneo_Objeto *destino, const Objeto_3D *origem) {
    *destino = (Instantâneo_Objeto){
        .posição = origem->posição,
        .rotação_rad = origem->rotação_rad,
        .escala = origem->escala,
        .selecionado = origem->selecionado,
        .visível = origem->visível
    };
    memória_copiar(destino->nome, origem->nome, sizeof(destino->nome));

    const Malha *malha = &origem->malha;
    if (malha->contagem_vértices > 0) {
        size_t bytes_v = malha->contagem_vértices * sizeof(Vértice);
        destino->vértices = malloc(bytes_v);
        if (!destino->vértices) return false;
        memória_copiar(destino->vértices, malha->vértices, bytes_v);
        destino->contagem_vértices = malha->contagem_vértices;
    }

    if (malha->contagem_triângulos > 0) {
        size_t bytes_t = malha->contagem_triângulos * sizeof(Triângulo);
        destino->triângulos = malloc(bytes_t);
        if (!destino->triângulos) {
            free(destino->vértices);
            destino->vértices = nullptr;
            return false;
        }
        memória_copiar(destino->triângulos, malha->triângulos, bytes_t);
        destino->contagem_triângulos = malha->contagem_triângulos;
    }
    return true;
}

static bool estado_cena_clonar(Estado_Cena *destino, const Modelador *origem) {
    estado_cena_libertar(destino);
    destino->índice_ativo = origem->índice_ativo;
    destino->modo = origem->modo;
    destino->espelho = origem->espelho;

    if (origem->contagem_objetos == 0) {
        return true;
    }

    destino->objetos = calloc(origem->contagem_objetos, sizeof(Instantâneo_Objeto));
    if (!destino->objetos) {
        return false;
    }
    destino->contagem_objetos = origem->contagem_objetos;

    for (size_t i = 0; i < origem->contagem_objetos; ++i) {
        if (!instantâneo_objeto_clonar(&destino->objetos[i], &origem->objetos[i])) {
            estado_cena_libertar(destino);
            return false;
        }
    }
    return true;
}

static bool instantâneo_objeto_restaurar(const Instantâneo_Objeto *origem, Objeto_3D *destino) {
    *destino = (Objeto_3D){
        .posição = origem->posição,
        .rotação_rad = origem->rotação_rad,
        .escala = origem->escala,
        .selecionado = origem->selecionado,
        .visível = origem->visível
    };
    memória_copiar(destino->nome, origem->nome, sizeof(destino->nome));
    malha_inicializar(&destino->malha);

    if (origem->contagem_vértices > 0) {
        size_t bytes_v = origem->contagem_vértices * sizeof(Vértice);
        destino->malha.vértices = malloc(bytes_v);
        if (!destino->malha.vértices) return false;
        memória_copiar(destino->malha.vértices, origem->vértices, bytes_v);
        destino->malha.contagem_vértices = origem->contagem_vértices;
        destino->malha.capacidade_vértices = origem->contagem_vértices;
    }

    if (origem->contagem_triângulos > 0) {
        size_t bytes_t = origem->contagem_triângulos * sizeof(Triângulo);
        destino->malha.triângulos = malloc(bytes_t);
        if (!destino->malha.triângulos) {
            malha_libertar(&destino->malha);
            return false;
        }
        memória_copiar(destino->malha.triângulos, origem->triângulos, bytes_t);
        destino->malha.contagem_triângulos = origem->contagem_triângulos;
        destino->malha.capacidade_triângulos = origem->contagem_triângulos;
    }

    destino->malha.bvh_suja = true;
    malha_reconstruir_arestas(&destino->malha);
    malha_recalcular_normais(&destino->malha);
    return true;
}

static bool estado_cena_aplicar(const Estado_Cena *origem, Modelador *destino) {
    Objeto_3D *novos_objetos = nullptr;
    if (origem->contagem_objetos > 0) {
        novos_objetos = calloc(origem->contagem_objetos, sizeof(Objeto_3D));
        if (!novos_objetos) return false;

        for (size_t i = 0; i < origem->contagem_objetos; ++i) {
            if (!instantâneo_objeto_restaurar(&origem->objetos[i], &novos_objetos[i])) {
                for (size_t j = 0; j < i; ++j) malha_libertar(&novos_objetos[j].malha);
                free(novos_objetos);
                return false;
            }
        }
    }

    for (size_t i = 0; i < destino->contagem_objetos; ++i) {
        malha_libertar(&destino->objetos[i].malha);
    }
    free(destino->objetos);

    destino->objetos = novos_objetos;
    destino->contagem_objetos = origem->contagem_objetos;
    destino->capacidade_objetos = origem->contagem_objetos;
    destino->índice_ativo = origem->índice_ativo;
    destino->modo = origem->modo;
    destino->espelho = origem->espelho;
    return true;
}

void histórico_registar(Modelador *modelador) {
    if (!modelador) return;
    Histórico_Cena *histórico = &modelador->histórico;

    if (histórico->contagem > 0 && histórico->atual + 1 < histórico->contagem) {
        for (size_t i = histórico->atual + 1; i < histórico->contagem; ++i) {
            size_t índice = (histórico->início + i) % MÁXIMO_HISTÓRICO;
            estado_cena_libertar(&histórico->estados[índice]);
        }
        histórico->contagem = histórico->atual + 1;
    }

    size_t índice_destino;
    if (histórico->contagem < MÁXIMO_HISTÓRICO) {
        índice_destino = (histórico->início + histórico->contagem) % MÁXIMO_HISTÓRICO;
        if (estado_cena_clonar(&histórico->estados[índice_destino], modelador)) {
            histórico->atual = histórico->contagem;
            histórico->contagem++;
        }
    } else {
        índice_destino = histórico->início;
        if (estado_cena_clonar(&histórico->estados[índice_destino], modelador)) {
            histórico->início = (histórico->início + 1) % MÁXIMO_HISTÓRICO;
            histórico->atual = MÁXIMO_HISTÓRICO - 1;
        }
    }
}

bool histórico_desfazer(Modelador *modelador) {
    if (!modelador) return false;
    Histórico_Cena *histórico = &modelador->histórico;
    if (histórico->contagem == 0 || histórico->atual == 0) {
        return false;
    }
    histórico->atual--;
    size_t índice = (histórico->início + histórico->atual) % MÁXIMO_HISTÓRICO;
    return estado_cena_aplicar(&histórico->estados[índice], modelador);
}

bool histórico_refazer(Modelador *modelador) {
    if (!modelador) return false;
    Histórico_Cena *histórico = &modelador->histórico;
    if (histórico->contagem == 0 || histórico->atual + 1 >= histórico->contagem) {
        return false;
    }
    histórico->atual++;
    size_t índice = (histórico->início + histórico->atual) % MÁXIMO_HISTÓRICO;
    return estado_cena_aplicar(&histórico->estados[índice], modelador);
}

void histórico_libertar(Histórico_Cena *histórico) {
    if (!histórico) return;
    for (size_t i = 0; i < MÁXIMO_HISTÓRICO; ++i) {
        estado_cena_libertar(&histórico->estados[i]);
    }
    histórico->início = 0;
    histórico->contagem = 0;
    histórico->atual = 0;
}

static bool obter_glifo_base_5x7(uint32_t código, uint8_t linhas[7]) {
    switch (código) {
        case '0': { const uint8_t g[7] = { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case '1': { const uint8_t g[7] = { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case '2': { const uint8_t g[7] = { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F }; memória_copiar(linhas, g, 7); return true; }
        case '3': { const uint8_t g[7] = { 0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E }; memória_copiar(linhas, g, 7); return true; }
        case '4': { const uint8_t g[7] = { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 }; memória_copiar(linhas, g, 7); return true; }
        case '5': { const uint8_t g[7] = { 0x1F, 0x10, 0x10, 0x1E, 0x01, 0x01, 0x1E }; memória_copiar(linhas, g, 7); return true; }
        case '6': { const uint8_t g[7] = { 0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case '7': { const uint8_t g[7] = { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 }; memória_copiar(linhas, g, 7); return true; }
        case '8': { const uint8_t g[7] = { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case '9': { const uint8_t g[7] = { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case 'A': { const uint8_t g[7] = { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'B': { const uint8_t g[7] = { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E }; memória_copiar(linhas, g, 7); return true; }
        case 'C': { const uint8_t g[7] = { 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case 'D': { const uint8_t g[7] = { 0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C }; memória_copiar(linhas, g, 7); return true; }
        case 'E': { const uint8_t g[7] = { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F }; memória_copiar(linhas, g, 7); return true; }
        case 'F': { const uint8_t g[7] = { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10 }; memória_copiar(linhas, g, 7); return true; }
        case 'G': { const uint8_t g[7] = { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F }; memória_copiar(linhas, g, 7); return true; }
        case 'H': { const uint8_t g[7] = { 0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'I': { const uint8_t g[7] = { 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case 'J': { const uint8_t g[7] = { 0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C }; memória_copiar(linhas, g, 7); return true; }
        case 'K': { const uint8_t g[7] = { 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'L': { const uint8_t g[7] = { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F }; memória_copiar(linhas, g, 7); return true; }
        case 'M': { const uint8_t g[7] = { 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'N': { const uint8_t g[7] = { 0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'O': { const uint8_t g[7] = { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case 'P': { const uint8_t g[7] = { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 }; memória_copiar(linhas, g, 7); return true; }
        case 'Q': { const uint8_t g[7] = { 0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D }; memória_copiar(linhas, g, 7); return true; }
        case 'R': { const uint8_t g[7] = { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'S': { const uint8_t g[7] = { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E }; memória_copiar(linhas, g, 7); return true; }
        case 'T': { const uint8_t g[7] = { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 }; memória_copiar(linhas, g, 7); return true; }
        case 'U': { const uint8_t g[7] = { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case 'V': { const uint8_t g[7] = { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04 }; memória_copiar(linhas, g, 7); return true; }
        case 'W': { const uint8_t g[7] = { 0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'X': { const uint8_t g[7] = { 0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11 }; memória_copiar(linhas, g, 7); return true; }
        case 'Y': { const uint8_t g[7] = { 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 }; memória_copiar(linhas, g, 7); return true; }
        case 'Z': { const uint8_t g[7] = { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F }; memória_copiar(linhas, g, 7); return true; }
        case '+': { const uint8_t g[7] = { 0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00 }; memória_copiar(linhas, g, 7); return true; }
        case '-': { const uint8_t g[7] = { 0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00 }; memória_copiar(linhas, g, 7); return true; }
        case ':': { const uint8_t g[7] = { 0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00 }; memória_copiar(linhas, g, 7); return true; }
        case '.': { const uint8_t g[7] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C }; memória_copiar(linhas, g, 7); return true; }
        case '_': { const uint8_t g[7] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F }; memória_copiar(linhas, g, 7); return true; }
        case '(': { const uint8_t g[7] = { 0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02 }; memória_copiar(linhas, g, 7); return true; }
        case ')': { const uint8_t g[7] = { 0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08 }; memória_copiar(linhas, g, 7); return true; }
        case '[': { const uint8_t g[7] = { 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case ']': { const uint8_t g[7] = { 0x0E, 0x02, 0x02, 0x02, 0x02, 0x02, 0x0E }; memória_copiar(linhas, g, 7); return true; }
        case '/': { const uint8_t g[7] = { 0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10 }; memória_copiar(linhas, g, 7); return true; }
        default: return false;
    }
}

static void obter_glifo_acentuado_5x7(uint32_t código, uint8_t linhas[7]) {
    switch (código) {
        case 0xC1: /* Á */ { const uint8_t g[7] = { 0x02, 0x04, 0x0E, 0x11, 0x1F, 0x11, 0x11 }; memória_copiar(linhas, g, 7); break; }
        case 0xC0: /* À */ { const uint8_t g[7] = { 0x08, 0x04, 0x0E, 0x11, 0x1F, 0x11, 0x11 }; memória_copiar(linhas, g, 7); break; }
        case 0xC2: /* Â */ { const uint8_t g[7] = { 0x04, 0x0A, 0x0E, 0x11, 0x1F, 0x11, 0x11 }; memória_copiar(linhas, g, 7); break; }
        case 0xC3: /* Ã */ { const uint8_t g[7] = { 0x0D, 0x12, 0x0E, 0x11, 0x1F, 0x11, 0x11 }; memória_copiar(linhas, g, 7); break; }
        case 0xC7: /* Ç */ { const uint8_t g[7] = { 0x0E, 0x11, 0x10, 0x10, 0x11, 0x0E, 0x04 }; memória_copiar(linhas, g, 7); break; }
        case 0xC9: /* É */ { const uint8_t g[7] = { 0x02, 0x04, 0x1F, 0x10, 0x1E, 0x10, 0x1F }; memória_copiar(linhas, g, 7); break; }
        case 0xCA: /* Ê */ { const uint8_t g[7] = { 0x04, 0x0A, 0x1F, 0x10, 0x1E, 0x10, 0x1F }; memória_copiar(linhas, g, 7); break; }
        case 0xCD: /* Í */ { const uint8_t g[7] = { 0x02, 0x04, 0x0E, 0x04, 0x04, 0x04, 0x0E }; memória_copiar(linhas, g, 7); break; }
        case 0xD3: /* Ó */ { const uint8_t g[7] = { 0x02, 0x04, 0x0E, 0x11, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); break; }
        case 0xD4: /* Ô */ { const uint8_t g[7] = { 0x04, 0x0A, 0x0E, 0x11, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); break; }
        case 0xD5: /* Õ */ { const uint8_t g[7] = { 0x0D, 0x12, 0x0E, 0x11, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); break; }
        case 0xDA: /* Ú */ { const uint8_t g[7] = { 0x02, 0x04, 0x11, 0x11, 0x11, 0x11, 0x0E }; memória_copiar(linhas, g, 7); break; }
        default: break;
    }
}

static void obter_glifo_5x7(uint32_t código, uint8_t linhas[7]) {
    memória_zerar(linhas, 7);
    if (!obter_glifo_base_5x7(código, linhas)) {
        obter_glifo_acentuado_5x7(código, linhas);
    }
}

static uint32_t ler_próximo_código_utf8(const char **cursor) {
    const uint8_t *p = (const uint8_t *)(*cursor);
    if (*p == 0) return 0;

    uint32_t código = *p++;
    if ((código & 0xE0) == 0xC0 && (*p & 0xC0) == 0x80) {
        código = ((código & 0x1F) << 6) | (*p++ & 0x3F);
    }

    if (código >= 'a' && código <= 'z') código -= 32;
    else if (código >= 0xE0 && código <= 0xFE) código -= 32;

    *cursor = (const char *)p;
    return código;
}

/* ============================================================================
 * SECÇÃO 4: RENDERIZADOR POR SOFTWARE
 * ============================================================================ */

bool tela_inicializar(Tela *tela, uint32_t largura, uint32_t altura) {
    if (!tela || largura == 0 || altura == 0) {
        return false;
    }

    *tela = (Tela){ 0 };

    size_t total_píxeis = 0;
    if (ckd_mul(&total_píxeis, (size_t)largura, (size_t)altura)) {
        return false;
    }

    size_t bytes_píxeis = 0;
    size_t bytes_profundidade = 0;
    if (ckd_mul(&bytes_píxeis, total_píxeis, sizeof(uint32_t)) ||
        ckd_mul(&bytes_profundidade, total_píxeis, sizeof(float))) {
        return false;
    }

    tela->píxeis = calloc(total_píxeis, sizeof(uint32_t));
    if (!tela->píxeis) {
        return false;
    }

    tela->profundidade = malloc(bytes_profundidade);
    if (!tela->profundidade) {
        free(tela->píxeis);
        tela->píxeis = nullptr;
        return false;
    }

    tela->largura = largura;
    tela->altura = altura;
    return true;
}

void tela_libertar(Tela *tela) {
    if (!tela) {
        return;
    }
    free(tela->píxeis);
    free(tela->profundidade);
    *tela = (Tela){ 0 };
}

void tela_limpar(Tela *tela, Cor_RGBA cor_fundo) {
    if (!tela || !tela->píxeis || !tela->profundidade) {
        return;
    }

    size_t total_píxeis = (size_t)tela->largura * (size_t)tela->altura;
    uint32_t cor_empacotada = cor_fundo.valor;

    for (size_t i = 0; i < total_píxeis; ++i) {
        tela->píxeis[i] = cor_empacotada;
        tela->profundidade[i] = 1.0f;
    }
}

void tela_desenhar_píxel(Tela *tela, int32_t x, int32_t y, float z, Cor_RGBA cor) {
    /* 1. Verificar limites do ecrã (clipping 2D) */
    if (x < 0 || y < 0 || (uint32_t)x >= tela->largura || (uint32_t)y >= tela->altura) {
        return;
    }

    /* 2. Verificar limites dos planos próximo e distante (clipping de profundidade) */
    if (z < 0.0f || z > 1.0f) {
        return;
    }

    size_t índice = (size_t)y * (size_t)tela->largura + (size_t)x;

    /* 3. Teste de profundidade (Z-Buffer): desenha apenas se estiver à frente */
    if (z < tela->profundidade[índice]) {
        tela->profundidade[índice] = z;
        tela->píxeis[índice] = cor.valor;
    }
}

void tela_desenhar_linha(Tela *tela, int32_t x0, int32_t y0, int32_t x1, int32_t y1, Cor_RGBA cor) {
    int32_t dx = x1 > x0 ? (x1 - x0) : (x0 - x1);
    int32_t sx = x0 < x1 ? 1 : -1;
    int32_t dy = y1 > y0 ? -(y1 - y0) : -(y0 - y1);
    int32_t sy = y0 < y1 ? 1 : -1;
    int32_t erro = dx + dy;

    while (true) {
        /* Profundidade 0.0f garante que a linha é desenhada no plano frontal (UI / contornos) */
        tela_desenhar_píxel(tela, x0, y0, 0.0f, cor);

        if (x0 == x1 && y0 == y1) {
            break;
        }

        int32_t erro2 = 2 * erro;
        if (erro2 >= dy) {
            if (x0 == x1) break;
            erro += dy;
            x0 += sx;
        }
        if (erro2 <= dx) {
            if (y0 == y1) break;
            erro += dx;
            y0 += sy;
        }
    }
}

void tela_desenhar_linha_z(
    Tela *tela,
    int32_t x0, int32_t y0, float z0,
    int32_t x1, int32_t y1, float z1,
    Cor_RGBA cor
) {
    int32_t dx = x1 > x0 ? (x1 - x0) : (x0 - x1);
    int32_t sx = x0 < x1 ? 1 : -1;
    int32_t dy = y1 > y0 ? -(y1 - y0) : -(y0 - y1);
    int32_t sy = y0 < y1 ? 1 : -1;
    int32_t erro = dx + dy;

    int32_t passos = dx > -dy ? dx : -dy;
    float z = z0;
    float passo_z = (passos > 0) ? ((z1 - z0) / (float)passos) : 0.0f;

    while (true) {
        tela_desenhar_píxel(tela, x0, y0, z, cor);

        if (x0 == x1 && y0 == y1) {
            break;
        }

        int32_t erro2 = 2 * erro;
        if (erro2 >= dy) {
            if (x0 == x1) break;
            erro += dy;
            x0 += sx;
        }
        if (erro2 <= dx) {
            if (y0 == y1) break;
            erro += dx;
            y0 += sy;
        }
        z += passo_z;
    }
}

static float função_aresta(float ax, float ay, float bx, float by, float px, float py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}

static void tela_desenhar_píxel_limite_x(Tela *tela, int32_t x, int32_t y, float z, Cor_RGBA cor, int32_t máx_x_exclusivo) {
    if (x < 0 || y < 0 || x >= máx_x_exclusivo || (uint32_t)x >= tela->largura || (uint32_t)y >= tela->altura) {
        return;
    }
    if (z < 0.0f || z > 1.0f) {
        return;
    }

    size_t índice = (size_t)y * (size_t)tela->largura + (size_t)x;
    if (z < tela->profundidade[índice]) {
        tela->profundidade[índice] = z;
        tela->píxeis[índice] = cor.valor;
    }
}

static uint32_t viewport_largura_útil(const Tela *tela) {
    if (tela->largura <= (uint32_t)LARGURA_PAINEL_LATERAL + 100) {
        return tela->largura;
    }
    return tela->largura - (uint32_t)LARGURA_PAINEL_LATERAL;
}

static bool calcular_intervalo_x_scanline(
    Faixa_Scanline faixa,
    int32_t y,
    int32_t larg_vp,
    int32_t *x_início_saída,
    int32_t *x_fim_saída
) {
    float t = ((float)y + 0.5f) - (float)faixa.y_início;
    float xa = faixa.x_esq + t * faixa.dx_esq;
    float xb = faixa.x_dir + t * faixa.dx_dir;

    if (xa > xb) {
        float temp = xa;
        xa = xb;
        xb = temp;
    }

    int32_t x0 = matemática_chão(xa);
    int32_t x1 = matemática_teto(xb);
    if (x0 < 0) x0 = 0;
    if (x1 >= larg_vp) x1 = larg_vp - 1;

    *x_início_saída = x0;
    *x_fim_saída = x1;
    return x0 <= x1;
}

static size_t construir_faixas_scanline(
    Vetor4 v0,
    Vetor4 v1,
    Vetor4 v2,
    int32_t altura_tela,
    Faixa_Scanline faixas[2]
) {
    Vetor4 pts[3] = { v0, v1, v2 };
    if (pts[0].y > pts[1].y) { Vetor4 t = pts[0]; pts[0] = pts[1]; pts[1] = t; }
    if (pts[1].y > pts[2].y) { Vetor4 t = pts[1]; pts[1] = pts[2]; pts[2] = t; }
    if (pts[0].y > pts[1].y) { Vetor4 t = pts[0]; pts[0] = pts[1]; pts[1] = t; }

    float dy_total = pts[2].y - pts[0].y;
    if (dy_total <= ÉPSILON) return 0;

    float dx_longo = (pts[2].x - pts[0].x) / dy_total;
    size_t contagem = 0;

    for (int parte = 0; parte < 2; ++parte) {
        Vetor4 a = pts[parte];
        Vetor4 b = pts[parte + 1];
        float dy = b.y - a.y;
        if (dy <= ÉPSILON) continue;

        int32_t y0 = matemática_chão(a.y);
        int32_t y1 = matemática_teto(b.y) - 1;
        if (y0 < 0) y0 = 0;
        if (y1 >= altura_tela) y1 = altura_tela - 1;
        if (y0 > y1) continue;

        float dx_curto = (b.x - a.x) / dy;
        float avanço_longo = (float)y0 - pts[0].y;
        float avanço_curto = (float)y0 - a.y;

        faixas[contagem++] = (Faixa_Scanline){
            .y_início = y0,
            .y_fim = y1,
            .x_esq = pts[0].x + avanço_longo * dx_longo,
            .dx_esq = dx_longo,
            .x_dir = a.x + avanço_curto * dx_curto,
            .dx_dir = dx_curto
        };
    }
    return contagem;
}

void tela_desenhar_triângulo(Tela *tela, Vetor4 v0, Vetor4 v1, Vetor4 v2, Cor_RGBA cor_base, float intensidade_luz) {
    float área = função_aresta(v0.x, v0.y, v1.x, v1.y, v2.x, v2.y);
    if (área <= ÉPSILON) return;

    Faixa_Scanline lista_faixas[2];
    size_t total_faixas = construir_faixas_scanline(v0, v1, v2, (int32_t)tela->altura, lista_faixas);
    if (total_faixas == 0) return;

    float inv_área = 1.0f / área;
    int32_t larg_vp = (int32_t)viewport_largura_útil(tela);
    float luz = matemática_limitar(intensidade_luz, 0.15f, 1.0f);
    Cor_RGBA cor_final = {
        .r = (uint8_t)((float)cor_base.r * luz),
        .g = (uint8_t)((float)cor_base.g * luz),
        .b = (uint8_t)((float)cor_base.b * luz),
        .a = cor_base.a
    };

    float passo_x0 = v2.y - v1.y, passo_x1 = v0.y - v2.y, passo_x2 = v1.y - v0.y;
    float z0_norm = v0.z * inv_área, z1_norm = v1.z * inv_área, z2_norm = v2.z * inv_área;
    float passo_zx = passo_x0 * z0_norm + passo_x1 * z1_norm + passo_x2 * z2_norm;

    for (size_t f = 0; f < total_faixas; ++f) {
        for (int32_t y = lista_faixas[f].y_início; y <= lista_faixas[f].y_fim; ++y) {
            int32_t x0 = 0, x1 = 0;
            if (!calcular_intervalo_x_scanline(lista_faixas[f], y, larg_vp, &x0, &x1)) continue;

            float px = (float)x0 + 0.5f, py = (float)y + 0.5f;
            float w0 = função_aresta(v1.x, v1.y, v2.x, v2.y, px, py);
            float w1 = função_aresta(v2.x, v2.y, v0.x, v0.y, px, py);
            float w2 = função_aresta(v0.x, v0.y, v1.x, v1.y, px, py);
            float z  = w0 * z0_norm + w1 * z1_norm + w2 * z2_norm;
            size_t linha = (size_t)y * (size_t)tela->largura;

            for (int32_t x = x0; x <= x1; ++x) {
                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f && z >= 0.0f && z <= 1.0f) {
                    size_t idx = linha + (size_t)x;
                    if (z < tela->profundidade[idx]) {
                        tela->profundidade[idx] = z;
                        tela->píxeis[idx] = cor_final.valor;
                    }
                }
                w0 += passo_x0; w1 += passo_x1; w2 += passo_x2; z += passo_zx;
            }
        }
    }
}

/* Desenha o contorno tracejado da caixa de seleção 2D diretamente no framebuffer */
void tela_desenhar_retângulo_tracejado(Tela *tela, int32_t x0, int32_t y0, int32_t x1, int32_t y1, Cor_RGBA cor) {
    int32_t mín_x = x0 < x1 ? x0 : x1;
    int32_t máx_x = x0 > x1 ? x0 : x1;
    int32_t mín_y = y0 < y1 ? y0 : y1;
    int32_t máx_y = y0 > y1 ? y0 : y1;

    for (int32_t x = mín_x; x <= máx_x; ++x) {
        if (((x - mín_x) / 4) % 2 == 0) {
            tela_desenhar_píxel(tela, x, mín_y, 0.0f, cor);
            tela_desenhar_píxel(tela, x, máx_y, 0.0f, cor);
        }
    }

    for (int32_t y = mín_y; y <= máx_y; ++y) {
        if (((y - mín_y) / 4) % 2 == 0) {
            tela_desenhar_píxel(tela, mín_x, y, 0.0f, cor);
            tela_desenhar_píxel(tela, máx_x, y, 0.0f, cor);
        }
    }
}

static Interpolador_Suave preparar_interpolador_suave(
    VérticeProjetado v0,
    VérticeProjetado v1,
    VérticeProjetado v2,
    float inv_área,
    float px_inicial,
    float py_inicial
) {
    Interpolador_Suave it = {
        .passo_x0 = v2.ecrã.y - v1.ecrã.y,
        .passo_y0 = v1.ecrã.x - v2.ecrã.x,
        .passo_x1 = v0.ecrã.y - v2.ecrã.y,
        .passo_y1 = v2.ecrã.x - v0.ecrã.x,
        .passo_x2 = v1.ecrã.y - v0.ecrã.y,
        .passo_y2 = v0.ecrã.x - v1.ecrã.x,
        .linha_w0 = função_aresta(v1.ecrã.x, v1.ecrã.y, v2.ecrã.x, v2.ecrã.y, px_inicial, py_inicial),
        .linha_w1 = função_aresta(v2.ecrã.x, v2.ecrã.y, v0.ecrã.x, v0.ecrã.y, px_inicial, py_inicial),
        .linha_w2 = função_aresta(v0.ecrã.x, v0.ecrã.y, v1.ecrã.x, v1.ecrã.y, px_inicial, py_inicial)
    };

    float z0 = v0.ecrã.z * inv_área, z1 = v1.ecrã.z * inv_área, z2 = v2.ecrã.z * inv_área;
    it.passo_zx = it.passo_x0 * z0 + it.passo_x1 * z1 + it.passo_x2 * z2;
    it.passo_zy = it.passo_y0 * z0 + it.passo_y1 * z1 + it.passo_y2 * z2;
    it.linha_z  = it.linha_w0 * z0 + it.linha_w1 * z1 + it.linha_w2 * z2;

    float iw0 = v0.inv_w * inv_área, iw1 = v1.inv_w * inv_área, iw2 = v2.inv_w * inv_área;
    it.passo_inv_wx = it.passo_x0 * iw0 + it.passo_x1 * iw1 + it.passo_x2 * iw2;
    it.passo_inv_wy = it.passo_y0 * iw0 + it.passo_y1 * iw1 + it.passo_y2 * iw2;
    it.linha_inv_w  = it.linha_w0 * iw0 + it.linha_w1 * iw1 + it.linha_w2 * iw2;

    Vetor3 n0 = vetor3_escalar(v0.normal, iw0);
    Vetor3 n1 = vetor3_escalar(v1.normal, iw1);
    Vetor3 n2 = vetor3_escalar(v2.normal, iw2);

    it.passo_nx = (Vetor3){
        it.passo_x0 * n0.x + it.passo_x1 * n1.x + it.passo_x2 * n2.x,
        it.passo_x0 * n0.y + it.passo_x1 * n1.y + it.passo_x2 * n2.y,
        it.passo_x0 * n0.z + it.passo_x1 * n1.z + it.passo_x2 * n2.z
    };
    it.passo_ny = (Vetor3){
        it.passo_y0 * n0.x + it.passo_y1 * n1.x + it.passo_y2 * n2.x,
        it.passo_y0 * n0.y + it.passo_y1 * n1.y + it.passo_y2 * n2.y,
        it.passo_y0 * n0.z + it.passo_y1 * n1.z + it.passo_y2 * n2.z
    };
    it.linha_n = (Vetor3){
        it.linha_w0 * n0.x + it.linha_w1 * n1.x + it.linha_w2 * n2.x,
        it.linha_w0 * n0.y + it.linha_w1 * n1.y + it.linha_w2 * n2.y,
        it.linha_w0 * n0.z + it.linha_w1 * n1.z + it.linha_w2 * n2.z
    };

    return it;
}

static void preencher_linha_triângulo_suave(
    Tela *tela,
    Interpolador_Suave it,
    int32_t y,
    int32_t x0,
    int32_t x1,
    Cor_RGBA cor_base,
    Vetor3 dir_luz
) {
    float w0 = it.linha_w0, w1 = it.linha_w1, w2 = it.linha_w2;
    float z = it.linha_z, inv_w = it.linha_inv_w;
    Vetor3 n_sobre_w = it.linha_n;
    size_t linha = (size_t)y * (size_t)tela->largura;

    for (int32_t x = x0; x <= x1; ++x) {
        if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f && z >= 0.0f && z <= 1.0f && inv_w > ÉPSILON) {
            size_t idx = linha + (size_t)x;
            if (z < tela->profundidade[idx]) {
                Vetor3 n = vetor3_escalar(n_sobre_w, 1.0f / inv_w);
                float comp_sq = n.x * n.x + n.y * n.y + n.z * n.z;
                float difusa = 0.0f;
                if (comp_sq > ÉPSILON * ÉPSILON) {
                    float prod = n.x * dir_luz.x + n.y * dir_luz.y + n.z * dir_luz.z;
                    if (prod > 0.0f) difusa = prod * matemática_inverso_raiz_quadrada(comp_sq);
                }
                float luz = matemática_limitar(0.25f + 0.75f * difusa, 0.25f, 1.0f);
                Cor_RGBA cor_final = {
                    .r = (uint8_t)((float)cor_base.r * luz),
                    .g = (uint8_t)((float)cor_base.g * luz),
                    .b = (uint8_t)((float)cor_base.b * luz),
                    .a = cor_base.a
                };
                tela->profundidade[idx] = z;
                tela->píxeis[idx] = cor_final.valor;
            }
        }
        w0 += it.passo_x0; w1 += it.passo_x1; w2 += it.passo_x2;
        z += it.passo_zx; inv_w += it.passo_inv_wx;
        n_sobre_w = vetor3_somar(n_sobre_w, it.passo_nx);
    }
}

void tela_desenhar_triângulo_suave(
    Tela *tela,
    VérticeProjetado v0,
    VérticeProjetado v1,
    VérticeProjetado v2,
    Cor_RGBA cor_base,
    Vetor3 dir_luz
) {
    float área = função_aresta(v0.ecrã.x, v0.ecrã.y, v1.ecrã.x, v1.ecrã.y, v2.ecrã.x, v2.ecrã.y);
    if (área <= ÉPSILON) return;

    Faixa_Scanline lista_faixas[2];
    size_t total_faixas = construir_faixas_scanline(v0.ecrã, v1.ecrã, v2.ecrã, (int32_t)tela->altura, lista_faixas);
    if (total_faixas == 0) return;

    float inv_área = 1.0f / área;
    int32_t larg_vp = (int32_t)viewport_largura_útil(tela);

    for (size_t f = 0; f < total_faixas; ++f) {
        for (int32_t y = lista_faixas[f].y_início; y <= lista_faixas[f].y_fim; ++y) {
            int32_t x0 = 0, x1 = 0;
            if (!calcular_intervalo_x_scanline(lista_faixas[f], y, larg_vp, &x0, &x1)) continue;

            Interpolador_Suave it = preparar_interpolador_suave(
                v0, v1, v2, inv_área, (float)x0 + 0.5f, (float)y + 0.5f
            );
            preencher_linha_triângulo_suave(tela, it, y, x0, x1, cor_base, dir_luz);
        }
    }
}

static float clip_avaliar_plano(Vetor4 pos, int plano) {
    switch (plano) {
        case 0: return pos.w + pos.x; /* Esquerda: x >= -w */
        case 1: return pos.w - pos.x; /* Direita:  x <=  w */
        case 2: return pos.w + pos.y; /* Base:     y >= -w */
        case 3: return pos.w - pos.y; /* Topo:     y <=  w */
        case 4: return pos.z;         /* Próximo:  z >=  0 */
        default: return pos.w - pos.z; /* Distante: z <=  w */
    }
}

static bool clip_segmento_homogéneo(Vetor4 *c0, Vetor4 *c1) {
    float t0 = 0.0f;
    float t1 = 1.0f;
    Vetor4 delta = {
        c1->x - c0->x,
        c1->y - c0->y,
        c1->z - c0->z,
        c1->w - c0->w
    };

    for (int plano = 0; plano < 6; ++plano) {
        float num = clip_avaliar_plano(*c0, plano);
        float variação = clip_avaliar_plano(delta, plano);

        if (matemática_absoluto(variação) < ÉPSILON) {
            if (num < 0.0f) return false;
        } else {
            float t = -num / variação;
            if (variação > 0.0f) {
                if (t > t0) t0 = t;
            } else {
                if (t < t1) t1 = t;
            }
            if (t0 > t1) return false;
        }
    }

    Vetor4 orig0 = *c0;
    *c0 = vetor4_interpolar(orig0, *c1, t0);
    *c1 = vetor4_interpolar(orig0, *c1, t1);
    return true;
}

void tela_desenhar_segmento_3d(Tela *tela, Matriz4 vp, float plano_próximo, Vetor3 p0, Vetor3 p1, Cor_RGBA cor) {
    (void)plano_próximo;
    Vetor4 clip0 = matriz4_multiplicar_vetor4(vp, (Vetor4){ p0.x, p0.y, p0.z, 1.0f });
    Vetor4 clip1 = matriz4_multiplicar_vetor4(vp, (Vetor4){ p1.x, p1.y, p1.z, 1.0f });

    if (!clip_segmento_homogéneo(&clip0, &clip1)) {
        return;
    }

    uint32_t larg_vp = viewport_largura_útil(tela);
    float inv_w0 = (matemática_absoluto(clip0.w) > ÉPSILON) ? (1.0f / clip0.w) : 0.0f;
    float inv_w1 = (matemática_absoluto(clip1.w) > ÉPSILON) ? (1.0f / clip1.w) : 0.0f;

    float meia_largura = (float)larg_vp * 0.5f;
    float meia_altura  = (float)tela->altura * 0.5f;

    float vx0 = ((clip0.x * inv_w0) + 1.0f) * meia_largura;
    float vy0 = (1.0f - (clip0.y * inv_w0)) * meia_altura;
    float vz0 = matemática_limitar(clip0.z * inv_w0, 0.0f, 1.0f);

    float vx1 = ((clip1.x * inv_w1) + 1.0f) * meia_largura;
    float vy1 = (1.0f - (clip1.y * inv_w1)) * meia_altura;
    float vz1 = matemática_limitar(clip1.z * inv_w1, 0.0f, 1.0f);

    float vdx = vx1 - vx0, vdy = vy1 - vy0, vdz = vz1 - vz0;
    float passos = matemática_máximo(matemática_absoluto(vdx), matemática_absoluto(vdy));

    if (passos < 1.0f) {
        tela_desenhar_píxel_limite_x(tela, (int32_t)vx0, (int32_t)vy0, vz0, cor, (int32_t)larg_vp);
        return;
    }

    float inc_x = vdx / passos, inc_y = vdy / passos, inc_z = vdz / passos;
    float x = vx0, y = vy0, z = vz0;

    int32_t total_passos = (int32_t)passos;
    for (int32_t i = 0; i <= total_passos; ++i) {
        tela_desenhar_píxel_limite_x(tela, (int32_t)x, (int32_t)y, z, cor, (int32_t)larg_vp);
        x += inc_x; y += inc_y; z += inc_z;
    }
}

bool tela_redimensionar(Tela *tela, uint32_t nova_largura, uint32_t nova_altura) {
    if (!tela || nova_largura == 0 || nova_altura == 0) {
        return false;
    }

    if (tela->largura == nova_largura && tela->altura == nova_altura) {
        return true;
    }

    size_t total_píxeis = 0;
    if (ckd_mul(&total_píxeis, (size_t)nova_largura, (size_t)nova_altura)) {
        return false;
    }

    size_t bytes_píxeis = 0;
    size_t bytes_profundidade = 0;
    if (ckd_mul(&bytes_píxeis, total_píxeis, sizeof(uint32_t)) ||
        ckd_mul(&bytes_profundidade, total_píxeis, sizeof(float))) {
        return false;
    }

    uint32_t *novos_píxeis = malloc(bytes_píxeis);
    if (!novos_píxeis) {
        return false;
    }

    float *nova_profundidade = malloc(bytes_profundidade);
    if (!nova_profundidade) {
        free(novos_píxeis);
        return false;
    }

    free(tela->píxeis);
    free(tela->profundidade);

    tela->píxeis = novos_píxeis;
    tela->profundidade = nova_profundidade;
    tela->largura = nova_largura;
    tela->altura = nova_altura;

    return true;
}

void tela_desenhar_triângulo_transparente(
    Tela *tela,
    Vetor4 v0,
    Vetor4 v1,
    Vetor4 v2,
    Cor_RGBA cor_base,
    float intensidade_luz,
    uint8_t opacidade
) {
    float área = função_aresta(v0.x, v0.y, v1.x, v1.y, v2.x, v2.y);
    if (área <= ÉPSILON || opacidade == 0) return;

    Faixa_Scanline lista_faixas[2];
    size_t total_faixas = construir_faixas_scanline(v0, v1, v2, (int32_t)tela->altura, lista_faixas);
    if (total_faixas == 0) return;

    static const uint8_t matriz_bayer[4][4] = {
        {  0,  8,  2, 10 },
        { 12,  4, 14,  6 },
        {  3, 11,  1,  9 },
        { 15,  7, 13,  5 }
    };

    uint8_t limiar = (uint8_t)(((uint32_t)opacidade * 16U) / 255U);
    float inv_área = 1.0f / área;
    int32_t larg_vp = (int32_t)viewport_largura_útil(tela);
    float luz = matemática_limitar(intensidade_luz, 0.15f, 1.0f);

    Cor_RGBA cor_final = {
        .r = (uint8_t)((float)cor_base.r * luz),
        .g = (uint8_t)((float)cor_base.g * luz),
        .b = (uint8_t)((float)cor_base.b * luz),
        .a = 255
    };

    float passo_x0 = v2.y - v1.y, passo_x1 = v0.y - v2.y, passo_x2 = v1.y - v0.y;
    float z0_norm = v0.z * inv_área, z1_norm = v1.z * inv_área, z2_norm = v2.z * inv_área;
    float passo_zx = passo_x0 * z0_norm + passo_x1 * z1_norm + passo_x2 * z2_norm;

    for (size_t f = 0; f < total_faixas; ++f) {
        for (int32_t y = lista_faixas[f].y_início; y <= lista_faixas[f].y_fim; ++y) {
            int32_t x0 = 0, x1 = 0;
            if (!calcular_intervalo_x_scanline(lista_faixas[f], y, larg_vp, &x0, &x1)) continue;

            float px = (float)x0 + 0.5f, py = (float)y + 0.5f;
            float w0 = função_aresta(v1.x, v1.y, v2.x, v2.y, px, py);
            float w1 = função_aresta(v2.x, v2.y, v0.x, v0.y, px, py);
            float w2 = função_aresta(v0.x, v0.y, v1.x, v1.y, px, py);
            float z  = w0 * z0_norm + w1 * z1_norm + w2 * z2_norm;

            size_t linha = (size_t)y * (size_t)tela->largura;
            const uint8_t *linha_bayer = matriz_bayer[(uint32_t)y & 3U];

            for (int32_t x = x0; x <= x1; ++x) {
                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f && z >= 0.0f && z <= 1.0f) {
                    if (linha_bayer[(uint32_t)x & 3U] < limiar) {
                        size_t idx = linha + (size_t)x;
                        if (z < tela->profundidade[idx]) {
                            tela->profundidade[idx] = z;
                            tela->píxeis[idx] = cor_final.valor;
                        }
                    }
                }
                w0 += passo_x0; w1 += passo_x1; w2 += passo_x2; z += passo_zx;
            }
        }
    }
}

static void tela_desenhar_retângulo_preenchido(Tela *tela, int32_t x, int32_t y, int32_t largura, int32_t altura, Cor_RGBA cor) {
    int32_t x0 = x < 0 ? 0 : x;
    int32_t y0 = y < 0 ? 0 : y;
    int32_t x1 = (x + largura > (int32_t)tela->largura) ? (int32_t)tela->largura : (x + largura);
    int32_t y1 = (y + altura > (int32_t)tela->altura) ? (int32_t)tela->altura : (y + altura);

    for (int32_t py = y0; py < y1; ++py) {
        size_t linha = (size_t)py * (size_t)tela->largura;
        for (int32_t px = x0; px < x1; ++px) {
            tela->píxeis[linha + (size_t)px] = cor.valor;
        }
    }
}

static void tela_desenhar_contorno_retângulo(Tela *tela, int32_t x, int32_t y, int32_t largura, int32_t altura, Cor_RGBA cor) {
    if (largura <= 0 || altura <= 0) return;
    tela_desenhar_linha(tela, x, y, x + largura - 1, y, cor);
    tela_desenhar_linha(tela, x, y + altura - 1, x + largura - 1, y + altura - 1, cor);
    tela_desenhar_linha(tela, x, y, x, y + altura - 1, cor);
    tela_desenhar_linha(tela, x + largura - 1, y, x + largura - 1, y + altura - 1, cor);
}

static void tela_desenhar_texto(Tela *tela, int32_t x, int32_t y, const char *texto, Cor_RGBA cor, int32_t escala) {
    int32_t cursor_x = x;
    const char *p = texto;

    while (*p != '\0') {
        uint32_t código = ler_próximo_código_utf8(&p);
        uint8_t glifo[7];
        obter_glifo_5x7(código, glifo);

        for (int32_t linha = 0; linha < 7; ++linha) {
            for (int32_t col = 0; col < 5; ++col) {
                if ((glifo[linha] >> (4 - col)) & 1U) {
                    tela_desenhar_retângulo_preenchido(
                        tela,
                        cursor_x + col * escala,
                        y + linha * escala,
                        escala,
                        escala,
                        cor
                    );
                }
            }
        }
        cursor_x += 6 * escala;
    }
}

static int32_t texto_largura_píxeis(const char *texto, int32_t escala) {
    int32_t contagem = 0;
    const char *p = texto;
    while (*p != '\0') {
        ler_próximo_código_utf8(&p);
        contagem++;
    }
    return contagem > 0 ? (contagem * 6 - 1) * escala : 0;
}


static const Objeto_3D *modelador_objeto_ativo_const(const Modelador *mod) {
    if (!mod || mod->contagem_objetos == 0 || mod->índice_ativo >= mod->contagem_objetos) {
        return nullptr;
    }
    return &mod->objetos[mod->índice_ativo];
}

static void renderizar_normais_malha(Tela *tela, const Modelador *modelador, Matriz4 vp) {
    const Objeto_3D *obj = modelador_objeto_ativo_const(modelador);
    if (!obj) return;

    const Malha *malha = &obj->malha;
    Matriz4 mat_modelo = objeto_matriz_modelo(obj);
    Matriz4 mat_rot = objeto_matriz_rotação(obj);
    const float plano_próximo = modelador->câmara.plano_próximo;
    const Cor_RGBA cor_normal = { .r = 80, .g = 220, .b = 255, .a = 255 };

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        Triângulo tri = malha->triângulos[i];
        Vetor3 v0 = transformar_ponto(mat_modelo, malha->vértices[tri.índices[0]].posição);
        Vetor3 v1 = transformar_ponto(mat_modelo, malha->vértices[tri.índices[1]].posição);
        Vetor3 v2 = transformar_ponto(mat_modelo, malha->vértices[tri.índices[2]].posição);
        Vetor3 normal = transformar_direção(mat_rot, tri.normal_face);

        Vetor3 centro = vetor3_escalar(vetor3_somar(vetor3_somar(v0, v1), v2), 1.0f / 3.0f);
        Vetor3 ponta = vetor3_somar(centro, vetor3_escalar(normal, 0.25f));
        tela_desenhar_segmento_3d(tela, vp, plano_próximo, centro, ponta, cor_normal);
    }
}

static void renderizar_grelha(Tela *tela, Matriz4 vp, float plano_próximo) {
    const int32_t alcance = 10;
    const Cor_RGBA cor_linha = { .r = 55, .g = 58, .b = 64, .a = 255 };
    const Cor_RGBA cor_eixo_x = { .r = 160, .g = 60, .b = 60, .a = 255 };
    const Cor_RGBA cor_eixo_z = { .r = 60, .g = 90, .b = 160, .a = 255 };

    for (int32_t i = -alcance; i <= alcance; ++i) {
        float coord = (float)i;
        Cor_RGBA cor_x = (i == 0) ? cor_eixo_x : cor_linha;
        Cor_RGBA cor_z = (i == 0) ? cor_eixo_z : cor_linha;

        tela_desenhar_segmento_3d(tela, vp, plano_próximo, (Vetor3){ -(float)alcance, 0.0f, coord }, (Vetor3){ (float)alcance, 0.0f, coord }, cor_x);
        tela_desenhar_segmento_3d(tela, vp, plano_próximo, (Vetor3){ coord, 0.0f, -(float)alcance }, (Vetor3){ coord, 0.0f, (float)alcance }, cor_z);
    }
}

static size_t clip_contra_plano_único(
    const VérticeClip *entrada,
    size_t contagem_entrada,
    int plano,
    VérticeClip *saída
) {
    if (contagem_entrada == 0) return 0;
    size_t contagem_saída = 0;

    for (size_t i = 0; i < contagem_entrada; ++i) {
        VérticeClip atual = entrada[i];
        VérticeClip anterior = entrada[(i + contagem_entrada - 1) % contagem_entrada];

        float dist_atual = clip_avaliar_plano(atual.pos, plano);
        float dist_anterior = clip_avaliar_plano(anterior.pos, plano);

        bool atual_dentro = dist_atual >= 0.0f;
        bool anterior_dentro = dist_anterior >= 0.0f;

        if (atual_dentro != anterior_dentro) {
            float denom = dist_anterior - dist_atual;
            float t = (matemática_absoluto(denom) > ÉPSILON) ? (dist_anterior / denom) : 0.0f;
            t = matemática_limitar(t, 0.0f, 1.0f);

            Vetor3 n_interp = vetor3_somar(
                vetor3_escalar(anterior.normal, 1.0f - t),
                vetor3_escalar(atual.normal, t)
            );

            saída[contagem_saída++] = (VérticeClip){
                .pos = vetor4_interpolar(anterior.pos, atual.pos, t),
                .normal = vetor3_normalizar(n_interp)
            };
        }

        if (atual_dentro) {
            saída[contagem_saída++] = atual;
        }
    }

    return contagem_saída;
}

static size_t recortar_triângulo_frusto(
    const VérticeClip entrada[3],
    VérticeClip saída[9]
) {
    VérticeClip buffer_a[9];
    VérticeClip buffer_b[9];

    for (size_t i = 0; i < 3; ++i) {
        buffer_a[i] = entrada[i];
    }

    size_t contagem = 3;
    for (int plano = 0; plano < 6; ++plano) {
        if ((plano & 1) == 0) {
            contagem = clip_contra_plano_único(buffer_a, contagem, plano, buffer_b);
        } else {
            contagem = clip_contra_plano_único(buffer_b, contagem, plano, buffer_a);
        }
        if (contagem < 3) return 0;
    }

    for (size_t i = 0; i < contagem; ++i) {
        saída[i] = buffer_a[i];
    }
    return contagem;
}

static void renderizar_triângulo_objeto(
    Tela *tela,
    const Modelador *modelador,
    const Objeto_3D *obj,
    Matriz4 mvp,
    Matriz4 mat_modelo,
    Matriz4 mat_rot,
    Triângulo tri,
    bool espelhar
) {
    const Malha *malha = &obj->malha;
    const Câmara *câmara = &modelador->câmara;
    const Modo_Visualização vista = modelador->modo_visualização;
    const Vetor3 dir_luz = vetor3_normalizar((Vetor3){ 0.4f, 0.8f, 0.5f });
    const float larg_vp = (float)viewport_largura_útil(tela);

    uint32_t idx0 = tri.índices[0];
    uint32_t idx1 = tri.índices[espelhar ? 2 : 1];
    uint32_t idx2 = tri.índices[espelhar ? 1 : 2];

    Vértice v0 = malha->vértices[idx0];
    Vértice v1 = malha->vértices[idx1];
    Vértice v2 = malha->vértices[idx2];
    Vetor3 normal_local = tri.normal_face;

    if (espelhar) {
        Eixo_Gizmo eixo = modelador->espelho.eixo;
        v0.posição = vetor3_espelhar(v0.posição, eixo);
        v1.posição = vetor3_espelhar(v1.posição, eixo);
        v2.posição = vetor3_espelhar(v2.posição, eixo);
        v0.normal = vetor3_espelhar(v0.normal, eixo);
        v1.normal = vetor3_espelhar(v1.normal, eixo);
        v2.normal = vetor3_espelhar(v2.normal, eixo);
        normal_local = vetor3_espelhar(normal_local, eixo);
    }

    Vetor3 normal_mundo = transformar_direção(mat_rot, normal_local);
    Vetor3 dir_visão = câmara->ortográfica
        ? vetor3_subtrair(câmara->posição, câmara->alvo)
        : vetor3_subtrair(câmara->posição, transformar_ponto(mat_modelo, v0.posição));

    if (vista != VISTA_ARAME && vetor3_produto_escalar(normal_mundo, dir_visão) <= 0.0f) {
        return;
    }

    bool é_ativo = (obj == modelador_objeto_ativo_const(modelador));
    bool face_sel = !espelhar && é_ativo && (modelador->modo == MODO_FACE) && tri.selecionado;
    Cor_RGBA cor_base = face_sel ? (Cor_RGBA){ .r = 255, .g = 150, .b = 50, .a = 255 } : tri.cor;

    VérticeClip entrada[3] = {
        { matriz4_multiplicar_vetor4(mvp, (Vetor4){ v0.posição.x, v0.posição.y, v0.posição.z, 1.0f }), transformar_direção(mat_rot, v0.normal) },
        { matriz4_multiplicar_vetor4(mvp, (Vetor4){ v1.posição.x, v1.posição.y, v1.posição.z, 1.0f }), transformar_direção(mat_rot, v1.normal) },
        { matriz4_multiplicar_vetor4(mvp, (Vetor4){ v2.posição.x, v2.posição.y, v2.posição.z, 1.0f }), transformar_direção(mat_rot, v2.normal) }
    };

    VérticeClip recortados[9];
    size_t total_vértices = recortar_triângulo_frusto(entrada, recortados);
    if (total_vértices < 3) return;

    for (size_t t = 1; t + 1 < total_vértices; ++t) {
        VérticeClip c[3] = { recortados[0], recortados[t], recortados[t + 1] };
        VérticeProjetado proj[3];

        for (size_t k = 0; k < 3; ++k) {
            float inv_w = (matemática_absoluto(c[k].pos.w) > ÉPSILON) ? (1.0f / c[k].pos.w) : 0.0f;
            proj[k].ecrã.x = ((c[k].pos.x * inv_w) + 1.0f) * (larg_vp * 0.5f);
            proj[k].ecrã.y = (1.0f - (c[k].pos.y * inv_w)) * ((float)tela->altura * 0.5f);
            proj[k].ecrã.z = matemática_limitar(c[k].pos.z * inv_w, 0.0f, 1.0f);
            proj[k].ecrã.w = c[k].pos.w;
            proj[k].inv_w  = inv_w;
            proj[k].normal = c[k].normal;
        }

        if (vista != VISTA_ARAME) {
            float fator_luz = 0.25f + 0.75f * matemática_máximo(0.0f, vetor3_produto_escalar(normal_mundo, dir_luz));
            if (vista == VISTA_RAIO_X) {
                tela_desenhar_triângulo_transparente(tela, proj[0].ecrã, proj[1].ecrã, proj[2].ecrã, cor_base, fator_luz, 85);
            } else if (modelador->sombreamento_suave) {
                tela_desenhar_triângulo_suave(tela, proj[0], proj[1], proj[2], cor_base, dir_luz);
            } else {
                tela_desenhar_triângulo(tela, proj[0].ecrã, proj[1].ecrã, proj[2].ecrã, cor_base, fator_luz);
            }
        }

        if (vista != VISTA_SÓLIDO) {
            Cor_RGBA cor_aresta = (modelador->modo == MODO_OBJETO && obj->selecionado)
                ? (é_ativo ? (Cor_RGBA){ .r = 255, .g = 170, .b = 40, .a = 255 } : (Cor_RGBA){ .r = 220, .g = 100, .b = 30, .a = 255 })
                : (face_sel ? (Cor_RGBA){ .r = 255, .g = 210, .b = 120, .a = 255 } : (Cor_RGBA){ .r = 25, .g = 28, .b = 32, .a = 255 });

            int32_t x0 = (int32_t)proj[0].ecrã.x, y0 = (int32_t)proj[0].ecrã.y;
            int32_t x1 = (int32_t)proj[1].ecrã.x, y1 = (int32_t)proj[1].ecrã.y;
            int32_t x2 = (int32_t)proj[2].ecrã.x, y2 = (int32_t)proj[2].ecrã.y;
            float z0_a = matemática_máximo(0.0f, proj[0].ecrã.z - 0.0005f);
            float z1_a = matemática_máximo(0.0f, proj[1].ecrã.z - 0.0005f);
            float z2_a = matemática_máximo(0.0f, proj[2].ecrã.z - 0.0005f);

            if (t == 1) {
                tela_desenhar_linha_z(tela, x0, y0, z0_a, x1, y1, z1_a, cor_aresta);
            }
            tela_desenhar_linha_z(tela, x1, y1, z1_a, x2, y2, z2_a, cor_aresta);
            if (t + 2 == total_vértices) {
                tela_desenhar_linha_z(tela, x2, y2, z2_a, x0, y0, z0_a, cor_aresta);
            }
        }
    }
}

static bool objeto_obter_aabb_local(Objeto_3D *obj, bool aplicar_espelho, Eixo_Gizmo eixo_espelho, Caixa_AABB *caixa_saída) {
    if (!obj || obj->malha.contagem_triângulos == 0) {
        return false;
    }

    malha_garantir_bvh(&obj->malha);
    if (obj->malha.bvh.contagem_nós == 0) {
        return false;
    }

    Caixa_AABB caixa = obj->malha.bvh.nós[0].caixa;
    if (aplicar_espelho) {
        Vetor3 min_esp = vetor3_espelhar(caixa.mínimo, eixo_espelho);
        Vetor3 máx_esp = vetor3_espelhar(caixa.máximo, eixo_espelho);
        caixa = aabb_expandir_ponto(caixa, min_esp);
        caixa = aabb_expandir_ponto(caixa, máx_esp);
    }

    *caixa_saída = caixa;
    return true;
}

static bool aabb_visível_no_frusto(Caixa_AABB caixa, Matriz4 mvp) {
    const Vetor3 cantos[8] = {
        { caixa.mínimo.x, caixa.mínimo.y, caixa.mínimo.z },
        { caixa.máximo.x, caixa.mínimo.y, caixa.mínimo.z },
        { caixa.mínimo.x, caixa.máximo.y, caixa.mínimo.z },
        { caixa.máximo.x, caixa.máximo.y, caixa.mínimo.z },
        { caixa.mínimo.x, caixa.mínimo.y, caixa.máximo.z },
        { caixa.máximo.x, caixa.mínimo.y, caixa.máximo.z },
        { caixa.mínimo.x, caixa.máximo.y, caixa.máximo.z },
        { caixa.máximo.x, caixa.máximo.y, caixa.máximo.z }
    };

    Vetor4 clip[8];
    for (int i = 0; i < 8; ++i) {
        clip[i] = matriz4_multiplicar_vetor4(mvp, (Vetor4){ cantos[i].x, cantos[i].y, cantos[i].z, 1.0f });
    }

    for (int plano = 0; plano < 6; ++plano) {
        int fora = 0;
        for (int i = 0; i < 8; ++i) {
            if (clip_avaliar_plano(clip[i], plano) < 0.0f) {
                fora++;
            }
        }
        if (fora == 8) {
            return false;
        }
    }

    return true;
}

static bool objeto_visível_no_frusto(Objeto_3D *obj, Matriz4 mvp, bool aplicar_espelho, Eixo_Gizmo eixo_espelho) {
    Caixa_AABB caixa_local = { 0 };
    if (!objeto_obter_aabb_local(obj, aplicar_espelho, eixo_espelho, &caixa_local)) {
        return false;
    }
    return aabb_visível_no_frusto(caixa_local, mvp);
}

static void renderizar_cena_objetos(Tela *tela, Modelador *modelador, Matriz4 vp) {
    const Objeto_3D *ativo = modelador_objeto_ativo_const(modelador);

    for (size_t o = 0; o < modelador->contagem_objetos; ++o) {
        Objeto_3D *obj = &modelador->objetos[o];
        if (!obj->visível) {
            continue;
        }

        Matriz4 mat_modelo = objeto_matriz_modelo(obj);
        Matriz4 mvp = matriz4_multiplicar(mat_modelo, vp);
        bool aplicar_espelho = (obj == ativo) && modelador->espelho.ativo;

        if (!objeto_visível_no_frusto(obj, mvp, aplicar_espelho, modelador->espelho.eixo)) {
            continue;
        }

        Matriz4 mat_rot = objeto_matriz_rotação(obj);
        for (size_t i = 0; i < obj->malha.contagem_triângulos; ++i) {
            renderizar_triângulo_objeto(tela, modelador, obj, mvp, mat_modelo, mat_rot, obj->malha.triângulos[i], false);
            if (aplicar_espelho) {
                renderizar_triângulo_objeto(tela, modelador, obj, mvp, mat_modelo, mat_rot, obj->malha.triângulos[i], true);
            }
        }
    }
}

static void renderizar_sobreposição_edição(Tela *tela, const Modelador *modelador, Matriz4 vp) {
    const Objeto_3D *obj = modelador_objeto_ativo_const(modelador);
    if (!obj || modelador->modo == MODO_OBJETO) {
        return;
    }

    const Malha *malha = &obj->malha;
    Matriz4 mvp = matriz4_multiplicar(objeto_matriz_modelo(obj), vp);
    const float plano_próximo = modelador->câmara.plano_próximo;
    const int32_t larg_vp = (int32_t)viewport_largura_útil(tela);
    const float meia_largura = (float)larg_vp * 0.5f;
    const float meia_altura = (float)tela->altura * 0.5f;
    const bool raio_x = (modelador->modo_visualização == VISTA_ARAME) || (modelador->modo_visualização == VISTA_RAIO_X);

    if (modelador->modo == MODO_VÉRTICE) {
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            Vértice v = malha->vértices[i];
            Vetor4 clip = matriz4_multiplicar_vetor4(mvp, (Vetor4){ v.posição.x, v.posição.y, v.posição.z, 1.0f });
            if (clip.w <= plano_próximo) continue;

            float inv_w = 1.0f / clip.w;
            int32_t vx = (int32_t)(((clip.x * inv_w) + 1.0f) * meia_largura);
            int32_t vy = (int32_t)((1.0f - (clip.y * inv_w)) * meia_altura);
            float vz = raio_x ? 0.0f : matemática_máximo(0.0f, (clip.z * inv_w) - 0.0008f);
            Cor_RGBA cor_v = v.selecionado ? (Cor_RGBA){ .r = 255, .g = 140, .b = 0, .a = 255 } : (Cor_RGBA){ .r = 90, .g = 180, .b = 255, .a = 255 };

            for (int32_t dy = -2; dy <= 2; ++dy) {
                for (int32_t dx = -2; dx <= 2; ++dx) {
                    tela_desenhar_píxel_limite_x(tela, vx + dx, vy + dy, vz, cor_v, larg_vp);
                }
            }
        }
    } else if (modelador->modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            Aresta a = malha->arestas[i];
            Vetor3 p0 = malha->vértices[a.v0].posição;
            Vetor3 p1 = malha->vértices[a.v1].posição;
            Vetor4 c0 = matriz4_multiplicar_vetor4(mvp, (Vetor4){ p0.x, p0.y, p0.z, 1.0f });
            Vetor4 c1 = matriz4_multiplicar_vetor4(mvp, (Vetor4){ p1.x, p1.y, p1.z, 1.0f });
            if (c0.w <= plano_próximo || c1.w <= plano_próximo) continue;

            int32_t x0 = (int32_t)(((c0.x / c0.w) + 1.0f) * meia_largura);
            int32_t y0 = (int32_t)((1.0f - (c0.y / c0.w)) * meia_altura);
            float z0 = raio_x ? 0.0f : matemática_máximo(0.0f, (c0.z / c0.w) - 0.0008f);
            int32_t x1 = (int32_t)(((c1.x / c1.w) + 1.0f) * meia_largura);
            int32_t y1 = (int32_t)((1.0f - (c1.y / c1.w)) * meia_altura);
            float z1 = raio_x ? 0.0f : matemática_máximo(0.0f, (c1.z / c1.w) - 0.0008f);

            Cor_RGBA cor = a.selecionada ? (Cor_RGBA){ .r = 255, .g = 140, .b = 0, .a = 255 } : (Cor_RGBA){ .r = 90, .g = 180, .b = 255, .a = 255 };
            tela_desenhar_linha_z(tela, x0, y0, z0, x1, y1, z1, cor);
        }
    }
}

static void gizmo_obter_base_eixo(Eixo_Gizmo eixo, Vetor3 *u, Vetor3 *v) {
    if (eixo == EIXO_X) {
        *u = (Vetor3){ 0.0f, 1.0f, 0.0f };
        *v = (Vetor3){ 0.0f, 0.0f, 1.0f };
    } else if (eixo == EIXO_Y) {
        *u = (Vetor3){ 0.0f, 0.0f, 1.0f };
        *v = (Vetor3){ 1.0f, 0.0f, 0.0f };
    } else {
        *u = (Vetor3){ 1.0f, 0.0f, 0.0f };
        *v = (Vetor3){ 0.0f, 1.0f, 0.0f };
    }
}

static void renderizar_anel_gizmo(
    Tela *tela,
    Matriz4 vp,
    float plano_próximo,
    Vetor3 centro,
    Eixo_Gizmo eixo,
    float raio,
    Cor_RGBA cor
) {
    (void)plano_próximo;
    constexpr uint32_t segmentos = 36;
    const float passo = (float)(DOIS_PI / (double)segmentos);
    const uint32_t larg_vp = viewport_largura_útil(tela);
    Vetor3 u = { 0 }, v = { 0 };
    gizmo_obter_base_eixo(eixo, &u, &v);

    Vetor3 anterior = vetor3_somar(centro, vetor3_escalar(u, raio));
    for (uint32_t i = 1; i <= segmentos; ++i) {
        float ang = (float)i * passo;
        Vetor3 desl = vetor3_somar(
            vetor3_escalar(u, matemática_cosseno(ang) * raio),
            vetor3_escalar(v, matemática_seno(ang) * raio)
        );
        Vetor3 atual = vetor3_somar(centro, desl);

        Vetor4 c0 = matriz4_multiplicar_vetor4(vp, (Vetor4){ anterior.x, anterior.y, anterior.z, 1.0f });
        Vetor4 c1 = matriz4_multiplicar_vetor4(vp, (Vetor4){ atual.x, atual.y, atual.z, 1.0f });

        if (clip_segmento_homogéneo(&c0, &c1) && c0.w > ÉPSILON && c1.w > ÉPSILON) {
            int32_t x0 = (int32_t)(((c0.x / c0.w) + 1.0f) * 0.5f * (float)larg_vp);
            int32_t y0 = (int32_t)((1.0f - (c0.y / c0.w)) * 0.5f * (float)tela->altura);
            int32_t x1 = (int32_t)(((c1.x / c1.w) + 1.0f) * 0.5f * (float)larg_vp);
            int32_t y1 = (int32_t)((1.0f - (c1.y / c1.w)) * 0.5f * (float)tela->altura);

            if (x0 < (int32_t)larg_vp || x1 < (int32_t)larg_vp) {
                tela_desenhar_linha(tela, x0, y0, x1, y1, cor);
            }
        }
        anterior = atual;
    }
}

static void renderizar_ponta_seta_gizmo(
    Tela *tela,
    int32_t ox,
    int32_t oy,
    int32_t px,
    int32_t py,
    Cor_RGBA cor
) {
    float dx = (float)(px - ox);
    float dy = (float)(py - oy);
    float comp = matemática_raiz_quadrada(dx * dx + dy * dy);
    if (comp < 1e-4f) {
        tela_desenhar_retângulo_preenchido(tela, px - 3, py - 3, 7, 7, cor);
        return;
    }

    float ux = dx / comp;
    float uy = dy / comp;
    float nx = -uy;
    float ny = ux;

    int32_t bx = (int32_t)((float)px - ux * 10.0f);
    int32_t by = (int32_t)((float)py - uy * 10.0f);
    int32_t x_esq = (int32_t)((float)bx + nx * 4.5f);
    int32_t y_esq = (int32_t)((float)by + ny * 4.5f);
    int32_t x_dir = (int32_t)((float)bx - nx * 4.5f);
    int32_t y_dir = (int32_t)((float)by - ny * 4.5f);

    tela_desenhar_linha(tela, px, py, x_esq, y_esq, cor);
    tela_desenhar_linha(tela, px, py, x_dir, y_dir, cor);
    tela_desenhar_linha(tela, x_esq, y_esq, x_dir, y_dir, cor);
}

static void renderizar_gizmo(Tela *tela, const Modelador *modelador, Matriz4 vp) {
    const Estado_Gizmo *gizmo = &modelador->gizmo;
    if (!gizmo->visível) return;

    const float plano_próximo = modelador->câmara.plano_próximo;
    const int32_t larg_vp = (int32_t)viewport_largura_útil(tela);
    const Cor_RGBA cores[3] = {
        { .r = 230, .g = 60, .b = 60, .a = 255 },
        { .r = 60, .g = 220, .b = 80, .a = 255 },
        { .r = 70, .g = 130, .b = 240, .a = 255 }
    };
    const Cor_RGBA cor_destaque = { .r = 255, .g = 230, .b = 50, .a = 255 };

    if (modelador->ferramenta == FERRAMENTA_RODAR) {
        for (size_t eixo = 0; eixo < 3; ++eixo) {
            Eixo_Gizmo eixo_atual = (Eixo_Gizmo)(eixo + 1);
            bool destacado = (gizmo->eixo_ativo == eixo_atual) || (gizmo->eixo_sob_rato == eixo_atual);
            Cor_RGBA cor = destacado ? cor_destaque : cores[eixo];
            renderizar_anel_gizmo(tela, vp, plano_próximo, gizmo->origem, eixo_atual, gizmo->comprimento * 0.85f, cor);
        }
        return;
    }

    int32_t ox = 0, oy = 0;
    if (!ponto_3d_para_ecrã(vp, gizmo->origem, (uint32_t)larg_vp, tela->altura, &ox, &oy)) return;

    for (size_t eixo = 0; eixo < 3; ++eixo) {
        Eixo_Gizmo eixo_atual = (Eixo_Gizmo)(eixo + 1);
        Vetor3 ponta = vetor3_somar(gizmo->origem, vetor3_escalar(gizmo_direção_eixo(eixo_atual), gizmo->comprimento));
        int32_t px = 0, py = 0;
        if (!ponto_3d_para_ecrã(vp, ponta, (uint32_t)larg_vp, tela->altura, &px, &py)) continue;

        bool destacado = (gizmo->eixo_ativo == eixo_atual) || (gizmo->eixo_sob_rato == eixo_atual);
        Cor_RGBA cor = destacado ? cor_destaque : cores[eixo];
        tela_desenhar_linha(tela, ox, oy, px, py, cor);

        if (modelador->ferramenta == FERRAMENTA_ESCALAR) {
            for (int32_t dy = -4; dy <= 4; ++dy) {
                for (int32_t dx = -4; dx <= 4; ++dx) {
                    tela_desenhar_píxel_limite_x(tela, px + dx, py + dy, 0.0f, cor, larg_vp);
                }
            }
        } else {
            renderizar_ponta_seta_gizmo(tela, ox, oy, px, py, cor);
        }
    }
}

static size_t barra_superior_obter_botões(const Modelador *mod, Botão_Barra botões[16]) {
    const char *rótulo_vista = "VISTA: SÓL+AR";
    if (mod->modo_visualização == VISTA_SÓLIDO)       rótulo_vista = "VISTA: SÓLIDO";
    else if (mod->modo_visualização == VISTA_ARAME)   rótulo_vista = "VISTA: ARAME";
    else if (mod->modo_visualização == VISTA_RAIO_X)  rótulo_vista = "VISTA: RAIO-X";
    else if (mod->modo_visualização == VISTA_NORMAIS) rótulo_vista = "VISTA: NORMAIS";

    const char *rótulo_proj = mod->câmara.ortográfica ? "ORTO" : "PERSP";

    const char *rótulo_espelho = "ESPELHO: OFF";
    if (mod->espelho.ativo) {
        rótulo_espelho = (mod->espelho.eixo == EIXO_X) ? "ESPELHO: X"
                       : (mod->espelho.eixo == EIXO_Y ? "ESPELHO: Y" : "ESPELHO: Z");
    }

    const char *rótulo_atração = "IMÃ: OFF";
    if (mod->atração.ativo) {
        rótulo_atração = (mod->atração.modo == ATRAÇÃO_GRELHA) ? "IMÃ: GRELHA" : "IMÃ: VÉRT";
    }

    const struct { const char *rótulo; Ação_Barra ação; bool ativo; bool separador; } itens[] = {
        { "OBJETO",       AÇÃO_MODO_OBJETO,        mod->modo == MODO_OBJETO,             false },
        { "FACE",         AÇÃO_MODO_FACE,          mod->modo == MODO_FACE,               false },
        { "VÉRTICE",      AÇÃO_MODO_VÉRTICE,       mod->modo == MODO_VÉRTICE,            false },
        { "ARESTA",       AÇÃO_MODO_ARESTA,        mod->modo == MODO_ARESTA,             false },
        { "ESCULTURA",    AÇÃO_MODO_ESCULTURA,     mod->modo == MODO_ESCULTURA,          true  },
        { "MOVER",        AÇÃO_FERRAMENTA_MOVER,   mod->ferramenta == FERRAMENTA_MOVER,   false },
        { "RODAR",        AÇÃO_FERRAMENTA_RODAR,   mod->ferramenta == FERRAMENTA_RODAR,   false },
        { "ESCALAR",      AÇÃO_FERRAMENTA_ESCALAR, mod->ferramenta == FERRAMENTA_ESCALAR, true  },
        { rótulo_vista,   AÇÃO_ALTERNAR_VISTA,     false,                                false },
        { rótulo_proj,    AÇÃO_ALTERNAR_PROJEÇÃO,  mod->câmara.ortográfica,              false },
        { rótulo_espelho, AÇÃO_ALTERNAR_ESPELHO,   mod->espelho.ativo,                   false },
        { rótulo_atração, AÇÃO_ALTERNAR_ATRAÇÃO,   mod->atração.ativo,                   true  },
        { "+CUBO",        AÇÃO_ADICIONAR_CUBO,     false,                                false },
        { "+PLANO",       AÇÃO_ADICIONAR_PLANO,    false,                                false },
        { "+CILINDRO",    AÇÃO_ADICIONAR_CILINDRO, false,                                false },
        { "+ESFERA",      AÇÃO_ADICIONAR_ESFERA,   false,                                false }
    };

    size_t contagem = sizeof(itens) / sizeof(itens[0]);
    int32_t cursor_x = 8;

    for (size_t i = 0; i < contagem; ++i) {
        int32_t larg_texto = texto_largura_píxeis(itens[i].rótulo, 1);
        int32_t larg_botão = larg_texto + 14;

        botões[i] = (Botão_Barra){
            .x = cursor_x,
            .y = 4,
            .largura = larg_botão,
            .altura = ALTURA_BARRA_SUPERIOR - 8,
            .rótulo = itens[i].rótulo,
            .ação = itens[i].ação,
            .ativo = itens[i].ativo
        };
        cursor_x += larg_botão + (itens[i].separador ? 12 : 4);
    }
    return contagem;
}

static void renderizar_barra_superior(Tela *tela, const Modelador *mod) {
    tela_desenhar_retângulo_preenchido(tela, 0, 0, (int32_t)tela->largura, ALTURA_BARRA_SUPERIOR, (Cor_RGBA){ .r = 24, .g = 26, .b = 30, .a = 255 });
    tela_desenhar_linha(tela, 0, ALTURA_BARRA_SUPERIOR - 1, (int32_t)tela->largura - 1, ALTURA_BARRA_SUPERIOR - 1, (Cor_RGBA){ .r = 65, .g = 70, .b = 78, .a = 255 });

    Botão_Barra botões[16];
    size_t contagem = barra_superior_obter_botões(mod, botões);

    for (size_t i = 0; i < contagem; ++i) {
        Botão_Barra b = botões[i];
        bool sob_rato = ponto_dentro_caixa(mod->rato.x, mod->rato.y, b.x, b.y, b.x + b.largura - 1, b.y + b.altura - 1);

        Cor_RGBA fundo = b.ativo
            ? (Cor_RGBA){ .r = 215, .g = 120, .b = 35, .a = 255 }
            : (sob_rato ? (Cor_RGBA){ .r = 68, .g = 74, .b = 84, .a = 255 } : (Cor_RGBA){ .r = 44, .g = 48, .b = 55, .a = 255 });
        Cor_RGBA borda = b.ativo
            ? (Cor_RGBA){ .r = 255, .g = 185, .b = 80, .a = 255 }
            : (Cor_RGBA){ .r = 75, .g = 80, .b = 90, .a = 255 };
        Cor_RGBA cor_texto = b.ativo
            ? (Cor_RGBA){ .r = 255, .g = 255, .b = 255, .a = 255 }
            : (Cor_RGBA){ .r = 220, .g = 224, .b = 230, .a = 255 };

        tela_desenhar_retângulo_preenchido(tela, b.x, b.y, b.largura, b.altura, fundo);
        tela_desenhar_contorno_retângulo(tela, b.x, b.y, b.largura, b.altura, borda);
        tela_desenhar_texto(tela, b.x + 7, b.y + (b.altura - 7) / 2, b.rótulo, cor_texto, 1);
    }
}

static Ação_Barra barra_superior_verificar_clique(const Modelador *mod) {
    if (mod->rato.y < 0 || mod->rato.y >= ALTURA_BARRA_SUPERIOR) {
        return AÇÃO_NENHUMA;
    }

    Botão_Barra botões[16];
    size_t contagem = barra_superior_obter_botões(mod, botões);

    for (size_t i = 0; i < contagem; ++i) {
        Botão_Barra b = botões[i];
        if (ponto_dentro_caixa(mod->rato.x, mod->rato.y, b.x, b.y, b.x + b.largura - 1, b.y + b.altura - 1)) {
            return b.ação;
        }
    }
    return AÇÃO_NENHUMA;
}

static Objeto_3D *modelador_objeto_ativo(Modelador *mod) {
    if (!mod || mod->contagem_objetos == 0 || mod->índice_ativo >= mod->contagem_objetos) {
        return nullptr;
    }
    return &mod->objetos[mod->índice_ativo];
}

static void modelador_limpar_seleção_objetos(Modelador *mod) {
    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        mod->objetos[i].selecionado = false;
    }
}

static size_t texto_anexar(char *destino, size_t pos, size_t máximo, const char *origem) {
    if (!origem || máximo == 0) return pos;
    for (size_t i = 0; origem[i] != '\0' && pos + 1 < máximo; ++i) {
        destino[pos++] = origem[i];
    }
    destino[pos] = '\0';
    return pos;
}

static size_t texto_anexar_inteiro(char *destino, size_t pos, size_t máximo, size_t valor) {
    if (máximo == 0) return pos;

    char dígito_inverso[32];
    size_t contagem = 0;

    if (valor == 0) {
        dígito_inverso[contagem++] = '0';
    } else {
        while (valor > 0 && contagem < sizeof(dígito_inverso)) {
            dígito_inverso[contagem++] = (char)('0' + (valor % 10));
            valor /= 10;
        }
    }

    while (contagem > 0 && pos + 1 < máximo) {
        destino[pos++] = dígito_inverso[--contagem];
    }
    destino[pos] = '\0';
    return pos;
}

static size_t texto_anexar_float(char *destino, size_t pos, size_t máximo, float valor) {
    if (máximo == 0) return pos;
    if (valor < 0.0f) {
        if (valor > -0.005f) valor = 0.0f;
        else {
            pos = texto_anexar(destino, pos, máximo, "-");
            valor = -valor;
        }
    }
    int64_t centésimas = (int64_t)((double)valor * 100.0 + 0.5);
    size_t parte_inteira = (size_t)(centésimas / 100);
    size_t parte_decimal = (size_t)(centésimas % 100);

    pos = texto_anexar_inteiro(destino, pos, máximo, parte_inteira);
    pos = texto_anexar(destino, pos, máximo, ".");
    if (parte_decimal < 10) {
        pos = texto_anexar(destino, pos, máximo, "0");
    }
    return texto_anexar_inteiro(destino, pos, máximo, parte_decimal);
}

static Objeto_3D *modelador_adicionar_objeto(Modelador *mod, const char *nome_base) {
    if (mod->contagem_objetos >= mod->capacidade_objetos) {
        size_t nova_cap = mod->capacidade_objetos == 0 ? 8 : mod->capacidade_objetos * 2;
        size_t bytes = 0;
        if (ckd_mul(&bytes, nova_cap, sizeof(Objeto_3D))) {
            return nullptr;
        }
        Objeto_3D *novo_bloco = realloc(mod->objetos, bytes);
        if (!novo_bloco) {
            return nullptr;
        }
        mod->objetos = novo_bloco;
        mod->capacidade_objetos = nova_cap;
    }

    size_t idx = mod->contagem_objetos++;
    Objeto_3D *obj = &mod->objetos[idx];
    *obj = (Objeto_3D){
        .posição = { 0.0f, 0.0f, 0.0f },
        .rotação_rad = { 0.0f, 0.0f, 0.0f },
        .escala = { 1.0f, 1.0f, 1.0f },
        .selecionado = true,
        .visível = true
    };
    malha_inicializar(&obj->malha);

    size_t pos = texto_anexar(obj->nome, 0, sizeof(obj->nome), nome_base);
    pos = texto_anexar(obj->nome, pos, sizeof(obj->nome), "_");
    texto_anexar_inteiro(obj->nome, pos, sizeof(obj->nome), idx + 1);

    modelador_limpar_seleção_objetos(mod);
    obj->selecionado = true;
    mod->índice_ativo = idx;
    return obj;
}

static void modelador_libertar_objetos(Modelador *mod) {
    histórico_libertar(&mod->histórico);
    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        malha_libertar(&mod->objetos[i].malha);
    }
    free(mod->objetos);
    mod->objetos = nullptr;
    mod->contagem_objetos = 0;
    mod->capacidade_objetos = 0;
    mod->índice_ativo = 0;
}

static bool modelador_apagar_objetos_selecionados(Modelador *mod) {
    if (mod->contagem_objetos == 0) {
        return false;
    }

    size_t nova_contagem = 0;
    bool apagou = false;

    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        if (mod->objetos[i].selecionado) {
            malha_libertar(&mod->objetos[i].malha);
            apagou = true;
        } else {
            mod->objetos[nova_contagem++] = mod->objetos[i];
        }
    }

    if (!apagou) {
        return false;
    }

    mod->contagem_objetos = nova_contagem;
    if (nova_contagem > 0) {
        mod->índice_ativo = nova_contagem - 1;
        mod->objetos[mod->índice_ativo].selecionado = true;
    } else {
        mod->índice_ativo = 0;
    }
    return true;
}

static bool objeto_aplicar_transformação(Objeto_3D *obj) {
    if (!obj) {
        return false;
    }

    Matriz4 modelo = objeto_matriz_modelo(obj);
    for (size_t i = 0; i < obj->malha.contagem_vértices; ++i) {
        obj->malha.vértices[i].posição = transformar_ponto(modelo, obj->malha.vértices[i].posição);
    }

    obj->posição = (Vetor3){ 0.0f, 0.0f, 0.0f };
    obj->rotação_rad = (Vetor3){ 0.0f, 0.0f, 0.0f };
    obj->escala = (Vetor3){ 1.0f, 1.0f, 1.0f };

    malha_recalcular_normais(&obj->malha);
    return true;
}

static bool modelador_juntar_objetos_selecionados(Modelador *mod) {
    Objeto_3D *destino = modelador_objeto_ativo(mod);
    if (!destino || mod->contagem_objetos < 2) {
        return false;
    }

    size_t selecionados = 0;
    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        if (mod->objetos[i].selecionado) {
            selecionados++;
        }
    }
    if (selecionados < 2) {
        return false;
    }

    destino->selecionado = true;
    objeto_aplicar_transformação(destino);

    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        if (i == mod->índice_ativo || !mod->objetos[i].selecionado) {
            continue;
        }

        Objeto_3D *origem = &mod->objetos[i];
        Matriz4 mat_origem = objeto_matriz_modelo(origem);
        uint32_t deslocamento_v = (uint32_t)destino->malha.contagem_vértices;

        for (size_t v = 0; v < origem->malha.contagem_vértices; ++v) {
            Vértice novo_v = origem->malha.vértices[v];
            novo_v.posição = transformar_ponto(mat_origem, novo_v.posição);
            novo_v.selecionado = false;
            malha_adicionar_vértice(&destino->malha, novo_v, nullptr);
        }

        for (size_t t = 0; t < origem->malha.contagem_triângulos; ++t) {
            Triângulo novo_t = origem->malha.triângulos[t];
            novo_t.índices[0] += deslocamento_v;
            novo_t.índices[1] += deslocamento_v;
            novo_t.índices[2] += deslocamento_v;
            novo_t.selecionado = false;
            malha_adicionar_triângulo(&destino->malha, novo_t);
        }
    }

    destino->selecionado = false;
    modelador_apagar_objetos_selecionados(mod);
    destino = modelador_objeto_ativo(mod);
    if (destino) {
        destino->selecionado = true;
        malha_recalcular_normais(&destino->malha);
        malha_reconstruir_arestas(&destino->malha);
    }
    return true;
}

static void renderizar_pincel_escultura(Tela *tela, const Modelador *modelador, Matriz4 vp) {
    const Estado_Escultura *esc = &modelador->escultura;
    if (modelador->modo != MODO_ESCULTURA || !esc->centro_válido) {
        return;
    }

    Vetor3 n = vetor3_normalizar(esc->normal_mundo);
    Vetor3 ref = (matemática_absoluto(n.y) < 0.9f) ? (Vetor3){ 0.0f, 1.0f, 0.0f } : (Vetor3){ 1.0f, 0.0f, 0.0f };
    Vetor3 tangente = vetor3_normalizar(vetor3_produto_vetorial(ref, n));
    Vetor3 bitangente = vetor3_produto_vetorial(n, tangente);
    Vetor3 centro_elevado = vetor3_somar(esc->centro_mundo, vetor3_escalar(n, 0.008f));

    Cor_RGBA cor_anel = { .r = 80, .g = 210, .b = 255, .a = 255 };
    if (esc->pincel == PINCEL_SUAVIZAR) cor_anel = (Cor_RGBA){ .r = 110, .g = 235, .b = 140, .a = 255 };
    else if (esc->pincel == PINCEL_AGARRAR) cor_anel = (Cor_RGBA){ .r = 255, .g = 190, .b = 70, .a = 255 };

    const uint32_t segmentos = 32;
    Vetor3 anterior = { 0 };
    for (uint32_t i = 0; i <= segmentos; ++i) {
        float ang = (2.0f * (float)PI * (float)i) / (float)segmentos;
        Vetor3 desl = vetor3_somar(
            vetor3_escalar(tangente, matemática_cosseno(ang) * esc->raio),
            vetor3_escalar(bitangente, matemática_seno(ang) * esc->raio)
        );
        Vetor3 atual = vetor3_somar(centro_elevado, desl);
        if (i > 0) {
            tela_desenhar_segmento_3d(tela, vp, modelador->câmara.plano_próximo, anterior, atual, cor_anel);
        }
        anterior = atual;
    }
}

static float painel_obter_valor_campo(const Modelador *mod, Tipo_Campo_Painel campo) {
    const Objeto_3D *obj = modelador_objeto_ativo_const(mod);
    if (campo == CAMPO_ESCULTURA_RAIO) return mod->escultura.raio;
    if (campo == CAMPO_ESCULTURA_FORÇA) return mod->escultura.força;
    if (!obj) return 0.0f;

    switch (campo) {
        case CAMPO_POS_X: return obj->posição.x;
        case CAMPO_POS_Y: return obj->posição.y;
        case CAMPO_POS_Z: return obj->posição.z;
        case CAMPO_ROT_X: return obj->rotação_rad.x;
        case CAMPO_ROT_Y: return obj->rotação_rad.y;
        case CAMPO_ROT_Z: return obj->rotação_rad.z;
        case CAMPO_ESC_X: return obj->escala.x;
        case CAMPO_ESC_Y: return obj->escala.y;
        case CAMPO_ESC_Z: return obj->escala.z;
        default: return 0.0f;
    }
}

static void painel_aplicar_valor_campo(Modelador *mod, Tipo_Campo_Painel campo, float valor) {
    if (campo == CAMPO_ESCULTURA_RAIO) {
        mod->escultura.raio = matemática_limitar(valor, 0.05f, 5.0f);
        return;
    }
    if (campo == CAMPO_ESCULTURA_FORÇA) {
        mod->escultura.força = matemática_limitar(valor, 0.05f, 1.0f);
        return;
    }

    Objeto_3D *obj = modelador_objeto_ativo(mod);
    if (!obj) return;

    switch (campo) {
        case CAMPO_POS_X: obj->posição.x = valor; break;
        case CAMPO_POS_Y: obj->posição.y = valor; break;
        case CAMPO_POS_Z: obj->posição.z = valor; break;
        case CAMPO_ROT_X: obj->rotação_rad.x = valor; break;
        case CAMPO_ROT_Y: obj->rotação_rad.y = valor; break;
        case CAMPO_ROT_Z: obj->rotação_rad.z = valor; break;
        case CAMPO_ESC_X: obj->escala.x = matemática_limitar(valor, 0.01f, 100.0f); break;
        case CAMPO_ESC_Y: obj->escala.y = matemática_limitar(valor, 0.01f, 100.0f); break;
        case CAMPO_ESC_Z: obj->escala.z = matemática_limitar(valor, 0.01f, 100.0f); break;
        default: break;
    }
}

static void painel_desenhar_linha_vetor3(
    Tela *tela,
    const Aplicação *app,
    int32_t x_base,
    int32_t y,
    const char *rótulo,
    Tipo_Campo_Painel c_x,
    Tipo_Campo_Painel c_y,
    Tipo_Campo_Painel c_z
) {
    tela_desenhar_texto(tela, x_base, y + 5, rótulo, (Cor_RGBA){ .r = 185, .g = 192, .b = 204, .a = 255 }, 1);
    const Tipo_Campo_Painel campos[3] = { c_x, c_y, c_z };
    const char *eixos[3] = { "X:", "Y:", "Z:" };
    int32_t larg_campo = (LARGURA_PAINEL_LATERAL - 24) / 3;

    for (int32_t i = 0; i < 3; ++i) {
        int32_t cx = x_base + i * (larg_campo + 4);
        int32_t cy = y + 16;
        bool ativo = (app->edição_painel.campo_ativo == campos[i]);

        Cor_RGBA fundo = ativo ? (Cor_RGBA){ .r = 55, .g = 48, .b = 35, .a = 255 } : (Cor_RGBA){ .r = 38, .g = 42, .b = 48, .a = 255 };
        Cor_RGBA borda = ativo ? (Cor_RGBA){ .r = 255, .g = 175, .b = 60, .a = 255 } : (Cor_RGBA){ .r = 70, .g = 76, .b = 86, .a = 255 };

        tela_desenhar_retângulo_preenchido(tela, cx, cy, larg_campo, 18, fundo);
        tela_desenhar_contorno_retângulo(tela, cx, cy, larg_campo, 18, borda);

        char buf[32];
        size_t pos = texto_anexar(buf, 0, sizeof(buf), eixos[i]);
        if (ativo) {
            pos = texto_anexar(buf, pos, sizeof(buf), app->edição_painel.texto);
            texto_anexar(buf, pos, sizeof(buf), "_");
        } else {
            texto_anexar_float(buf, pos, sizeof(buf), painel_obter_valor_campo(&app->modelador, campos[i]));
        }
        tela_desenhar_texto(tela, cx + 4, cy + 5, buf, (Cor_RGBA){ .r = 235, .g = 238, .b = 245, .a = 255 }, 1);
    }
}

static void outliner_garantir_limites(Aplicação *app) {
    size_t total = app->modelador.contagem_objetos;
    constexpr size_t máx_visíveis = 6;
    if (total <= máx_visíveis) {
        app->deslocamento_outliner = 0;
    } else if (app->deslocamento_outliner > total - máx_visíveis) {
        app->deslocamento_outliner = total - máx_visíveis;
    }
}

static void outliner_iniciar_renomear(Aplicação *app, size_t índice) {
    if (índice >= app->modelador.contagem_objetos) return;
    app->índice_renomear_outliner = índice;
    app->comprimento_renomear = texto_anexar(
        app->texto_renomear,
        0,
        sizeof(app->texto_renomear),
        app->modelador.objetos[índice].nome
    );
    SDL_StartTextInput(app->janela);
}

static void outliner_terminar_renomear(Aplicação *app, bool confirmar) {
    if (app->índice_renomear_outliner == SIZE_MAX) return;
    if (confirmar && app->comprimento_renomear > 0 &&
        app->índice_renomear_outliner < app->modelador.contagem_objetos) {
        texto_anexar(
            app->modelador.objetos[app->índice_renomear_outliner].nome,
            0,
            sizeof(app->modelador.objetos[app->índice_renomear_outliner].nome),
            app->texto_renomear
        );
        histórico_registar(&app->modelador);
    }
    app->índice_renomear_outliner = SIZE_MAX;
    app->comprimento_renomear = 0;
    app->texto_renomear[0] = '\0';
    SDL_StopTextInput(app->janela);
}

static void renderizar_lista_outliner(Tela *tela, const Aplicação *app, int32_t x_in, int32_t y) {
    const Modelador *mod = &app->modelador;
    constexpr int32_t alt_lista = 132;
    constexpr size_t máx_itens = 6;
    int32_t larg_lista = LARGURA_PAINEL_LATERAL - 16;

    tela_desenhar_retângulo_preenchido(tela, x_in, y, larg_lista, alt_lista, (Cor_RGBA){ .r = 21, .g = 23, .b = 27, .a = 255 });
    tela_desenhar_contorno_retângulo(tela, x_in, y, larg_lista, alt_lista, (Cor_RGBA){ .r = 60, .g = 65, .b = 75, .a = 255 });

    size_t início = app->deslocamento_outliner;
    if (início > mod->contagem_objetos) início = 0;

    for (size_t linha = 0; linha < máx_itens && (início + linha) < mod->contagem_objetos; ++linha) {
        size_t i = início + linha;
        int32_t iy = y + 4 + (int32_t)linha * 20;
        bool ativo = (i == mod->índice_ativo);
        bool a_renomear = (i == app->índice_renomear_outliner);

        if (a_renomear) {
            tela_desenhar_retângulo_preenchido(tela, x_in + 2, iy, larg_lista - 10, 18, (Cor_RGBA){ .r = 55, .g = 48, .b = 35, .a = 255 });
            tela_desenhar_contorno_retângulo(tela, x_in + 2, iy, larg_lista - 10, 18, (Cor_RGBA){ .r = 255, .g = 175, .b = 60, .a = 255 });
        } else if (ativo) {
            tela_desenhar_retângulo_preenchido(tela, x_in + 2, iy, larg_lista - 10, 18, (Cor_RGBA){ .r = 65, .g = 52, .b = 35, .a = 255 });
        }

        const char *olho = mod->objetos[i].visível ? "[V]" : "[ ]";
        tela_desenhar_texto(tela, x_in + 6, iy + 5, olho, (Cor_RGBA){ .r = 140, .g = 200, .b = 255, .a = 255 }, 1);

        if (a_renomear) {
            char buf[72];
            size_t pos = texto_anexar(buf, 0, sizeof(buf), app->texto_renomear);
            texto_anexar(buf, pos, sizeof(buf), "_");
            tela_desenhar_texto(tela, x_in + 30, iy + 5, buf, (Cor_RGBA){ .r = 255, .g = 255, .b = 255, .a = 255 }, 1);
        } else {
            tela_desenhar_texto(tela, x_in + 30, iy + 5, mod->objetos[i].nome, (Cor_RGBA){ .r = 230, .g = 235, .b = 240, .a = 255 }, 1);
        }
    }

    if (mod->contagem_objetos > máx_itens) {
        int32_t pista_x = x_in + larg_lista - 6;
        int32_t pista_y = y + 3;
        int32_t pista_alt = alt_lista - 6;
        int32_t barra_alt = (int32_t)((máx_itens * (size_t)pista_alt) / mod->contagem_objetos);
        if (barra_alt < 12) barra_alt = 12;
        size_t máx_desl = mod->contagem_objetos - máx_itens;
        int32_t barra_y = pista_y + (int32_t)((início * (size_t)(pista_alt - barra_alt)) / máx_desl);
        tela_desenhar_retângulo_preenchido(tela, pista_x, barra_y, 4, barra_alt, (Cor_RGBA){ .r = 120, .g = 130, .b = 145, .a = 255 });
    }
}

static void modelador_notificar_estado(Modelador *mod, const char *texto) {
    if (!mod) return;
    texto_anexar(mod->mensagem_estado, 0, sizeof(mod->mensagem_estado), texto ? texto : "");
    mod->tempo_mensagem_ms = SDL_GetTicks();
}

static void barra_estado_contar_seleção(const Modelador *mod, size_t *selecionados, size_t *total) {
    *selecionados = 0;
    *total = 0;
    if (mod->modo == MODO_OBJETO) {
        *total = mod->contagem_objetos;
        for (size_t i = 0; i < mod->contagem_objetos; ++i) {
            if (mod->objetos[i].selecionado) (*selecionados)++;
        }
        return;
    }
    const Objeto_3D *ativo = modelador_objeto_ativo_const(mod);
    if (!ativo) return;
    const Malha *m = &ativo->malha;
    if (mod->modo == MODO_VÉRTICE) {
        *total = m->contagem_vértices;
        for (size_t i = 0; i < *total; ++i) if (m->vértices[i].selecionado) (*selecionados)++;
    } else if (mod->modo == MODO_ARESTA) {
        *total = m->contagem_arestas;
        for (size_t i = 0; i < *total; ++i) if (m->arestas[i].selecionada) (*selecionados)++;
    } else {
        *total = m->contagem_triângulos;
        for (size_t i = 0; i < *total; ++i) if (m->triângulos[i].selecionado) (*selecionados)++;
    }
}

static const char *barra_estado_obter_dica(const Aplicação *app) {
    const Modelador *mod = &app->modelador;
    if (mod->extrusão_interativa) {
        return "[RATO] MOVER  [X/Y/Z] EIXO  [0-9] VALOR  [LMB/ENTER] APLICAR  [RMB/ESC] CANCELAR";
    }
    if (app->entrada_numérica.ativo) {
        return "[0-9/./-] VALOR  [X/Y/Z] EIXO  [ENTER] CONFIRMAR  [ESC] CANCELAR";
    }
    if (mod->modo == MODO_OBJETO) {
        return "[G/T/X] TRANSF  [TAB] EDITAR  [F1-F4] ADICIONAR  [CTRL+D] DUPLICAR  [DEL] APAGAR";
    }
    if (mod->modo == MODO_ESCULTURA) {
        return "[LMB] ESCULPIR  [CTRL] INVERTER  [SHIFT] SUAVIZAR  [Q/W/H] PINCÉIS  [[/]] RAIO";
    }
    if (mod->modo == MODO_FACE) {
        return "[E] EXTRUDIR  [I] INSERIR  [F] PREENCHER  [D] SUBDIVIDIR  [M] FUNDIR  [1-5] MODOS";
    }
    return "[G/T/X] TRANSF  [F] PREENCHER  [M] FUNDIR  [C] COLAPSAR  [BACKSPACE] DISSOLVER";
}

static void renderizar_barra_estado(Tela *tela, const Aplicação *app) {
    const Modelador *mod = &app->modelador;
    if (tela->altura <= (uint32_t)(ALTURA_BARRA_SUPERIOR + ALTURA_BARRA_ESTADO)) return;

    int32_t y0 = (int32_t)tela->altura - ALTURA_BARRA_ESTADO;
    tela_desenhar_retângulo_preenchido(tela, 0, y0, (int32_t)tela->largura, ALTURA_BARRA_ESTADO, (Cor_RGBA){ .r = 22, .g = 24, .b = 28, .a = 255 });
    tela_desenhar_linha(tela, 0, y0, (int32_t)tela->largura - 1, y0, (Cor_RGBA){ .r = 65, .g = 70, .b = 78, .a = 255 });

    const char *nomes_modo[] = { "OBJETO", "VÉRTICE", "FACE", "ARESTA", "ESCULTURA" };
    char esq[48];
    size_t pos = texto_anexar(esq, 0, sizeof(esq), "MODO: ");
    texto_anexar(esq, pos, sizeof(esq), nomes_modo[mod->modo]);
    tela_desenhar_texto(tela, 8, y0 + 7, esq, (Cor_RGBA){ .r = 255, .g = 175, .b = 65, .a = 255 }, 1);

    const char *dica = barra_estado_obter_dica(app);
    if (mod->mensagem_estado[0] != '\0' && (SDL_GetTicks() - mod->tempo_mensagem_ms) < 3500) {
        dica = mod->mensagem_estado;
    }
    tela_desenhar_texto(tela, 130, y0 + 7, dica, (Cor_RGBA){ .r = 210, .g = 215, .b = 222, .a = 255 }, 1);

    size_t sel = 0, tot = 0;
    barra_estado_contar_seleção(mod, &sel, &tot);
    const char *nomes_elem[] = { "OBJETOS", "VÉRTICES", "FACES", "ARESTAS", "VÉRTICES" };
    char dir[64];
    pos = texto_anexar(dir, 0, sizeof(dir), nomes_elem[mod->modo]);
    pos = texto_anexar(dir, pos, sizeof(dir), ": ");
    pos = texto_anexar_inteiro(dir, pos, sizeof(dir), sel);
    pos = texto_anexar(dir, pos, sizeof(dir), "/");
    texto_anexar_inteiro(dir, pos, sizeof(dir), tot);

    int32_t larg_dir = texto_largura_píxeis(dir, 1);
    tela_desenhar_texto(tela, (int32_t)tela->largura - larg_dir - 10, y0 + 7, dir, (Cor_RGBA){ .r = 165, .g = 172, .b = 185, .a = 255 }, 1);
}

static void renderizar_painel_lateral(Tela *tela, const Aplicação *app) {
    const Modelador *mod = &app->modelador;
    int32_t x0 = (int32_t)viewport_largura_útil(tela);
    int32_t y0 = ALTURA_BARRA_SUPERIOR;
    int32_t alt = (int32_t)tela->altura - y0 - ALTURA_BARRA_ESTADO;
    if (x0 >= (int32_t)tela->largura || alt <= 0) return;

    tela_desenhar_retângulo_preenchido(tela, x0, y0, LARGURA_PAINEL_LATERAL, alt, (Cor_RGBA){ .r = 27, .g = 30, .b = 35, .a = 255 });
    tela_desenhar_linha(tela, x0, y0, x0, y0 + alt - 1, (Cor_RGBA){ .r = 65, .g = 70, .b = 78, .a = 255 });

    int32_t x_in = x0 + 8;
    int32_t y = y0 + 8;

    tela_desenhar_texto(tela, x_in, y, "CENA (OBJETOS)", (Cor_RGBA){ .r = 255, .g = 180, .b = 70, .a = 255 }, 1);
    y += 14;
    renderizar_lista_outliner(tela, app, x_in, y);
    y += 132 + 12;

    tela_desenhar_texto(tela, x_in, y, "PROPRIEDADES", (Cor_RGBA){ .r = 255, .g = 180, .b = 70, .a = 255 }, 1);
    y += 14;

    if (modelador_objeto_ativo_const(mod)) {
        painel_desenhar_linha_vetor3(tela, app, x_in, y, "POSIÇÃO", CAMPO_POS_X, CAMPO_POS_Y, CAMPO_POS_Z);
        y += 40;
        painel_desenhar_linha_vetor3(tela, app, x_in, y, "ROTAÇÃO (RAD)", CAMPO_ROT_X, CAMPO_ROT_Y, CAMPO_ROT_Z);
        y += 40;
        painel_desenhar_linha_vetor3(tela, app, x_in, y, "ESCALA", CAMPO_ESC_X, CAMPO_ESC_Y, CAMPO_ESC_Z);
        y += 46;

        tela_desenhar_texto(tela, x_in, y, "COR FACE / OBJETO", (Cor_RGBA){ .r = 185, .g = 192, .b = 204, .a = 255 }, 1);
        y += 14;
        const Cor_RGBA paleta[6] = {
            { .r = 185, .g = 190, .b = 200, .a = 255 },
            { .r = 215, .g = 75,  .b = 75,  .a = 255 },
            { .r = 75,  .g = 185, .b = 95,  .a = 255 },
            { .r = 70,  .g = 135, .b = 225, .a = 255 },
            { .r = 230, .g = 180, .b = 60,  .a = 255 },
            { .r = 175, .g = 95,  .b = 210, .a = 255 }
        };
        for (int32_t c = 0; c < 6; ++c) {
            int32_t bx = x_in + c * 38;
            tela_desenhar_retângulo_preenchido(tela, bx, y, 32, 20, paleta[c]);
            tela_desenhar_contorno_retângulo(tela, bx, y, 32, 20, (Cor_RGBA){ .r = 90, .g = 95, .b = 105, .a = 255 });
        }
        y += 30;
    }

    tela_desenhar_texto(tela, x_in, y, "ESCULTURA", (Cor_RGBA){ .r = 255, .g = 180, .b = 70, .a = 255 }, 1);
    y += 14;
    const Tipo_Campo_Painel campos_esc[2] = { CAMPO_ESCULTURA_RAIO, CAMPO_ESCULTURA_FORÇA };
    const char *nomes_esc[2] = { "RAIO:", "FORÇA:" };
    int32_t larg_esc = (LARGURA_PAINEL_LATERAL - 20) / 2;

    for (int32_t i = 0; i < 2; ++i) {
        int32_t cx = x_in + i * (larg_esc + 4);
        bool ativo = (app->edição_painel.campo_ativo == campos_esc[i]);
        Cor_RGBA fundo = ativo ? (Cor_RGBA){ .r = 55, .g = 48, .b = 35, .a = 255 } : (Cor_RGBA){ .r = 38, .g = 42, .b = 48, .a = 255 };
        Cor_RGBA borda = ativo ? (Cor_RGBA){ .r = 255, .g = 175, .b = 60, .a = 255 } : (Cor_RGBA){ .r = 70, .g = 76, .b = 86, .a = 255 };

        tela_desenhar_retângulo_preenchido(tela, cx, y, larg_esc, 18, fundo);
        tela_desenhar_contorno_retângulo(tela, cx, y, larg_esc, 18, borda);

        char buf[32];
        size_t pos = texto_anexar(buf, 0, sizeof(buf), nomes_esc[i]);
        if (ativo) {
            pos = texto_anexar(buf, pos, sizeof(buf), app->edição_painel.texto);
            texto_anexar(buf, pos, sizeof(buf), "_");
        } else {
            texto_anexar_float(buf, pos, sizeof(buf), painel_obter_valor_campo(mod, campos_esc[i]));
        }
        tela_desenhar_texto(tela, cx + 4, y + 5, buf, (Cor_RGBA){ .r = 235, .g = 238, .b = 245, .a = 255 }, 1);
    }
}

static void painel_aplicar_cor_seleção(Aplicação *app, Cor_RGBA cor) {
    Modelador *mod = &app->modelador;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (!ativo) return;

    bool aplicou_seleção = false;
    if (mod->modo == MODO_FACE) {
        for (size_t i = 0; i < ativo->malha.contagem_triângulos; ++i) {
            if (ativo->malha.triângulos[i].selecionado) {
                ativo->malha.triângulos[i].cor = cor;
                aplicou_seleção = true;
            }
        }
    }
    if (!aplicou_seleção) {
        for (size_t i = 0; i < ativo->malha.contagem_triângulos; ++i) {
            ativo->malha.triângulos[i].cor = cor;
        }
    }
    histórico_registar(mod);
}

static bool outliner_verificar_clique(Aplicação *app, int32_t rx, int32_t ry, int32_t x_in, int32_t y) {
    Modelador *mod = &app->modelador;
    outliner_garantir_limites(app);
    size_t início = app->deslocamento_outliner;

    for (size_t linha = 0; linha < 6 && (início + linha) < mod->contagem_objetos; ++linha) {
        size_t i = início + linha;
        int32_t iy = y + 4 + (int32_t)linha * 20;
        if (!ponto_dentro_caixa(rx, ry, x_in + 2, iy, x_in + LARGURA_PAINEL_LATERAL - 18, iy + 17)) {
            continue;
        }

        if (rx <= x_in + 28) {
            outliner_terminar_renomear(app, true);
            mod->objetos[i].visível = !mod->objetos[i].visível;
            histórico_registar(mod);
            return true;
        }

        if (app->índice_renomear_outliner != i) {
            outliner_terminar_renomear(app, true);
            modelador_limpar_seleção_objetos(mod);
            mod->objetos[i].selecionado = true;
            mod->índice_ativo = i;

            uint64_t agora = SDL_GetTicks();
            if (app->último_índice_clicado_outliner == i && (agora - app->último_clique_outliner_ms) <= 400) {
                outliner_iniciar_renomear(app, i);
            }
            app->último_clique_outliner_ms = agora;
            app->último_índice_clicado_outliner = i;
        }
        return true;
    }
    return false;
}

static bool painel_lateral_verificar_clique(Aplicação *app) {
    Modelador *mod = &app->modelador;
    int32_t x0 = (int32_t)viewport_largura_útil(&mod->tela);
    if (mod->rato.x < x0 || mod->rato.y < ALTURA_BARRA_SUPERIOR) {
        app->edição_painel.campo_ativo = CAMPO_NENHUM;
        outliner_terminar_renomear(app, true);
        return false;
    }

    int32_t rx = mod->rato.x;
    int32_t ry = mod->rato.y;
    int32_t x_in = x0 + 8;
    int32_t y = ALTURA_BARRA_SUPERIOR + 22;

    if (outliner_verificar_clique(app, rx, ry, x_in, y)) {
        app->edição_painel.campo_ativo = CAMPO_NENHUM;
        return true;
    }

    outliner_terminar_renomear(app, true);
    y += 144 + 14;
    const Tipo_Campo_Painel grupos[3][3] = {
        { CAMPO_POS_X, CAMPO_POS_Y, CAMPO_POS_Z },
        { CAMPO_ROT_X, CAMPO_ROT_Y, CAMPO_ROT_Z },
        { CAMPO_ESC_X, CAMPO_ESC_Y, CAMPO_ESC_Z }
    };
    int32_t larg_campo = (LARGURA_PAINEL_LATERAL - 24) / 3;

    if (modelador_objeto_ativo(mod)) {
        for (int32_t g = 0; g < 3; ++g) {
            int32_t cy = y + g * 40 + 16;
            for (int32_t c = 0; c < 3; ++c) {
                int32_t cx = x_in + c * (larg_campo + 4);
                if (ponto_dentro_caixa(rx, ry, cx, cy, cx + larg_campo - 1, cy + 17)) {
                    app->edição_painel.campo_ativo = grupos[g][c];
                    app->edição_painel.comprimento = 0;
                    app->edição_painel.texto[0] = '\0';
                    return true;
                }
            }
        }
        y += 126 + 14;

        const Cor_RGBA paleta[6] = {
            { .r = 185, .g = 190, .b = 200, .a = 255 },
            { .r = 215, .g = 75,  .b = 75,  .a = 255 },
            { .r = 75,  .g = 185, .b = 95,  .a = 255 },
            { .r = 70,  .g = 135, .b = 225, .a = 255 },
            { .r = 230, .g = 180, .b = 60,  .a = 255 },
            { .r = 175, .g = 95,  .b = 210, .a = 255 }
        };
        for (int32_t c = 0; c < 6; ++c) {
            int32_t bx = x_in + c * 38;
            if (ponto_dentro_caixa(rx, ry, bx, y, bx + 31, y + 19)) {
                painel_aplicar_cor_seleção(app, paleta[c]);
                app->edição_painel.campo_ativo = CAMPO_NENHUM;
                return true;
            }
        }
        y += 30;
    }

    y += 14;
    const Tipo_Campo_Painel campos_esc[2] = { CAMPO_ESCULTURA_RAIO, CAMPO_ESCULTURA_FORÇA };
    int32_t larg_esc = (LARGURA_PAINEL_LATERAL - 20) / 2;
    for (int32_t i = 0; i < 2; ++i) {
        int32_t cx = x_in + i * (larg_esc + 4);
        if (ponto_dentro_caixa(rx, ry, cx, y, cx + larg_esc - 1, y + 17)) {
            app->edição_painel.campo_ativo = campos_esc[i];
            app->edição_painel.comprimento = 0;
            app->edição_painel.texto[0] = '\0';
            return true;
        }
    }

    app->edição_painel.campo_ativo = CAMPO_NENHUM;
    return true;
}

static bool painel_lateral_processar_tecla(Aplicação *app, SDL_KeyboardEvent tecla) {
    Edição_Painel *ep = &app->edição_painel;
    if (ep->campo_ativo == CAMPO_NENHUM) return false;

    if (tecla.key == SDLK_ESCAPE) {
        ep->campo_ativo = CAMPO_NENHUM;
        return true;
    }

    if (tecla.key == SDLK_RETURN || tecla.key == SDLK_KP_ENTER) {
        const char *cursor = ep->texto;
        float valor = 0.0f;
        if (ler_float_manual(&cursor, &valor)) {
            Tipo_Campo_Painel campo = ep->campo_ativo;
            painel_aplicar_valor_campo(&app->modelador, campo, valor);
            if (campo != CAMPO_ESCULTURA_RAIO && campo != CAMPO_ESCULTURA_FORÇA) {
                histórico_registar(&app->modelador);
            }
        }
        ep->campo_ativo = CAMPO_NENHUM;
        return true;
    }

    if (tecla.key == SDLK_BACKSPACE) {
        if (ep->comprimento > 0) ep->texto[--ep->comprimento] = '\0';
        return true;
    }

    char c = '\0';
    if (tecla.key >= SDLK_0 && tecla.key <= SDLK_9) c = (char)('0' + (tecla.key - SDLK_0));
    else if (tecla.key >= SDLK_KP_1 && tecla.key <= SDLK_KP_9) c = (char)('1' + (tecla.key - SDLK_KP_1));
    else if (tecla.key == SDLK_KP_0) c = '0';
    else if ((tecla.key == SDLK_MINUS || tecla.key == SDLK_KP_MINUS) && ep->comprimento == 0) c = '-';
    else if (tecla.key == SDLK_PERIOD || tecla.key == SDLK_KP_PERIOD || tecla.key == SDLK_COMMA) c = '.';

    if (c != '\0' && ep->comprimento + 1 < sizeof(ep->texto)) {
        ep->texto[ep->comprimento++] = c;
        ep->texto[ep->comprimento] = '\0';
    }
    return true;
}

static Eixo_Gizmo gizmo_detectar_eixo_sob_rato(const Modelador *modelador, Raio raio) {
    const Estado_Gizmo *gizmo = &modelador->gizmo;
    if (!gizmo->visível) return EIXO_NENHUM;

    const Eixo_Gizmo eixos[3] = { EIXO_X, EIXO_Y, EIXO_Z };
    Eixo_Gizmo melhor_eixo = EIXO_NENHUM;
    float menor_dist = 1e30f;

    if (modelador->ferramenta == FERRAMENTA_RODAR) {
        constexpr uint32_t segmentos = 36;
        const float passo = (float)(DOIS_PI / (double)segmentos);
        const float raio_anel = gizmo->comprimento * 0.85f;
        const float tol = gizmo->comprimento * 0.10f;

        for (int i = 0; i < 3; ++i) {
            Vetor3 u = { 0 }, v = { 0 };
            gizmo_obter_base_eixo(eixos[i], &u, &v);
            Vetor3 anterior = vetor3_somar(gizmo->origem, vetor3_escalar(u, raio_anel));

            for (uint32_t s = 1; s <= segmentos; ++s) {
                float ang = (float)s * passo;
                Vetor3 atual = vetor3_somar(gizmo->origem, vetor3_somar(
                    vetor3_escalar(u, matemática_cosseno(ang) * raio_anel),
                    vetor3_escalar(v, matemática_seno(ang) * raio_anel)
                ));
                float dist_raio = 0.0f;
                if (raio_interseta_segmento(raio, anterior, atual, tol, &dist_raio) && dist_raio < menor_dist) {
                    menor_dist = dist_raio;
                    melhor_eixo = eixos[i];
                }
                anterior = atual;
            }
        }
        return melhor_eixo;
    }

    float tol_reta = gizmo->comprimento * 0.12f;
    for (int i = 0; i < 3; ++i) {
        float dist_reta = 0.0f;
        float t = reta_ponto_mais_próximo_do_raio(gizmo->origem, gizmo_direção_eixo(eixos[i]), raio, &dist_reta);
        if (t >= 0.0f && t <= gizmo->comprimento && dist_reta < tol_reta) {
            tol_reta = dist_reta;
            melhor_eixo = eixos[i];
        }
    }
    return melhor_eixo;
}

static float atração_arredondar_passo(float valor, float passo) {
    if (passo <= ÉPSILON) return valor;
    float quociente = valor / passo;
    int64_t inteiro = (quociente >= 0.0f)
        ? (int64_t)(quociente + 0.5f)
        : (int64_t)(quociente - 0.5f);
    return (float)inteiro * passo;
}

static bool atração_encontrar_vértice_próximo(
    const Modelador *mod,
    Vetor3 referência_mundo,
    Eixo_Gizmo eixo_restrição,
    Vetor3 *vértice_mundo_saída
) {
    float menor_dist = mod->atração.raio_vértice;
    bool encontrou = false;
    Vetor3 melhor_ponto = referência_mundo;
    const Objeto_3D *ativo = modelador_objeto_ativo_const(mod);

    for (size_t o = 0; o < mod->contagem_objetos; ++o) {
        const Objeto_3D *obj = &mod->objetos[o];
        if (!obj->visível) continue;

        bool obj_em_movimento = (mod->modo == MODO_OBJETO) && obj->selecionado;
        if (obj_em_movimento) continue;

        bool verificar_sel_vértices = (mod->modo != MODO_OBJETO) && (obj == ativo);
        Matriz4 mat = objeto_matriz_modelo(obj);

        for (size_t v = 0; v < obj->malha.contagem_vértices; ++v) {
            if (verificar_sel_vértices && obj->malha.vértices[v].selecionado) {
                continue;
            }
            Vetor3 p_mundo = transformar_ponto(mat, obj->malha.vértices[v].posição);
            float dist = (eixo_restrição == EIXO_NENHUM)
                ? vetor3_comprimento(vetor3_subtrair(p_mundo, referência_mundo))
                : matemática_absoluto(vetor3_obter_eixo(p_mundo, eixo_restrição) - vetor3_obter_eixo(referência_mundo, eixo_restrição));

            if (dist < menor_dist) {
                menor_dist = dist;
                melhor_ponto = p_mundo;
                encontrou = true;
            }
        }
    }

    if (encontrou && vértice_mundo_saída) {
        *vértice_mundo_saída = melhor_ponto;
    }
    return encontrou;
}

static float atração_calcular_deslocamento_eixo(Modelador *mod, float deslocamento_bruto) {
    Configuração_Atração *atr = &mod->atração;
    Eixo_Gizmo eixo = mod->gizmo.eixo_ativo;
    Vetor3 dir = gizmo_direção_eixo(eixo);
    Vetor3 pos_bruta = vetor3_somar(mod->gizmo.origem_início_arrasto, vetor3_escalar(dir, deslocamento_bruto));

    bool ctrl_ativo = (SDL_GetModState() & SDL_KMOD_CTRL) != 0;
    bool usar_atração = atr->ativo ^ ctrl_ativo;
    atr->tem_alvo_visual = false;

    if (!usar_atração) {
        return deslocamento_bruto;
    }

    if (atr->modo == ATRAÇÃO_VÉRTICE) {
        Vetor3 alvo = { 0 };
        if (atração_encontrar_vértice_próximo(mod, pos_bruta, eixo, &alvo)) {
            atr->tem_alvo_visual = true;
            atr->alvo_mundo = alvo;
            float orig_eixo = vetor3_obter_eixo(mod->gizmo.origem_início_arrasto, eixo);
            float alvo_eixo = vetor3_obter_eixo(alvo, eixo);
            return alvo_eixo - orig_eixo;
        }
    }

    float coord_bruta = vetor3_obter_eixo(pos_bruta, eixo);
    float coord_atraída = atração_arredondar_passo(coord_bruta, atr->passo_grelha);
    Vetor3 alvo_grelha = vetor3_definir_eixo(pos_bruta, eixo, coord_atraída);
    atr->tem_alvo_visual = true;
    atr->alvo_mundo = alvo_grelha;
    return coord_atraída - vetor3_obter_eixo(mod->gizmo.origem_início_arrasto, eixo);
}

static void renderizar_indicador_atração(Tela *tela, const Modelador *mod, Matriz4 vp) {
    if (!mod->atração.tem_alvo_visual) return;

    int32_t larg_vp = (int32_t)viewport_largura_útil(tela);
    int32_t sx = 0, sy = 0;
    if (!ponto_3d_para_ecrã(vp, mod->atração.alvo_mundo, (uint32_t)larg_vp, tela->altura, &sx, &sy)) {
        return;
    }

    Cor_RGBA cor_alvo = (mod->atração.modo == ATRAÇÃO_VÉRTICE)
        ? (Cor_RGBA){ .r = 80, .g = 245, .b = 160, .a = 255 }
        : (Cor_RGBA){ .r = 255, .g = 225, .b = 75, .a = 255 };

    constexpr int32_t r = 6;
    for (int32_t i = -r; i <= r; ++i) {
        tela_desenhar_píxel_limite_x(tela, sx + i, sy - r, 0.0f, cor_alvo, larg_vp);
        tela_desenhar_píxel_limite_x(tela, sx + i, sy + r, 0.0f, cor_alvo, larg_vp);
        tela_desenhar_píxel_limite_x(tela, sx - r, sy + i, 0.0f, cor_alvo, larg_vp);
        tela_desenhar_píxel_limite_x(tela, sx + r, sy + i, 0.0f, cor_alvo, larg_vp);
    }
}

void modelador_renderizar_cena(Modelador *modelador) {
    Tela *tela = &modelador->tela;
    tela_limpar(tela, (Cor_RGBA){ .r = 32, .g = 35, .b = 40, .a = 255 });

    const Câmara *câmara = &modelador->câmara;
    uint32_t larg_vp = viewport_largura_útil(tela);
    float aspeto = (float)larg_vp / (float)tela->altura;
    Matriz4 vista = matriz4_olhar_para(câmara->posição, câmara->alvo, câmara->cima);
    Matriz4 projeção = câmara_matriz_projeção(câmara, aspeto);
    Matriz4 vp = matriz4_multiplicar(vista, projeção);

    renderizar_grelha(tela, vp, câmara->plano_próximo);
    renderizar_cena_objetos(tela, modelador, vp);

    if (modelador->modo_visualização == VISTA_NORMAIS) {
        renderizar_normais_malha(tela, modelador, vp);
    }
    renderizar_sobreposição_edição(tela, modelador, vp);
    renderizar_pincel_escultura(tela, modelador, vp);
    renderizar_gizmo(tela, modelador, vp);
    renderizar_indicador_atração(tela, modelador, vp);

    if (modelador->caixa_seleção.ativa) {
        tela_desenhar_retângulo_tracejado(
            tela,
            modelador->caixa_seleção.início_x,
            modelador->caixa_seleção.início_y,
            modelador->caixa_seleção.atual_x,
            modelador->caixa_seleção.atual_y,
            (Cor_RGBA){ .r = 255, .g = 200, .b = 60, .a = 255 }
        );
    }

    renderizar_barra_superior(tela, modelador);
}

static bool malha_calcular_centro_seleção(Malha *malha, Vetor3 *centro_saída) {
    bool *marcados = malha_obter_máscara_vértices_selecionados(malha);
    if (!marcados) {
        return false;
    }

    Vetor3 soma = { 0.0f, 0.0f, 0.0f };
    size_t contagem = 0;

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (marcados[i]) {
            soma = vetor3_somar(soma, malha->vértices[i].posição);
            contagem++;
        }
    }

    if (contagem == 0) {
        return false;
    }

    *centro_saída = vetor3_escalar(soma, 1.0f / (float)contagem);
    return true;
}

static bool modelador_calcular_centro_gizmo(Modelador *mod, Vetor3 *centro_saída) {
    if (mod->modo == MODO_OBJETO) {
        Vetor3 soma = { 0.0f, 0.0f, 0.0f };
        size_t contagem = 0;
        for (size_t i = 0; i < mod->contagem_objetos; ++i) {
            if (mod->objetos[i].selecionado && mod->objetos[i].visível) {
                soma = vetor3_somar(soma, mod->objetos[i].posição);
                contagem++;
            }
        }
        if (contagem == 0) return false;
        *centro_saída = vetor3_escalar(soma, 1.0f / (float)contagem);
        return true;
    }

    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (!ativo) return false;

    Vetor3 centro_local = { 0.0f, 0.0f, 0.0f };
    if (!malha_calcular_centro_seleção(&ativo->malha, &centro_local)) {
        return false;
    }
    *centro_saída = transformar_ponto(objeto_matriz_modelo(ativo), centro_local);
    return true;
}

static bool modelador_selecionar_objeto_raio(Modelador *mod, Raio raio, bool manter_seleção) {
    if (!manter_seleção) {
        modelador_limpar_seleção_objetos(mod);
    }

    size_t mais_próximo = SIZE_MAX;
    float menor_dist_mundo = 1e30f;

    for (size_t o = 0; o < mod->contagem_objetos; ++o) {
        Objeto_3D *obj = &mod->objetos[o];
        if (!obj->visível) continue;

        Raio raio_local = raio_para_espaço_local_objeto(obj, raio);
        float dist_local = 1e30f;
        if (malha_intersetar_raio_bvh(&obj->malha, raio_local, &dist_local, nullptr)) {
            Vetor3 impacto_local = vetor3_somar(raio_local.origem, vetor3_escalar(raio_local.direção, dist_local));
            Vetor3 impacto_mundo = transformar_ponto(objeto_matriz_modelo(obj), impacto_local);
            float dist_mundo = vetor3_comprimento(vetor3_subtrair(impacto_mundo, raio.origem));

            if (dist_mundo < menor_dist_mundo) {
                menor_dist_mundo = dist_mundo;
                mais_próximo = o;
            }
        }
    }

    if (mais_próximo != SIZE_MAX) {
        mod->objetos[mais_próximo].selecionado = manter_seleção ? !mod->objetos[mais_próximo].selecionado : true;
        if (mod->objetos[mais_próximo].selecionado) {
            mod->índice_ativo = mais_próximo;
        }
        return true;
    }
    return false;
}

static bool ponto_3d_para_ecrã_z(
    Matriz4 vp,
    Vetor3 ponto,
    float plano_próximo,
    uint32_t largura,
    uint32_t altura,
    int32_t *x_saída,
    int32_t *y_saída,
    float *z_saída
) {
    Vetor4 clip = matriz4_multiplicar_vetor4(vp, (Vetor4){ ponto.x, ponto.y, ponto.z, 1.0f });
    if (clip.w <= plano_próximo || clip.w <= ÉPSILON) {
        return false;
    }

    float inv_w = 1.0f / clip.w;
    float ndc_x = clip.x * inv_w;
    float ndc_y = clip.y * inv_w;
    float ndc_z = clip.z * inv_w;

    if (ndc_z < 0.0f || ndc_z > 1.0f) {
        return false;
    }

    *x_saída = (int32_t)((ndc_x + 1.0f) * 0.5f * (float)largura);
    *y_saída = (int32_t)((1.0f - ndc_y) * 0.5f * (float)altura);
    *z_saída = ndc_z;
    return true;
}

static bool ponto_ecrã_visível_seleção(
    const Modelador *modelador,
    int32_t sx,
    int32_t sy,
    float sz,
    int32_t mín_x,
    int32_t mín_y,
    int32_t máx_x,
    int32_t máx_y
) {
    uint32_t larg_vp = viewport_largura_útil(&modelador->tela);
    int32_t máx_y_vp = (int32_t)modelador->tela.altura - ALTURA_BARRA_ESTADO;
    if (sx < 0 || sy < ALTURA_BARRA_SUPERIOR || (uint32_t)sx >= larg_vp || sy >= máx_y_vp) {
        return false;
    }

    if (!ponto_dentro_caixa(sx, sy, mín_x, mín_y, máx_x, máx_y)) {
        return false;
    }

    bool modo_transparente = (modelador->modo_visualização == VISTA_ARAME) ||
                             (modelador->modo_visualização == VISTA_RAIO_X);
    if (modo_transparente) {
        return true;
    }

    size_t idx_z = (size_t)sy * (size_t)modelador->tela.largura + (size_t)sx;
    float z_buffer = modelador->tela.profundidade[idx_z];
    return sz <= (z_buffer + 0.0025f);
}

static bool raio_interseta_plano(Raio raio, Vetor3 ponto_plano, Vetor3 normal_plano, Vetor3 *ponto_saída);
static void entrada_numérica_iniciar(Aplicação *app, Ferramenta ferramenta, Eixo_Gizmo eixo_inicial);
static bool entrada_numérica_processar_tecla(Aplicação *app, SDL_KeyboardEvent tecla);

static void modelador_iniciar_extrusão_interativa(Modelador *mod) {
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (!ativo || mod->modo != MODO_FACE) return;

    Vetor3 soma_normal = { 0.0f, 0.0f, 0.0f };
    size_t sel = 0;
    for (size_t i = 0; i < ativo->malha.contagem_triângulos; ++i) {
        if (ativo->malha.triângulos[i].selecionado) {
            soma_normal = vetor3_somar(soma_normal, ativo->malha.triângulos[i].normal_face);
            sel++;
        }
    }
    if (sel == 0) {
        modelador_notificar_estado(mod, "SELECIONE PELO MENOS UMA FACE PARA EXTRUDIR");
        return;
    }

    malha_extrudir_faces_selecionadas(&ativo->malha, 0.0f);

    Vetor3 centro_local = { 0.0f, 0.0f, 0.0f };
    malha_calcular_centro_seleção(&ativo->malha, &centro_local);
    Vetor3 centro_mundo = transformar_ponto(objeto_matriz_modelo(ativo), centro_local);

    Vetor3 dir_normal = transformar_direção(objeto_matriz_rotação(ativo), soma_normal);
    if (vetor3_comprimento(dir_normal) <= ÉPSILON) {
        dir_normal = (Vetor3){ 0.0f, 1.0f, 0.0f };
    }

    mod->extrusão_interativa = true;
    mod->extrusão_direção_mundo = dir_normal;
    mod->extrusão_eixo_bloqueado = EIXO_NENHUM;
    mod->extrusão_desloc_aplicado = (Vetor3){ 0.0f, 0.0f, 0.0f };
    mod->extrusão_plano_normal = vetor3_normalizar(vetor3_subtrair(mod->câmara.posição, centro_mundo));

    uint32_t larg_vp = viewport_largura_útil(&mod->tela);
    Raio raio = câmara_gerar_raio(&mod->câmara, (float)mod->rato.x, (float)mod->rato.y, larg_vp, mod->tela.altura);
    if (!raio_interseta_plano(raio, centro_mundo, mod->extrusão_plano_normal, &mod->extrusão_ponto_início)) {
        mod->extrusão_ponto_início = centro_mundo;
    }
    modelador_notificar_estado(mod, "EXTRUSÃO INTERATIVA: ARRASTE O RATO OU DIGITE DISTÂNCIA");
}

static void modelador_atualizar_extrusão_interativa(Modelador *mod) {
    if (!mod->extrusão_interativa) return;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (!ativo) return;

    Vetor3 centro_local = { 0.0f, 0.0f, 0.0f };
    malha_calcular_centro_seleção(&ativo->malha, &centro_local);
    Vetor3 centro_mundo = transformar_ponto(objeto_matriz_modelo(ativo), centro_local);

    uint32_t larg_vp = viewport_largura_útil(&mod->tela);
    Raio raio = câmara_gerar_raio(&mod->câmara, (float)mod->rato.x, (float)mod->rato.y, larg_vp, mod->tela.altura);
    Vetor3 ponto_atual = { 0.0f, 0.0f, 0.0f };
    if (!raio_interseta_plano(raio, centro_mundo, mod->extrusão_plano_normal, &ponto_atual)) return;

    Vetor3 delta_rato = vetor3_subtrair(ponto_atual, mod->extrusão_ponto_início);
    Vetor3 eixo = (mod->extrusão_eixo_bloqueado == EIXO_NENHUM)
        ? mod->extrusão_direção_mundo
        : gizmo_direção_eixo(mod->extrusão_eixo_bloqueado);

    float dist = vetor3_produto_escalar(delta_rato, eixo);
    bool ctrl_ativo = (SDL_GetModState() & SDL_KMOD_CTRL) != 0;
    if (mod->atração.ativo ^ ctrl_ativo) {
        dist = atração_arredondar_passo(dist, mod->atração.passo_grelha);
    }

    Vetor3 novo_desloc_mundo = vetor3_escalar(eixo, dist);
    Vetor3 passo_mundo = vetor3_subtrair(novo_desloc_mundo, mod->extrusão_desloc_aplicado);
    mod->extrusão_desloc_aplicado = novo_desloc_mundo;

    Vetor3 orig_local = transformar_ponto_inverso_objeto(ativo, (Vetor3){ 0.0f, 0.0f, 0.0f });
    Vetor3 dest_local = transformar_ponto_inverso_objeto(ativo, passo_mundo);
    Vetor3 passo_local = vetor3_subtrair(dest_local, orig_local);

    malha_mover_seleção(&ativo->malha, passo_local, mod->espelho);
}

static void modelador_finalizar_extrusão_interativa(Modelador *mod, bool confirmar) {
    if (!mod->extrusão_interativa) return;
    mod->extrusão_interativa = false;
    mod->extrusão_eixo_bloqueado = EIXO_NENHUM;

    if (confirmar) {
        histórico_registar(mod);
        modelador_notificar_estado(mod, "EXTRUSÃO APLICADA");
    } else {
        size_t índice = (mod->histórico.início + mod->histórico.atual) % MÁXIMO_HISTÓRICO;
        estado_cena_aplicar(&mod->histórico.estados[índice], mod);
        modelador_notificar_estado(mod, "EXTRUSÃO CANCELADA");
    }
}

static void selecionar_elementos_malha_caixa(
    Modelador *modelador,
    Objeto_3D *ativo,
    Matriz4 mvp,
    int32_t mín_x,
    int32_t mín_y,
    int32_t máx_x,
    int32_t máx_y
) {
    Malha *malha = &ativo->malha;
    uint32_t larg_vp = viewport_largura_útil(&modelador->tela);
    float próximo = modelador->câmara.plano_próximo;

    if (modelador->modo == MODO_VÉRTICE) {
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            int32_t sx = 0, sy = 0;
            float sz = 0.0f;
            if (ponto_3d_para_ecrã_z(mvp, malha->vértices[i].posição, próximo, larg_vp, modelador->tela.altura, &sx, &sy, &sz) &&
                ponto_ecrã_visível_seleção(modelador, sx, sy, sz, mín_x, mín_y, máx_x, máx_y)) {
                malha->vértices[i].selecionado = true;
            }
        }
    } else if (modelador->modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            Vetor3 meio = vetor3_escalar(vetor3_somar(malha->vértices[malha->arestas[i].v0].posição, malha->vértices[malha->arestas[i].v1].posição), 0.5f);
            int32_t sx = 0, sy = 0;
            float sz = 0.0f;
            if (ponto_3d_para_ecrã_z(mvp, meio, próximo, larg_vp, modelador->tela.altura, &sx, &sy, &sz) &&
                ponto_ecrã_visível_seleção(modelador, sx, sy, sz, mín_x, mín_y, máx_x, máx_y)) {
                malha->arestas[i].selecionada = true;
            }
        }
    } else if (modelador->modo == MODO_FACE) {
        for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
            Vetor3 v0 = malha->vértices[malha->triângulos[i].índices[0]].posição;
            Vetor3 v1 = malha->vértices[malha->triângulos[i].índices[1]].posição;
            Vetor3 v2 = malha->vértices[malha->triângulos[i].índices[2]].posição;
            Vetor3 centro = vetor3_escalar(vetor3_somar(vetor3_somar(v0, v1), v2), 1.0f / 3.0f);
            int32_t sx = 0, sy = 0;
            float sz = 0.0f;
            if (ponto_3d_para_ecrã_z(mvp, centro, próximo, larg_vp, modelador->tela.altura, &sx, &sy, &sz) &&
                ponto_ecrã_visível_seleção(modelador, sx, sy, sz, mín_x, mín_y, máx_x, máx_y)) {
                malha->triângulos[i].selecionado = true;
            }
        }
    }
}

void modelador_aplicar_seleção_caixa(Modelador *modelador) {
    Caixa_Seleção *caixa = &modelador->caixa_seleção;
    int32_t larg_vp = (int32_t)viewport_largura_útil(&modelador->tela);

    int32_t mín_x = caixa->início_x < caixa->atual_x ? caixa->início_x : caixa->atual_x;
    int32_t máx_x = caixa->início_x > caixa->atual_x ? caixa->início_x : caixa->atual_x;
    int32_t mín_y = caixa->início_y < caixa->atual_y ? caixa->início_y : caixa->atual_y;
    int32_t máx_y = caixa->início_y > caixa->atual_y ? caixa->início_y : caixa->atual_y;

    if (mín_x < 0) mín_x = 0;
    if (máx_x >= larg_vp) máx_x = larg_vp - 1;
    if (mín_y < ALTURA_BARRA_SUPERIOR) mín_y = ALTURA_BARRA_SUPERIOR;
    if (máx_y >= (int32_t)modelador->tela.altura) máx_y = (int32_t)modelador->tela.altura - 1;

    if ((máx_x - mín_x) < 4 && (máx_y - mín_y) < 4) return;

    float aspeto = (float)larg_vp / (float)modelador->tela.altura;
    Matriz4 vista = matriz4_olhar_para(modelador->câmara.posição, modelador->câmara.alvo, modelador->câmara.cima);
    Matriz4 proj = câmara_matriz_projeção(&modelador->câmara, aspeto);
    Matriz4 vp = matriz4_multiplicar(vista, proj);

    if (modelador->modo == MODO_OBJETO) {
        if (!modelador->rato.shift_pressionado) modelador_limpar_seleção_objetos(modelador);
        float próximo = modelador->câmara.plano_próximo;
        for (size_t o = 0; o < modelador->contagem_objetos; ++o) {
            Objeto_3D *obj = &modelador->objetos[o];
            if (!obj->visível) continue;
            Matriz4 mvp = matriz4_multiplicar(objeto_matriz_modelo(obj), vp);
            for (size_t v = 0; v < obj->malha.contagem_vértices; ++v) {
                int32_t sx = 0, sy = 0;
                float sz = 0.0f;
                if (ponto_3d_para_ecrã_z(mvp, obj->malha.vértices[v].posição, próximo, (uint32_t)larg_vp, modelador->tela.altura, &sx, &sy, &sz) &&
                    ponto_ecrã_visível_seleção(modelador, sx, sy, sz, mín_x, mín_y, máx_x, máx_y)) {
                    obj->selecionado = true;
                    modelador->índice_ativo = o;
                    break;
                }
            }
        }
        return;
    }

    Objeto_3D *ativo = modelador_objeto_ativo(modelador);
    if (!ativo) return;

    Matriz4 mvp = matriz4_multiplicar(objeto_matriz_modelo(ativo), vp);
    if (!modelador->rato.shift_pressionado) malha_limpar_seleção(&ativo->malha);
    selecionar_elementos_malha_caixa(modelador, ativo, mvp, mín_x, mín_y, máx_x, máx_y);
}

static void modelador_aplicar_gizmo_objetos(Modelador *mod, float delta_t, float t_atual) {
    Estado_Gizmo *gizmo = &mod->gizmo;
    Vetor3 dir = gizmo_direção_eixo(gizmo->eixo_ativo);

    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        Objeto_3D *obj = &mod->objetos[i];
        if (!obj->selecionado) continue;

        if (mod->ferramenta == FERRAMENTA_RODAR) {
            float ângulo = delta_t * 2.5f;
            if (gizmo->eixo_ativo == EIXO_X) obj->rotação_rad.x += ângulo;
            else if (gizmo->eixo_ativo == EIXO_Y) obj->rotação_rad.y += ângulo;
            else if (gizmo->eixo_ativo == EIXO_Z) obj->rotação_rad.z += ângulo;
        } else if (mod->ferramenta == FERRAMENTA_ESCALAR) {
            float fator = matemática_limitar(1.0f + (delta_t / gizmo->comprimento), 0.05f, 5.0f);
            if (gizmo->eixo_ativo == EIXO_X) obj->escala.x *= fator;
            else if (gizmo->eixo_ativo == EIXO_Y) obj->escala.y *= fator;
            else if (gizmo->eixo_ativo == EIXO_Z) obj->escala.z *= fator;
        } else {
            obj->posição = vetor3_somar(obj->posição, vetor3_escalar(dir, delta_t));
        }
    }

    if (mod->ferramenta == FERRAMENTA_RODAR || mod->ferramenta == FERRAMENTA_ESCALAR) {
        gizmo->parâmetro_anterior = t_atual;
    } else {
        gizmo->origem = vetor3_somar(gizmo->origem, vetor3_escalar(dir, delta_t));
    }
}

/* ============================================================================
 * SECÇÃO 5: CÂMARA, INTERAÇÃO E CICLO PRINCIPAL (SDL3)
 * ============================================================================ */

void câmara_atualizar_órbita(Câmara *câmara, Estado_Rato rato) {
    const float sensibilidade_órbita = 0.007f;
    const float sensibilidade_zoom = 0.5f;
    const float sensibilidade_pan = 0.0015f;

    /* 1. Rodar em torno do alvo ao arrastar com o botão direito do rato */
    if (rato.botão_direito) {
        câmara->guinada_rad -= (float)rato.delta_x * sensibilidade_órbita;
        câmara->arfagem_rad += (float)rato.delta_y * sensibilidade_órbita;

        /* Limitar a arfagem a ~89 graus (1.55 rad) para evitar inversão no topo/base (gimbal lock) */
        const float limite_arfagem = (float)MEIO_PI - 0.02f;
        câmara->arfagem_rad = matemática_limitar(câmara->arfagem_rad, -limite_arfagem, limite_arfagem);
    }

    /* 2. Translação lateral (Pan) ao arrastar com o botão do meio do rato */
    if (rato.botão_meio) {
        Vetor3 frente = vetor3_subtrair(câmara->alvo, câmara->posição);
        float comprimento_frente = vetor3_comprimento(frente);

        if (comprimento_frente > ÉPSILON) {
            frente = vetor3_escalar(frente, 1.0f / comprimento_frente);
            Vetor3 direita = vetor3_normalizar(vetor3_produto_vetorial(frente, câmara->cima));
            Vetor3 cima_real = vetor3_produto_vetorial(direita, frente);

            float fator_escala = câmara->distância_órbita * sensibilidade_pan;
            Vetor3 deslocamento_x = vetor3_escalar(direita, -(float)rato.delta_x * fator_escala);
            Vetor3 deslocamento_y = vetor3_escalar(cima_real, (float)rato.delta_y * fator_escala);

            câmara->alvo = vetor3_somar(câmara->alvo, vetor3_somar(deslocamento_x, deslocamento_y));
        }
    }

    /* 3. Aproximar ou afastar com a roda do rato */
    if (rato.roda != 0.0f) {
        câmara->distância_órbita -= rato.roda * sensibilidade_zoom;
        câmara->distância_órbita = matemática_limitar(câmara->distância_órbita, 0.5f, 100.0f);
    }

    /* 4. Converter coordenadas esféricas (distância, guinada, arfagem) para cartesianas */
    float cos_arfagem = matemática_cosseno(câmara->arfagem_rad);
    float sin_arfagem = matemática_seno(câmara->arfagem_rad);
    float cos_guinada = matemática_cosseno(câmara->guinada_rad);
    float sin_guinada = matemática_seno(câmara->guinada_rad);

    Vetor3 deslocamento = {
        .x = câmara->distância_órbita * cos_arfagem * sin_guinada,
        .y = câmara->distância_órbita * sin_arfagem,
        .z = câmara->distância_órbita * cos_arfagem * cos_guinada
    };

    câmara->posição = vetor3_somar(câmara->alvo, deslocamento);
}


void câmara_inicializar(Câmara *câmara, Vetor3 alvo, float distância_órbita) {
    if (!câmara) {
        return;
    }

    *câmara = (Câmara){
        .posição = { 0.0f, 0.0f, distância_órbita },
        .alvo = alvo,
        .cima = { 0.0f, 1.0f, 0.0f },
        .fov_radianos = (float)(PI / 3.0), /* 60 graus em radianos */
        .plano_próximo = 0.1f,
        .plano_distante = 100.0f,
        .distância_órbita = matemática_limitar(distância_órbita, 0.5f, 100.0f),
        .guinada_rad = 0.65f,
        .arfagem_rad = 0.45f
    };

    /* Calcula a posição 3D exata correspondente à guinada, arfagem e distância */
    câmara_atualizar_órbita(câmara, (Estado_Rato){ 0 });
}

void malha_limpar_seleção(Malha *malha) {
    if (!malha) {
        return;
    }

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        malha->vértices[i].selecionado = false;
    }
    for (size_t i = 0; i < malha->contagem_arestas; ++i) {
        malha->arestas[i].selecionada = false;
    }
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        malha->triângulos[i].selecionado = false;
    }
}

Matriz4 câmara_matriz_projeção(const Câmara *câmara, float aspeto) {
    if (câmara->ortográfica) {
        float meia_altura = câmara->distância_órbita * matemática_tangente(câmara->fov_radianos * 0.5f);
        float meia_largura = meia_altura * aspeto;
        return matriz4_ortográfica(meia_largura, meia_altura, câmara->plano_próximo, câmara->plano_distante);
    }
    return matriz4_perspetiva(câmara->fov_radianos, aspeto, câmara->plano_próximo, câmara->plano_distante);
}

void câmara_definir_vista_rápida(Câmara *câmara, Vista_Rápida vista) {
    if (!câmara) return;
    const float limite_arfagem = (float)MEIO_PI - 0.02f;

    switch (vista) {
        case VISTA_RÁPIDA_FRENTE:   câmara->guinada_rad = 0.0f;            câmara->arfagem_rad = 0.0f; break;
        case VISTA_RÁPIDA_TRÁS:     câmara->guinada_rad = (float)PI;       câmara->arfagem_rad = 0.0f; break;
        case VISTA_RÁPIDA_DIREITA:  câmara->guinada_rad = (float)MEIO_PI;  câmara->arfagem_rad = 0.0f; break;
        case VISTA_RÁPIDA_ESQUERDA: câmara->guinada_rad = -(float)MEIO_PI; câmara->arfagem_rad = 0.0f; break;
        case VISTA_RÁPIDA_TOPO:     câmara->guinada_rad = 0.0f;            câmara->arfagem_rad = limite_arfagem; break;
        case VISTA_RÁPIDA_BASE:     câmara->guinada_rad = 0.0f;            câmara->arfagem_rad = -limite_arfagem; break;
    }

    câmara_atualizar_órbita(câmara, (Estado_Rato){ 0 });
}

static bool modelador_selecionar_elemento(Modelador *modelador, Raio raio, bool manter_seleção) {
    if (modelador->modo == MODO_OBJETO) {
        return modelador_selecionar_objeto_raio(modelador, raio, manter_seleção);
    }

    Objeto_3D *ativo = modelador_objeto_ativo(modelador);
    if (!ativo) return false;

    Malha *malha = &ativo->malha;
    Matriz4 mat = objeto_matriz_modelo(ativo);

    if (!manter_seleção) {
        malha_limpar_seleção(malha);
    }

    if (modelador->modo == MODO_VÉRTICE) {
        size_t melhor = SIZE_MAX;
        float menor_dist = 1e30f;
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            Vetor3 p = transformar_ponto(mat, malha->vértices[i].posição);
            float dist = 0.0f;
            if (raio_interseta_esfera(raio, p, 0.12f, &dist) && dist < menor_dist) {
                menor_dist = dist;
                melhor = i;
            }
        }
        if (melhor != SIZE_MAX) {
            malha->vértices[melhor].selecionado = manter_seleção ? !malha->vértices[melhor].selecionado : true;
            return true;
        }
    } else if (modelador->modo == MODO_ARESTA) {
        size_t melhor = SIZE_MAX;
        float menor_dist = 1e30f;
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            Vetor3 p0 = transformar_ponto(mat, malha->vértices[malha->arestas[i].v0].posição);
            Vetor3 p1 = transformar_ponto(mat, malha->vértices[malha->arestas[i].v1].posição);
            float dist = 0.0f;
            if (raio_interseta_segmento(raio, p0, p1, 0.08f, &dist) && dist < menor_dist) {
                menor_dist = dist;
                melhor = i;
            }
        }
        if (melhor != SIZE_MAX) {
            malha->arestas[melhor].selecionada = manter_seleção ? !malha->arestas[melhor].selecionada : true;
            return true;
        }
    } else if (modelador->modo == MODO_FACE) {
        float menor_dist = 1e30f;
        uint32_t melhor_tri = UINT32_MAX;
        Raio raio_local = raio_para_espaço_local_objeto(ativo, raio);

        if (malha_intersetar_raio_bvh(malha, raio_local, &menor_dist, &melhor_tri) && melhor_tri != UINT32_MAX) {
            malha->triângulos[melhor_tri].selecionado = manter_seleção ? !malha->triângulos[melhor_tri].selecionado : true;
            return true;
        }
    }
    return false;
}

static void escultura_libertar(Estado_Escultura *esc) {
    free(esc->posições_iniciais);
    free(esc->pesos_agarrar);
    esc->posições_iniciais = nullptr;
    esc->pesos_agarrar = nullptr;
    esc->contagem_capturada = 0;
    esc->traço_ativo = false;
}

static bool raio_interseta_plano(Raio raio, Vetor3 ponto_plano, Vetor3 normal_plano, Vetor3 *ponto_saída) {
    float denom = vetor3_produto_escalar(normal_plano, raio.direção);
    if (matemática_absoluto(denom) < ÉPSILON) {
        return false;
    }
    float t = vetor3_produto_escalar(vetor3_subtrair(ponto_plano, raio.origem), normal_plano) / denom;
    if (t < 0.0f) {
        return false;
    }
    if (ponto_saída) {
        *ponto_saída = vetor3_somar(raio.origem, vetor3_escalar(raio.direção, t));
    }
    return true;
}

static void escultura_aplicar_agarrar(Estado_Escultura *esc, Objeto_3D *obj, Raio raio, Configuração_Espelho espelho) {
    if (!esc->posições_iniciais || !esc->pesos_agarrar || esc->contagem_capturada != obj->malha.contagem_vértices) {
        return;
    }

    Vetor3 ponto_plano = { 0.0f, 0.0f, 0.0f };
    if (!raio_interseta_plano(raio, esc->plano_agarrar_ponto, esc->plano_agarrar_normal, &ponto_plano)) {
        return;
    }

    Vetor3 centro_local_atual = transformar_ponto_inverso_objeto(obj, ponto_plano);
    Vetor3 delta_local = vetor3_subtrair(centro_local_atual, esc->centro_local_início);
    esc->centro_mundo = ponto_plano;

    for (size_t i = 0; i < obj->malha.contagem_vértices; ++i) {
        float peso = esc->pesos_agarrar[i];
        if (peso <= 0.0f) continue;

        Vetor3 pos_orig = esc->posições_iniciais[i];
        Vetor3 pos_nova = vetor3_somar(pos_orig, vetor3_escalar(delta_local, peso));
        obj->malha.vértices[i].posição = aplicar_recorte_espelho(pos_orig, pos_nova, espelho);
    }
    malha_recalcular_normais(&obj->malha);
}

static bool escultura_encontrar_impacto_superfície(Objeto_3D *obj, Raio raio, Vetor3 *ponto_mundo, Vetor3 *normal_mundo) {
    if (!obj || !obj->visível || obj->malha.contagem_triângulos == 0) {
        return false;
    }

    float menor_dist = 1e30f;
    uint32_t tri_atingido = UINT32_MAX;
    Raio raio_local = raio_para_espaço_local_objeto(obj, raio);

    if (!malha_intersetar_raio_bvh(&obj->malha, raio_local, &menor_dist, &tri_atingido)) {
        return false;
    }

    Vetor3 ponto_local = vetor3_somar(raio_local.origem, vetor3_escalar(raio_local.direção, menor_dist));
    *ponto_mundo = transformar_ponto(objeto_matriz_modelo(obj), ponto_local);
    *normal_mundo = transformar_direção(objeto_matriz_rotação(obj), obj->malha.triângulos[tri_atingido].normal_face);
    return true;
}

static float escultura_calcular_atenuação(float distância, float raio) {
    if (raio <= ÉPSILON || distância >= raio) {
        return 0.0f;
    }
    float t = 1.0f - (distância / raio);
    return t * t * (3.0f - 2.0f * t);
}

static bool escultura_iniciar_agarrar(Estado_Escultura *esc, const Objeto_3D *obj, Vetor3 centro_local, Vetor3 dir_câmara) {
    size_t n = obj->malha.contagem_vértices;
    if (n == 0) return false;

    escultura_libertar(esc);
    esc->posições_iniciais = malloc(n * sizeof(Vetor3));
    esc->pesos_agarrar = malloc(n * sizeof(float));
    if (!esc->posições_iniciais || !esc->pesos_agarrar) {
        escultura_libertar(esc);
        return false;
    }

    esc->contagem_capturada = n;
    esc->centro_local_início = centro_local;
    esc->plano_agarrar_ponto = esc->centro_mundo;
    esc->plano_agarrar_normal = vetor3_normalizar(dir_câmara);

    for (size_t i = 0; i < n; ++i) {
        Vetor3 p = obj->malha.vértices[i].posição;
        esc->posições_iniciais[i] = p;
        float d = vetor3_comprimento(vetor3_subtrair(p, centro_local));
        esc->pesos_agarrar[i] = escultura_calcular_atenuação(d, esc->raio);
    }
    return true;
}

static size_t malha_obter_vizinhos_vértice(
    Malha *malha,
    uint32_t v,
    uint32_t *vizinhos_saída,
    size_t máximo_vizinhos
) {
    malha_garantir_topologia(malha);
    if (!malha->vértice_meia_aresta || v >= malha->contagem_vértices) {
        return 0;
    }

    uint32_t canto_inicial = malha->vértice_meia_aresta[v];
    if (canto_inicial == UINT32_MAX) {
        return 0;
    }

    size_t contagem = 0;
    uint32_t canto_atual = canto_inicial;

    do {
        uint32_t tri = canto_atual / 3;
        uint32_t local = canto_atual % 3;
        uint32_t v_destino = malha->triângulos[tri].índices[(local + 1) % 3];

        if (contagem < máximo_vizinhos) {
            vizinhos_saída[contagem++] = v_destino;
        }

        uint32_t canto_anterior = tri * 3 + ((local + 2) % 3);
        uint32_t gémea = malha->meia_aresta_gémea[canto_anterior];

        if (gémea == UINT32_MAX) {
            /* Se atingiu uma fronteira, regista o vértice oposto antes de parar */
            uint32_t v_fronteira = malha->triângulos[tri].índices[(local + 2) % 3];
            if (contagem < máximo_vizinhos) {
                vizinhos_saída[contagem++] = v_fronteira;
            }
            break;
        }
        canto_atual = gémea;
    } while (canto_atual != canto_inicial && contagem < máximo_vizinhos);

    return contagem;
}

static void escultura_aplicar_suavizar(
    const Estado_Escultura *esc,
    Malha *malha,
    Vetor3 centro_local,
    Configuração_Espelho espelho
) {
    size_t n_v = malha->contagem_vértices;
    if (n_v == 0) return;

    malha_garantir_topologia(malha);
    float fator = matemática_limitar(esc->força * 0.65f, 0.05f, 0.95f);
    bool alterou = false;
    uint32_t vizinhos[64];

    for (size_t i = 0; i < n_v; ++i) {
        Vetor3 pos = malha->vértices[i].posição;
        float dist = vetor3_comprimento(vetor3_subtrair(pos, centro_local));
        float peso = escultura_calcular_atenuação(dist, esc->raio);
        if (peso <= 0.0f) continue;

        size_t total_viz = malha_obter_vizinhos_vértice(malha, (uint32_t)i, vizinhos, 64);
        if (total_viz == 0) continue;

        Vetor3 soma = { 0.0f, 0.0f, 0.0f };
        for (size_t k = 0; k < total_viz; ++k) {
            soma = vetor3_somar(soma, malha->vértices[vizinhos[k]].posição);
        }

        Vetor3 média = vetor3_escalar(soma, 1.0f / (float)total_viz);
        Vetor3 pos_nova = vetor3_somar(pos, vetor3_escalar(vetor3_subtrair(média, pos), fator * peso));
        malha->vértices[i].posição = aplicar_recorte_espelho(pos, pos_nova, espelho);
        alterou = true;
    }

    if (alterou) {
        malha_recalcular_normais(malha);
    }
}

static void escultura_aplicar_insuflar(const Estado_Escultura *esc, Malha *malha, Vetor3 centro_local, Configuração_Espelho espelho) {
    float sinal = esc->inverter ? -1.0f : 1.0f;
    float amplitude = esc->força * esc->raio * 0.18f * sinal;
    bool alterou = false;

    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        Vetor3 pos = malha->vértices[i].posição;
        float dist = vetor3_comprimento(vetor3_subtrair(pos, centro_local));
        float peso = escultura_calcular_atenuação(dist, esc->raio);
        if (peso <= 0.0f) continue;

        Vetor3 deslocamento = vetor3_escalar(malha->vértices[i].normal, amplitude * peso);
        Vetor3 pos_nova = vetor3_somar(pos, deslocamento);
        malha->vértices[i].posição = aplicar_recorte_espelho(pos, pos_nova, espelho);
        alterou = true;
    }

    if (alterou) {
        malha_recalcular_normais(malha);
    }
}

static void modelador_processar_escultura(Modelador *modelador, bool clique_novo, bool soltou_botão) {
    Estado_Escultura *esc = &modelador->escultura;
    Objeto_3D *ativo = modelador_objeto_ativo(modelador);
    esc->inverter = (SDL_GetModState() & SDL_KMOD_CTRL) != 0;

    if (!ativo || modelador->rato.botão_direito || modelador->rato.botão_meio) {
        esc->centro_válido = false;
        if (soltou_botão) escultura_libertar(esc);
        return;
    }

    uint32_t larg_vp = viewport_largura_útil(&modelador->tela);
    Raio raio = câmara_gerar_raio(&modelador->câmara, (float)modelador->rato.x, (float)modelador->rato.y, larg_vp, modelador->tela.altura);

    if (soltou_botão && esc->traço_ativo) {
        escultura_libertar(esc);
    }

    if (esc->traço_ativo && esc->pincel == PINCEL_AGARRAR && modelador->rato.botão_esquerdo) {
        escultura_aplicar_agarrar(esc, ativo, raio, modelador->espelho);
        return;
    }

    esc->centro_válido = escultura_encontrar_impacto_superfície(ativo, raio, &esc->centro_mundo, &esc->normal_mundo);
    if (!esc->centro_válido || !modelador->rato.botão_esquerdo) {
        return;
    }

    Vetor3 centro_local = transformar_ponto_inverso_objeto(ativo, esc->centro_mundo);

    if (clique_novo) {
        esc->traço_ativo = true;
        if (esc->pincel == PINCEL_AGARRAR) {
            Vetor3 dir_câmara = vetor3_subtrair(modelador->câmara.posição, modelador->câmara.alvo);
            escultura_iniciar_agarrar(esc, ativo, centro_local, dir_câmara);
            return;
        }
    }

    if (!esc->traço_ativo) return;

    if (esc->pincel == PINCEL_SUAVIZAR || modelador->rato.shift_pressionado) {
        escultura_aplicar_suavizar(esc, &ativo->malha, centro_local, modelador->espelho);
    } else {
        escultura_aplicar_insuflar(esc, &ativo->malha, centro_local, modelador->espelho);
    }
}

static void modelador_processar_arrasto_gizmo(Modelador *modelador, Raio raio) {
    Estado_Gizmo *gizmo = &modelador->gizmo;
    Vetor3 dir = gizmo_direção_eixo(gizmo->eixo_ativo);
    Vetor3 origem_ref = (modelador->ferramenta == FERRAMENTA_MOVER)
        ? gizmo->origem_início_arrasto
        : gizmo->origem;
    float t_atual = reta_ponto_mais_próximo_do_raio(origem_ref, dir, raio, nullptr);
    float delta_t = t_atual - gizmo->parâmetro_anterior;

    if (modelador->ferramenta == FERRAMENTA_MOVER) {
        float bruto_total = t_atual - gizmo->parâmetro_início_arrasto;
        float atraído_total = atração_calcular_deslocamento_eixo(modelador, bruto_total);
        float atual_aplicado = vetor3_obter_eixo(gizmo->origem, gizmo->eixo_ativo)
                             - vetor3_obter_eixo(gizmo->origem_início_arrasto, gizmo->eixo_ativo);
        delta_t = atraído_total - atual_aplicado;
    }

    if (matemática_absoluto(delta_t) <= ÉPSILON) return;

    if (modelador->modo == MODO_OBJETO) {
        modelador_aplicar_gizmo_objetos(modelador, delta_t, t_atual);
        return;
    }

    Objeto_3D *ativo = modelador_objeto_ativo(modelador);
    if (!ativo) return;

    if (modelador->ferramenta == FERRAMENTA_RODAR) {
        malha_rodar_seleção(&ativo->malha, gizmo->origem, gizmo->eixo_ativo, delta_t * 2.5f);
        gizmo->parâmetro_anterior = t_atual;
    } else if (modelador->ferramenta == FERRAMENTA_ESCALAR) {
        float fator = matemática_limitar(1.0f + (delta_t / gizmo->comprimento), 0.05f, 5.0f);
        malha_escalar_seleção(&ativo->malha, gizmo->origem, gizmo->eixo_ativo, fator, modelador->espelho);
        gizmo->parâmetro_anterior = t_atual;
    } else {
        Vetor3 deslocamento = vetor3_escalar(dir, delta_t);
        malha_mover_seleção(&ativo->malha, deslocamento, modelador->espelho);
        gizmo->origem = vetor3_somar(gizmo->origem, deslocamento);
    }
}

void modelador_processar_interação(Modelador *modelador) {
    static bool botão_esquerdo_anterior = false;
    bool clique_novo = modelador->rato.botão_esquerdo && !botão_esquerdo_anterior;
    bool soltou_botão = !modelador->rato.botão_esquerdo && botão_esquerdo_anterior;
    botão_esquerdo_anterior = modelador->rato.botão_esquerdo;

    câmara_atualizar_órbita(&modelador->câmara, modelador->rato);
    Estado_Gizmo *gizmo = &modelador->gizmo;

    if (modelador->extrusão_interativa) {
        gizmo->visível = false;
        modelador_atualizar_extrusão_interativa(modelador);
        return;
    }

    if (modelador->modo == MODO_ESCULTURA) {
        gizmo->visível = false;
        gizmo->eixo_ativo = EIXO_NENHUM;
        gizmo->eixo_sob_rato = EIXO_NENHUM;
        modelador->atração.tem_alvo_visual = false;
        modelador_processar_escultura(modelador, clique_novo, soltou_botão);
        return;
    }

    gizmo->visível = modelador_calcular_centro_gizmo(modelador, &gizmo->origem);
    if (gizmo->visível) {
        float dist_câmara = vetor3_comprimento(vetor3_subtrair(modelador->câmara.posição, gizmo->origem));
        gizmo->comprimento = matemática_máximo(0.25f, dist_câmara * 0.18f);
    } else {
        gizmo->eixo_ativo = EIXO_NENHUM;
        gizmo->eixo_sob_rato = EIXO_NENHUM;
    }

    if (soltou_botão) {
        gizmo->eixo_ativo = EIXO_NENHUM;
        modelador->atração.tem_alvo_visual = false;
    }

    if (modelador->caixa_seleção.ativa) {
        if (modelador->rato.botão_esquerdo) {
            modelador->caixa_seleção.atual_x = modelador->rato.x;
            modelador->caixa_seleção.atual_y = modelador->rato.y;
        } else {
            modelador_aplicar_seleção_caixa(modelador);
            modelador->caixa_seleção.ativa = false;
        }
        return;
    }

    uint32_t larg_vp = viewport_largura_útil(&modelador->tela);
    Raio raio = câmara_gerar_raio(&modelador->câmara, (float)modelador->rato.x, (float)modelador->rato.y, larg_vp, modelador->tela.altura);

    if (gizmo->visível && gizmo->eixo_ativo != EIXO_NENHUM && modelador->rato.botão_esquerdo) {
        modelador_processar_arrasto_gizmo(modelador, raio);
        return;
    }

    gizmo->eixo_sob_rato = gizmo_detectar_eixo_sob_rato(modelador, raio);
    if (clique_novo && gizmo->eixo_sob_rato != EIXO_NENHUM) {
        gizmo->eixo_ativo = gizmo->eixo_sob_rato;
        gizmo->origem_início_arrasto = gizmo->origem;
        float t_inicial = reta_ponto_mais_próximo_do_raio(gizmo->origem, gizmo_direção_eixo(gizmo->eixo_ativo), raio, nullptr);
        gizmo->parâmetro_início_arrasto = t_inicial;
        gizmo->parâmetro_anterior = t_inicial;
        return;
    }

    if (clique_novo) {
        bool shift = (SDL_GetModState() & SDL_KMOD_SHIFT) != 0;
        modelador->rato.shift_pressionado = shift;
        if (!modelador_selecionar_elemento(modelador, raio, shift)) {
            modelador->caixa_seleção = (Caixa_Seleção){ .ativa = true, .início_x = modelador->rato.x, .início_y = modelador->rato.y, .atual_x = modelador->rato.x, .atual_y = modelador->rato.y };
        }
    }
}

static void janela_atualizar_título(const Aplicação *app) {
    const Modelador *mod = &app->modelador;
    const Objeto_3D *ativo = modelador_objeto_ativo_const(mod);

    const char *nome_modo = "Objeto";
    if (mod->modo == MODO_FACE) nome_modo = "Face";
    else if (mod->modo == MODO_VÉRTICE) nome_modo = "Vértice";
    else if (mod->modo == MODO_ARESTA) nome_modo = "Aresta";
    else if (mod->modo == MODO_ESCULTURA) nome_modo = "Escultura";

    const char *nome_ferramenta = "Selecionar";
    if (mod->modo == MODO_ESCULTURA) {
        if (mod->escultura.pincel == PINCEL_INSUFLAR) nome_ferramenta = "Insuflar [Q]";
        else if (mod->escultura.pincel == PINCEL_SUAVIZAR) nome_ferramenta = "Suavizar [W]";
        else if (mod->escultura.pincel == PINCEL_AGARRAR) nome_ferramenta = "Agarrar [H]";
    } else {
        if (mod->ferramenta == FERRAMENTA_MOVER) nome_ferramenta = "Mover";
        else if (mod->ferramenta == FERRAMENTA_RODAR) nome_ferramenta = "Rodar";
        else if (mod->ferramenta == FERRAMENTA_ESCALAR) nome_ferramenta = "Escalar";
    }

    char título[256];
    size_t pos = 0;
    título[0] = '\0';

    if (app->entrada_numérica.ativo) {
        const Entrada_Numérica *en = &app->entrada_numérica;
        const char *ação = "Mover";
        if (en->ferramenta == FERRAMENTA_RODAR) ação = "Rodar (rad)";
        else if (en->ferramenta == FERRAMENTA_ESCALAR) ação = "Escalar";
        else if (en->ferramenta == FERRAMENTA_EXTRUDIR) ação = "Extrudir";

        const char *nome_eixo = (en->ferramenta == FERRAMENTA_EXTRUDIR) ? "Normal"
            : (en->eixo == EIXO_X ? "X" : (en->eixo == EIXO_Y ? "Y" : "Z"));

        pos = texto_anexar(título, pos, sizeof(título), "[NUMÉRICO] ");
        pos = texto_anexar(título, pos, sizeof(título), ação);
        pos = texto_anexar(título, pos, sizeof(título), " | Eixo: ");
        pos = texto_anexar(título, pos, sizeof(título), nome_eixo);
        pos = texto_anexar(título, pos, sizeof(título), " | Valor: ");
        pos = texto_anexar(título, pos, sizeof(título), en->comprimento > 0 ? en->texto : "_");
        pos = texto_anexar(título, pos, sizeof(título), "  (Enter: Confirmar | Esc: Cancelar)");
        SDL_SetWindowTitle(app->janela, título);
        return;
    }

    pos = texto_anexar(título, pos, sizeof(título), "Modelador  |  Objetos: ");
    pos = texto_anexar_inteiro(título, pos, sizeof(título), mod->contagem_objetos);
    pos = texto_anexar(título, pos, sizeof(título), "  |  Ativo: ");
    pos = texto_anexar(título, pos, sizeof(título), ativo ? ativo->nome : "Nenhum");
    pos = texto_anexar(título, pos, sizeof(título), "  |  Modo: ");
    pos = texto_anexar(título, pos, sizeof(título), nome_modo);
    pos = texto_anexar(título, pos, sizeof(título), "  |  Ferramenta: ");
    pos = texto_anexar(título, pos, sizeof(título), nome_ferramenta);

    if (ativo) {
        pos = texto_anexar(título, pos, sizeof(título), "  |  V: ");
        pos = texto_anexar_inteiro(título, pos, sizeof(título), ativo->malha.contagem_vértices);
        pos = texto_anexar(título, pos, sizeof(título), "  T: ");
        pos = texto_anexar_inteiro(título, pos, sizeof(título), ativo->malha.contagem_triângulos);
    }

    SDL_SetWindowTitle(app->janela, título);
}

static bool aplicação_inicializar(Aplicação *app, uint32_t largura, uint32_t altura) {
    *app = (Aplicação){
        .índice_renomear_outliner = SIZE_MAX,
        .último_índice_clicado_outliner = SIZE_MAX
    };

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    app->janela = SDL_CreateWindow("Modelador", (int)largura, (int)altura, SDL_WINDOW_RESIZABLE);
    if (!app->janela) return false;

    app->renderizador_sdl = SDL_CreateRenderer(app->janela, nullptr);
    if (!app->renderizador_sdl) return false;

    app->textura_ecrã = SDL_CreateTexture(app->renderizador_sdl, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, (int)largura, (int)altura);
    if (!app->textura_ecrã) return false;

    app->modelador = (Modelador){
        .modo = MODO_OBJETO,
        .ferramenta = FERRAMENTA_MOVER,
        .em_execução = true,
        .espelho = { .ativo = false, .eixo = EIXO_X, .recorte_central = true, .tolerância_fusão = 0.02f },
        .atração = { .ativo = false, .modo = ATRAÇÃO_GRELHA, .passo_grelha = 0.25f, .raio_vértice = 0.35f },
        .escultura = { .pincel = PINCEL_INSUFLAR, .raio = 0.45f, .força = 0.35f }
    };

    if (!tela_inicializar(&app->modelador.tela, largura, altura)) {
        return false;
    }

    câmara_inicializar(&app->modelador.câmara, (Vetor3){ 0.0f, 0.0f, 0.0f }, 5.5f);
    Objeto_3D *cubo = modelador_adicionar_objeto(&app->modelador, "Cubo");
    if (cubo) {
        malha_criar_cubo(&cubo->malha, 1.5f);
        histórico_registar(&app->modelador);
    }

    return true;
}

static bool aplicação_processar_tecla_escultura(Modelador *mod, SDL_Keycode tecla) {
    if (mod->modo != MODO_ESCULTURA) {
        return false;
    }

    Estado_Escultura *esc = &mod->escultura;
    switch (tecla) {
        case SDLK_Q: esc->pincel = PINCEL_INSUFLAR; return true;
        case SDLK_W: esc->pincel = PINCEL_SUAVIZAR; return true;
        case SDLK_H: esc->pincel = PINCEL_AGARRAR;  return true;
        case SDLK_LEFTBRACKET:
            esc->raio = matemática_limitar(esc->raio - 0.05f, 0.05f, 5.0f);
            return true;
        case SDLK_RIGHTBRACKET:
            esc->raio = matemática_limitar(esc->raio + 0.05f, 0.05f, 5.0f);
            return true;
        case SDLK_MINUS: case SDLK_KP_MINUS:
            esc->força = matemática_limitar(esc->força - 0.05f, 0.05f, 1.0f);
            return true;
        case SDLK_EQUALS: case SDLK_KP_PLUS:
            esc->força = matemática_limitar(esc->força + 0.05f, 0.05f, 1.0f);
            return true;
        default:
            return false;
    }
}

static void aplicação_executar_fusão_teclado(Aplicação *app) {
    Modelador *mod = &app->modelador;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (!ativo || mod->modo == MODO_OBJETO) return;

    Malha *malha = &ativo->malha;
    bool tem_seleção = false;

    if (mod->modo == MODO_VÉRTICE) {
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            if (malha->vértices[i].selecionado) { tem_seleção = true; break; }
        }
    } else if (mod->modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            if (malha->arestas[i].selecionada) {
                malha->vértices[malha->arestas[i].v0].selecionado = true;
                malha->vértices[malha->arestas[i].v1].selecionado = true;
                tem_seleção = true;
            }
        }
    } else if (mod->modo == MODO_FACE) {
        for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
            if (malha->triângulos[i].selecionado) {
                for (size_t k = 0; k < 3; ++k) malha->vértices[malha->triângulos[i].índices[k]].selecionado = true;
                tem_seleção = true;
            }
        }
    }

    float raio_fusão = tem_seleção ? 0.15f : 0.001f;
    if (malha_fundir_vértices_próximos(malha, raio_fusão, tem_seleção) > 0) {
        histórico_registar(mod);
    }
}

static void aplicação_adicionar_primitiva(Aplicação *app, SDL_Keycode tecla) {
    Modelador *mod = &app->modelador;
    Objeto_3D *novo = nullptr;

    if (tecla == SDLK_F1 || tecla == SDLK_R) {
        novo = modelador_adicionar_objeto(mod, "Cubo");
        if (novo) malha_criar_cubo(&novo->malha, 1.5f);
    } else if (tecla == SDLK_F2) {
        novo = modelador_adicionar_objeto(mod, "Plano");
        if (novo) malha_criar_plano(&novo->malha, 2.5f);
    } else if (tecla == SDLK_F3) {
        novo = modelador_adicionar_objeto(mod, "Cilindro");
        if (novo) malha_criar_cilindro(&novo->malha, 0.8f, 1.8f, 16);
    } else if (tecla == SDLK_F4) {
        novo = modelador_adicionar_objeto(mod, "Esfera");
        if (novo) malha_criar_esfera_uv(&novo->malha, 1.0f, 16, 12);
    }

    if (novo) {
        histórico_registar(mod);
    }
}

static void aplicação_executar_ação_barra(Aplicação *app, Ação_Barra ação) {
    Modelador *mod = &app->modelador;

    switch (ação) {
        case AÇÃO_MODO_OBJETO:        mod->modo = MODO_OBJETO; break;
        case AÇÃO_MODO_FACE:          mod->modo = MODO_FACE; break;
        case AÇÃO_MODO_VÉRTICE:       mod->modo = MODO_VÉRTICE; break;
        case AÇÃO_MODO_ARESTA:        mod->modo = MODO_ARESTA; break;
        case AÇÃO_MODO_ESCULTURA:     mod->modo = MODO_ESCULTURA; break;
        case AÇÃO_FERRAMENTA_MOVER:   mod->ferramenta = FERRAMENTA_MOVER; break;
        case AÇÃO_FERRAMENTA_RODAR:   mod->ferramenta = FERRAMENTA_RODAR; break;
        case AÇÃO_FERRAMENTA_ESCALAR: mod->ferramenta = FERRAMENTA_ESCALAR; break;
        case AÇÃO_ALTERNAR_VISTA:     mod->modo_visualização = (Modo_Visualização)((mod->modo_visualização + 1) % VISTA_CONTAGEM); break;
        case AÇÃO_ALTERNAR_PROJEÇÃO:  mod->câmara.ortográfica = !mod->câmara.ortográfica; break;
        case AÇÃO_ALTERNAR_ESPELHO:
            if (!mod->espelho.ativo) {
                mod->espelho.ativo = true;
                mod->espelho.eixo = EIXO_X;
            } else if (mod->espelho.eixo == EIXO_X) {
                mod->espelho.eixo = EIXO_Y;
            } else if (mod->espelho.eixo == EIXO_Y) {
                mod->espelho.eixo = EIXO_Z;
            } else {
                mod->espelho.ativo = false;
            }
            break;
        case AÇÃO_ALTERNAR_ATRAÇÃO:
            if (!mod->atração.ativo) {
                mod->atração.ativo = true;
                mod->atração.modo = ATRAÇÃO_GRELHA;
            } else if (mod->atração.modo == ATRAÇÃO_GRELHA) {
                mod->atração.modo = ATRAÇÃO_VÉRTICE;
            } else {
                mod->atração.ativo = false;
            }
            break;
        case AÇÃO_ADICIONAR_CUBO:     aplicação_adicionar_primitiva(app, SDLK_F1); break;
        case AÇÃO_ADICIONAR_PLANO:    aplicação_adicionar_primitiva(app, SDLK_F2); break;
        case AÇÃO_ADICIONAR_CILINDRO: aplicação_adicionar_primitiva(app, SDLK_F3); break;
        case AÇÃO_ADICIONAR_ESFERA:   aplicação_adicionar_primitiva(app, SDLK_F4); break;
        default: break;
    }
}

static bool aresta_fronteira_está_selecionada(const Malha *malha, uint32_t v0, uint32_t v1) {
    if (malha->vértices[v0].selecionado && malha->vértices[v1].selecionado) {
        return true;
    }

    uint32_t menor = v0 < v1 ? v0 : v1;
    uint32_t maior = v0 < v1 ? v1 : v0;

    for (size_t i = 0; i < malha->contagem_arestas; ++i) {
        if (malha->arestas[i].selecionada &&
            malha->arestas[i].v0 == menor &&
            malha->arestas[i].v1 == maior) {
            return true;
        }
    }

    return false;
}

static size_t recolher_arestas_fronteira(
    const Malha *malha,
    bool apenas_selecionados,
    Aresta_Fronteira *fronteiras
) {
    size_t máscara_tabela = 0;
    uint64_t *tabela_malha = tabela_arestas_dir_criar(malha->contagem_triângulos * 3, &máscara_tabela);
    if (!tabela_malha) {
        return 0;
    }

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const uint32_t *u = malha->triângulos[i].índices;
        tabela_arestas_dir_inserir(tabela_malha, máscara_tabela, u[0], u[1]);
        tabela_arestas_dir_inserir(tabela_malha, máscara_tabela, u[1], u[2]);
        tabela_arestas_dir_inserir(tabela_malha, máscara_tabela, u[2], u[0]);
    }

    size_t contagem = 0;
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const uint32_t *idx = malha->triângulos[i].índices;

        for (int k = 0; k < 3; ++k) {
            uint32_t a = idx[k];
            uint32_t b = idx[(k + 1) % 3];

            if (apenas_selecionados && !aresta_fronteira_está_selecionada(malha, a, b)) {
                continue;
            }

            if (!tabela_arestas_dir_contém(tabela_malha, máscara_tabela, b, a)) {
                fronteiras[contagem++] = (Aresta_Fronteira){
                    .origem = b,
                    .destino = a,
                    .usada = false
                };
            }
        }
    }

    free(tabela_malha);
    return contagem;
}

static Vetor3 calcular_normal_polígono_newell(const Malha *malha, const uint32_t *ciclo, size_t n) {
    Vetor3 normal = { 0.0f, 0.0f, 0.0f };
    for (size_t i = 0; i < n; ++i) {
        Vetor3 atual = malha->vértices[ciclo[i]].posição;
        Vetor3 próx = malha->vértices[ciclo[(i + 1) % n]].posição;
        normal.x += (atual.y - próx.y) * (atual.z + próx.z);
        normal.y += (atual.z - próx.z) * (atual.x + próx.x);
        normal.z += (atual.x - próx.x) * (atual.y + próx.y);
    }
    return vetor3_normalizar(normal);
}

static bool ponto_2d_dentro_triângulo(Vetor2 p, Vetor2 a, Vetor2 b, Vetor2 c) {
    float c1 = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
    float c2 = (c.x - b.x) * (p.y - b.y) - (c.y - b.y) * (p.x - b.x);
    float c3 = (a.x - c.x) * (p.y - c.y) - (a.y - c.y) * (p.x - c.x);
    return (c1 >= -ÉPSILON) && (c2 >= -ÉPSILON) && (c3 >= -ÉPSILON);
}

static bool vértice_é_orelha_2d(
    const Vetor2 *pts_2d,
    const uint32_t *ativos,
    size_t n_restantes,
    size_t pos_atual
) {
    size_t i_ant = ativos[(pos_atual + n_restantes - 1) % n_restantes];
    size_t i_atu = ativos[pos_atual];
    size_t i_prx = ativos[(pos_atual + 1) % n_restantes];

    Vetor2 a = pts_2d[i_ant];
    Vetor2 b = pts_2d[i_atu];
    Vetor2 c = pts_2d[i_prx];

    float produto_2d = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (produto_2d <= ÉPSILON) {
        return false;
    }

    for (size_t k = 0; k < n_restantes; ++k) {
        size_t idx = ativos[k];
        if (idx == i_ant || idx == i_atu || idx == i_prx) {
            continue;
        }
        if (ponto_2d_dentro_triângulo(pts_2d[idx], a, b, c)) {
            return false;
        }
    }
    return true;
}

static bool triangular_ciclo_buraco(
    Malha *malha,
    const uint32_t *ciclo,
    size_t tamanho_ciclo,
    Cor_RGBA cor
) {
    if (tamanho_ciclo < 3) return false;

    if (tamanho_ciclo == 3) {
        return malha_adicionar_triângulo(malha, (Triângulo){
            .índices = { ciclo[0], ciclo[1], ciclo[2] },
            .cor = cor,
            .selecionado = true
        });
    }

    Vetor3 normal = calcular_normal_polígono_newell(malha, ciclo, tamanho_ciclo);
    if (vetor3_produto_escalar(normal, normal) < ÉPSILON) {
        normal = (Vetor3){ 0.0f, 1.0f, 0.0f };
    }

    Vetor3 ref = (matemática_absoluto(normal.y) < 0.9f) ? (Vetor3){ 0.0f, 1.0f, 0.0f } : (Vetor3){ 1.0f, 0.0f, 0.0f };
    Vetor3 eixo_u = vetor3_normalizar(vetor3_produto_vetorial(ref, normal));
    Vetor3 eixo_v = vetor3_produto_vetorial(normal, eixo_u);

    Vetor2 *pts_2d = malloc(tamanho_ciclo * sizeof(Vetor2));
    uint32_t *ativos = malloc(tamanho_ciclo * sizeof(uint32_t));
    if (!pts_2d || !ativos) {
        free(pts_2d); free(ativos);
        return false;
    }

    for (size_t i = 0; i < tamanho_ciclo; ++i) {
        Vetor3 p = malha->vértices[ciclo[i]].posição;
        pts_2d[i] = (Vetor2){ vetor3_produto_escalar(p, eixo_u), vetor3_produto_escalar(p, eixo_v) };
        ativos[i] = (uint32_t)i;
    }

    size_t restantes = tamanho_ciclo;
    while (restantes > 3) {
        size_t orelha_encontrada = SIZE_MAX;
        for (size_t i = 0; i < restantes; ++i) {
            if (vértice_é_orelha_2d(pts_2d, ativos, restantes, i)) {
                orelha_encontrada = i;
                break;
            }
        }
        if (orelha_encontrada == SIZE_MAX) orelha_encontrada = 0;

        uint32_t v0 = ciclo[ativos[(orelha_encontrada + restantes - 1) % restantes]];
        uint32_t v1 = ciclo[ativos[orelha_encontrada]];
        uint32_t v2 = ciclo[ativos[(orelha_encontrada + 1) % restantes]];

        if (!malha_adicionar_triângulo(malha, (Triângulo){ .índices = { v0, v1, v2 }, .cor = cor, .selecionado = true })) {
            free(pts_2d); free(ativos);
            return false;
        }

        for (size_t k = orelha_encontrada; k + 1 < restantes; ++k) {
            ativos[k] = ativos[k + 1];
        }
        restantes--;
    }

    bool ok = malha_adicionar_triângulo(malha, (Triângulo){
        .índices = { ciclo[ativos[0]], ciclo[ativos[1]], ciclo[ativos[2]] },
        .cor = cor,
        .selecionado = true
    });

    free(pts_2d);
    free(ativos);
    return ok;
}

bool malha_preencher_buracos(Malha *malha, bool apenas_selecionados) {
    if (!malha || malha->contagem_triângulos == 0) {
        return false;
    }

    size_t máximo_arestas = malha->contagem_triângulos * 3;
    Aresta_Fronteira *fronteiras = malloc(máximo_arestas * sizeof(Aresta_Fronteira));
    uint32_t *ciclo = malloc(máximo_arestas * sizeof(uint32_t));

    if (!fronteiras || !ciclo) {
        free(fronteiras);
        free(ciclo);
        return false;
    }

    size_t total_fronteiras = recolher_arestas_fronteira(malha, apenas_selecionados, fronteiras);
    if (total_fronteiras < 3) {
        free(fronteiras);
        free(ciclo);
        return false;
    }

    Cor_RGBA cor_padrão = malha->triângulos[0].cor;
    bool preencheu_algum = false;

    for (size_t i = 0; i < total_fronteiras; ++i) {
        if (fronteiras[i].usada) {
            continue;
        }

        fronteiras[i].usada = true;
        size_t tamanho_ciclo = 0;
        ciclo[tamanho_ciclo++] = fronteiras[i].origem;

        uint32_t vértice_atual = fronteiras[i].destino;
        bool ciclo_fechado = false;

        while (tamanho_ciclo < máximo_arestas) {
            ciclo[tamanho_ciclo++] = vértice_atual;

            if (vértice_atual == ciclo[0]) {
                ciclo_fechado = true;
                tamanho_ciclo--; /* Remover repetição do vértice inicial */
                break;
            }

            size_t próxima = SIZE_MAX;
            for (size_t j = 0; j < total_fronteiras; ++j) {
                if (!fronteiras[j].usada && fronteiras[j].origem == vértice_atual) {
                    próxima = j;
                    break;
                }
            }

            if (próxima == SIZE_MAX) {
                break;
            }

            fronteiras[próxima].usada = true;
            vértice_atual = fronteiras[próxima].destino;
        }

        if (ciclo_fechado && tamanho_ciclo >= 3) {
            if (triangular_ciclo_buraco(malha, ciclo, tamanho_ciclo, cor_padrão)) {
                preencheu_algum = true;
            }
        }
    }

    free(fronteiras);
    free(ciclo);

    if (preencheu_algum) {
        malha_recalcular_normais(malha);
        malha_reconstruir_arestas(malha);
    }

    return preencheu_algum;
}

static bool malha_duplicar_triângulos_selecionados(
    Malha *malha,
    Modo_Edição modo,
    Vetor3 deslocamento,
    size_t contagem_v_inicial,
    size_t contagem_t_inicial,
    uint32_t *mapa_vértices
) {
    bool duplicou = false;

    for (size_t i = 0; i < contagem_t_inicial; ++i) {
        Triângulo orig = malha->triângulos[i];
        bool selecionar_tri = (modo == MODO_FACE) && orig.selecionado;

        if (!selecionar_tri && modo != MODO_FACE) {
            bool v0_sel = malha->vértices[orig.índices[0]].selecionado;
            bool v1_sel = malha->vértices[orig.índices[1]].selecionado;
            bool v2_sel = malha->vértices[orig.índices[2]].selecionado;
            selecionar_tri = v0_sel && v1_sel && v2_sel;
        }

        if (!selecionar_tri) {
            continue;
        }

        uint32_t novos_índices[3];
        for (int k = 0; k < 3; ++k) {
            uint32_t idx_antigo = orig.índices[k];
            if (idx_antigo < contagem_v_inicial && mapa_vértices[idx_antigo] == UINT32_MAX) {
                Vértice novo_v = malha->vértices[idx_antigo];
                novo_v.posição = vetor3_somar(novo_v.posição, deslocamento);
                novo_v.selecionado = true;

                uint32_t idx_novo = 0;
                if (!malha_adicionar_vértice(malha, novo_v, &idx_novo)) {
                    return false;
                }
                mapa_vértices[idx_antigo] = idx_novo;
            }
            novos_índices[k] = mapa_vértices[idx_antigo];
        }

        Triângulo novo_tri = {
            .índices = { novos_índices[0], novos_índices[1], novos_índices[2] },
            .normal_face = orig.normal_face,
            .cor = orig.cor,
            .selecionado = (modo == MODO_FACE)
        };

        if (!malha_adicionar_triângulo(malha, novo_tri)) {
            return false;
        }
        duplicou = true;
    }

    return duplicou;
}

bool malha_duplicar_seleção(Malha *malha, Modo_Edição modo, Vetor3 deslocamento) {
    if (!malha || malha->contagem_vértices == 0) {
        return false;
    }

    size_t contagem_v_inicial = malha->contagem_vértices;
    size_t contagem_t_inicial = malha->contagem_triângulos;

    if (modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            if (malha->arestas[i].selecionada) {
                malha->vértices[malha->arestas[i].v0].selecionado = true;
                malha->vértices[malha->arestas[i].v1].selecionado = true;
            }
        }
    }

    uint32_t *mapa_vértices = malloc(contagem_v_inicial * sizeof(uint32_t));
    if (!mapa_vértices) {
        return false;
    }
    for (size_t i = 0; i < contagem_v_inicial; ++i) {
        mapa_vértices[i] = UINT32_MAX;
    }

    bool duplicou = malha_duplicar_triângulos_selecionados(
        malha, modo, deslocamento, contagem_v_inicial, contagem_t_inicial, mapa_vértices
    );

    if (!duplicou && (modo == MODO_VÉRTICE || modo == MODO_ARESTA)) {
        for (size_t i = 0; i < contagem_v_inicial; ++i) {
            if (malha->vértices[i].selecionado) {
                Vértice novo_v = malha->vértices[i];
                novo_v.posição = vetor3_somar(novo_v.posição, deslocamento);
                novo_v.selecionado = true;
                uint32_t idx_novo = 0;
                if (malha_adicionar_vértice(malha, novo_v, &idx_novo)) {
                    mapa_vértices[i] = idx_novo;
                    duplicou = true;
                }
            }
        }
    }

    if (!duplicou) {
        free(mapa_vértices);
        return false;
    }

    for (size_t i = 0; i < contagem_v_inicial; ++i) {
        malha->vértices[i].selecionado = false;
    }
    for (size_t i = 0; i < contagem_t_inicial; ++i) {
        malha->triângulos[i].selecionado = false;
    }

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);

    if (modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            uint32_t v0 = malha->arestas[i].v0;
            uint32_t v1 = malha->arestas[i].v1;
            if (v0 >= contagem_v_inicial && v1 >= contagem_v_inicial) {
                malha->arestas[i].selecionada = true;
            }
        }
    }

    free(mapa_vértices);
    return true;
}

static uint32_t obter_representante_colapso(uint32_t *pai, uint32_t v) {
    while (pai[v] != v) {
        pai[v] = pai[pai[v]];
        v = pai[v];
    }
    return v;
}

static bool aplicar_mapa_colapso_malha(Malha *malha, const uint32_t *mapa_vértices) {
    size_t n_v = malha->contagem_vértices;
    size_t nova_v = 0;

    for (size_t i = 0; i < n_v; ++i) {
        if (mapa_vértices[i] == nova_v) {
            malha->vértices[nova_v++] = malha->vértices[i];
        }
    }
    malha->contagem_vértices = nova_v;

    size_t nova_t = 0;
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        Triângulo tri = malha->triângulos[i];
        uint32_t i0 = mapa_vértices[tri.índices[0]];
        uint32_t i1 = mapa_vértices[tri.índices[1]];
        uint32_t i2 = mapa_vértices[tri.índices[2]];

        if (i0 == i1 || i1 == i2 || i2 == i0) {
            continue;
        }
        tri.índices[0] = i0;
        tri.índices[1] = i1;
        tri.índices[2] = i2;
        malha->triângulos[nova_t++] = tri;
    }
    malha->contagem_triângulos = nova_t;

    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
    return true;
}

bool malha_colapsar_arestas_selecionadas(Malha *malha) {
    if (!malha || malha->contagem_arestas == 0 || malha->contagem_vértices < 2) {
        return false;
    }

    size_t n_v = malha->contagem_vértices;
    uint32_t *pai = malloc(n_v * sizeof(uint32_t));
    Vetor3 *soma_pos = calloc(n_v, sizeof(Vetor3));
    uint32_t *contagem = calloc(n_v, sizeof(uint32_t));
    uint32_t *mapa = malloc(n_v * sizeof(uint32_t));

    if (!pai || !soma_pos || !contagem || !mapa) {
        free(pai); free(soma_pos); free(contagem); free(mapa);
        return false;
    }

    for (size_t i = 0; i < n_v; ++i) {
        pai[i] = (uint32_t)i;
    }

    bool tem_seleção = false;
    for (size_t i = 0; i < malha->contagem_arestas; ++i) {
        if (!malha->arestas[i].selecionada) continue;
        tem_seleção = true;
        uint32_t r0 = obter_representante_colapso(pai, malha->arestas[i].v0);
        uint32_t r1 = obter_representante_colapso(pai, malha->arestas[i].v1);
        if (r0 != r1) {
            if (r0 < r1) pai[r1] = r0;
            else         pai[r0] = r1;
        }
    }

    if (!tem_seleção) {
        free(pai); free(soma_pos); free(contagem); free(mapa);
        return false;
    }

    for (size_t i = 0; i < n_v; ++i) {
        uint32_t raiz = obter_representante_colapso(pai, (uint32_t)i);
        soma_pos[raiz] = vetor3_somar(soma_pos[raiz], malha->vértices[i].posição);
        contagem[raiz]++;
    }

    uint32_t próximo_índice = 0;
    for (size_t i = 0; i < n_v; ++i) {
        if (pai[i] == i) {
            malha->vértices[i].posição = vetor3_escalar(soma_pos[i], 1.0f / (float)contagem[i]);
            malha->vértices[i].selecionado = (contagem[i] > 1);
            mapa[i] = próximo_índice++;
        }
    }

    for (size_t i = 0; i < n_v; ++i) {
        mapa[i] = mapa[obter_representante_colapso(pai, (uint32_t)i)];
    }

    bool resultado = aplicar_mapa_colapso_malha(malha, mapa);
    free(pai); free(soma_pos); free(contagem); free(mapa);
    return resultado;
}

static void marcar_triângulos_dissolução(const Malha *malha, Modo_Edição modo, bool *a_remover) {
    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        const uint32_t *idx = malha->triângulos[i].índices;
        if (modo == MODO_VÉRTICE) {
            if (malha->vértices[idx[0]].selecionado ||
                malha->vértices[idx[1]].selecionado ||
                malha->vértices[idx[2]].selecionado) {
                a_remover[i] = true;
            }
        } else if (modo == MODO_ARESTA) {
            for (size_t a = 0; a < malha->contagem_arestas; ++a) {
                if (!malha->arestas[a].selecionada) continue;
                uint32_t v0 = malha->arestas[a].v0;
                uint32_t v1 = malha->arestas[a].v1;
                bool tem_v0 = (idx[0] == v0 || idx[1] == v0 || idx[2] == v0);
                bool tem_v1 = (idx[0] == v1 || idx[1] == v1 || idx[2] == v1);
                if (tem_v0 && tem_v1) {
                    a_remover[i] = true;
                    break;
                }
            }
        }
    }
}

static bool triangular_contorno_dissolvido(Malha *malha, const uint32_t *ciclo, size_t n, Cor_RGBA cor) {
    if (n < 3) return false;
    for (size_t i = 1; i + 1 < n; ++i) {
        Triângulo novo = {
            .índices = { ciclo[0], ciclo[i], ciclo[i + 1] },
            .cor = cor,
            .selecionado = false
        };
        if (!malha_adicionar_triângulo(malha, novo)) return false;
    }
    return true;
}

static void fechar_ciclos_dissolução(Malha *malha, Aresta_Fronteira *arestas, size_t total, Cor_RGBA cor) {
    uint32_t *ciclo = malloc((total + 1) * sizeof(uint32_t));
    if (!ciclo) return;

    for (size_t i = 0; i < total; ++i) {
        if (arestas[i].usada) continue;
        arestas[i].usada = true;
        size_t tam = 0;
        ciclo[tam++] = arestas[i].origem;
        uint32_t atual = arestas[i].destino;

        while (tam <= total && atual != ciclo[0]) {
            ciclo[tam++] = atual;
            size_t prox = SIZE_MAX;
            for (size_t j = 0; j < total; ++j) {
                if (!arestas[j].usada && arestas[j].origem == atual) {
                    prox = j;
                    break;
                }
            }
            if (prox == SIZE_MAX) break;
            arestas[prox].usada = true;
            atual = arestas[prox].destino;
        }

        if (atual == ciclo[0] && tam >= 3) {
            triangular_contorno_dissolvido(malha, ciclo, tam, cor);
        }
    }
    free(ciclo);
}

static void compactar_vértices_órfãos(Malha *malha) {
    if (malha->contagem_vértices == 0) return;

    bool *em_uso = calloc(malha->contagem_vértices, sizeof(bool));
    uint32_t *mapa = malloc(malha->contagem_vértices * sizeof(uint32_t));
    if (!em_uso || !mapa) {
        free(em_uso); free(mapa);
        return;
    }

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        em_uso[malha->triângulos[i].índices[0]] = true;
        em_uso[malha->triângulos[i].índices[1]] = true;
        em_uso[malha->triângulos[i].índices[2]] = true;
    }

    size_t nova_v = 0;
    for (size_t i = 0; i < malha->contagem_vértices; ++i) {
        if (em_uso[i]) {
            mapa[i] = (uint32_t)nova_v;
            malha->vértices[nova_v] = malha->vértices[i];
            malha->vértices[nova_v].selecionado = false;
            nova_v++;
        }
    }
    malha->contagem_vértices = nova_v;

    for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
        malha->triângulos[i].índices[0] = mapa[malha->triângulos[i].índices[0]];
        malha->triângulos[i].índices[1] = mapa[malha->triângulos[i].índices[1]];
        malha->triângulos[i].índices[2] = mapa[malha->triângulos[i].índices[2]];
    }

    free(em_uso);
    free(mapa);
}

static size_t recolher_contorno_dissolução(
    const Malha *malha,
    const bool *a_remover,
    Aresta_Fronteira *contorno,
    Cor_RGBA *cor_saída
) {
    size_t n_tri = malha->contagem_triângulos;
    size_t máscara_tabela = 0;
    uint64_t *tabela_rem = tabela_arestas_dir_criar(n_tri * 3, &máscara_tabela);
    if (!tabela_rem) {
        return 0;
    }

    for (size_t i = 0; i < n_tri; ++i) {
        if (!a_remover[i]) continue;
        *cor_saída = malha->triângulos[i].cor;
        const uint32_t *u = malha->triângulos[i].índices;
        tabela_arestas_dir_inserir(tabela_rem, máscara_tabela, u[0], u[1]);
        tabela_arestas_dir_inserir(tabela_rem, máscara_tabela, u[1], u[2]);
        tabela_arestas_dir_inserir(tabela_rem, máscara_tabela, u[2], u[0]);
    }

    size_t total_contorno = 0;
    for (size_t i = 0; i < n_tri; ++i) {
        if (!a_remover[i]) continue;
        const uint32_t *u = malha->triângulos[i].índices;
        for (int k = 0; k < 3; ++k) {
            uint32_t a = u[k];
            uint32_t b = u[(k + 1) % 3];
            if (!tabela_arestas_dir_contém(tabela_rem, máscara_tabela, b, a)) {
                contorno[total_contorno++] = (Aresta_Fronteira){
                    .origem = a,
                    .destino = b,
                    .usada = false
                };
            }
        }
    }

    free(tabela_rem);
    return total_contorno;
}

bool malha_dissolver_seleção(Malha *malha, Modo_Edição modo) {
    if (!malha || malha->contagem_triângulos == 0 || (modo != MODO_ARESTA && modo != MODO_VÉRTICE)) {
        return false;
    }

    size_t n_tri = malha->contagem_triângulos;
    bool *a_remover = calloc(n_tri, sizeof(bool));
    Aresta_Fronteira *contorno = malloc(n_tri * 3 * sizeof(Aresta_Fronteira));
    if (!a_remover || !contorno) {
        free(a_remover);
        free(contorno);
        return false;
    }

    marcar_triângulos_dissolução(malha, modo, a_remover);

    Cor_RGBA cor_base = malha->triângulos[0].cor;
    size_t total_contorno = recolher_contorno_dissolução(malha, a_remover, contorno, &cor_base);

    if (total_contorno < 3) {
        free(a_remover);
        free(contorno);
        return false;
    }

    size_t nova_t = 0;
    for (size_t i = 0; i < n_tri; ++i) {
        if (!a_remover[i]) {
            malha->triângulos[nova_t++] = malha->triângulos[i];
        }
    }
    malha->contagem_triângulos = nova_t;

    fechar_ciclos_dissolução(malha, contorno, total_contorno, cor_base);
    compactar_vértices_órfãos(malha);

    free(a_remover);
    free(contorno);
    malha_recalcular_normais(malha);
    malha_reconstruir_arestas(malha);
    return true;
}

static bool malha_copiar_profunda(Malha *destino, const Malha *origem) {
    malha_inicializar(destino);

    for (size_t i = 0; i < origem->contagem_vértices; ++i) {
        if (!malha_adicionar_vértice(destino, origem->vértices[i], nullptr)) {
            malha_libertar(destino);
            return false;
        }
    }

    for (size_t i = 0; i < origem->contagem_triângulos; ++i) {
        if (!malha_adicionar_triângulo(destino, origem->triângulos[i])) {
            malha_libertar(destino);
            return false;
        }
    }

    malha_recalcular_normais(destino);
    malha_reconstruir_arestas(destino);
    return true;
}

static bool modelador_duplicar_objetos_selecionados(Modelador *mod, Vetor3 deslocamento) {
    size_t contagem_inicial = mod->contagem_objetos;
    if (contagem_inicial == 0) {
        return false;
    }

    bool *selecionados_orig = malloc(contagem_inicial * sizeof(bool));
    if (!selecionados_orig) {
        return false;
    }

    bool tem_seleção = false;
    for (size_t i = 0; i < contagem_inicial; ++i) {
        selecionados_orig[i] = mod->objetos[i].selecionado;
        if (selecionados_orig[i]) {
            tem_seleção = true;
        }
    }

    if (!tem_seleção) {
        free(selecionados_orig);
        return false;
    }

    bool duplicou_algum = false;
    for (size_t i = 0; i < contagem_inicial; ++i) {
        if (!selecionados_orig[i]) {
            continue;
        }

        Vetor3 pos_orig = mod->objetos[i].posição;
        Vetor3 rot_orig = mod->objetos[i].rotação_rad;
        Vetor3 esc_orig = mod->objetos[i].escala;
        bool vis_orig = mod->objetos[i].visível;

        Objeto_3D *clone = modelador_adicionar_objeto(mod, "Copia");
        if (!clone) {
            break;
        }

        if (!malha_copiar_profunda(&clone->malha, &mod->objetos[i].malha)) {
            modelador_apagar_objetos_selecionados(mod);
            break;
        }

        clone->posição = vetor3_somar(pos_orig, deslocamento);
        clone->rotação_rad = rot_orig;
        clone->escala = esc_orig;
        clone->visível = vis_orig;
        duplicou_algum = true;
    }

    if (duplicou_algum) {
        for (size_t i = 0; i < contagem_inicial; ++i) {
            mod->objetos[i].selecionado = false;
        }
        for (size_t i = contagem_inicial; i < mod->contagem_objetos; ++i) {
            mod->objetos[i].selecionado = true;
        }
    }

    free(selecionados_orig);
    return duplicou_algum;
}

static void aplicação_mover_teclado_passo(Aplicação *app, SDL_Keycode tecla, bool shift) {
    Modelador *mod = &app->modelador;
    float passo = shift ? 0.05f : 0.25f;
    Vetor3 deslocamento = { 0.0f, 0.0f, 0.0f };

    switch (tecla) {
        case SDLK_LEFT:     deslocamento.x = -passo; break;
        case SDLK_RIGHT:    deslocamento.x =  passo; break;
        case SDLK_UP:       deslocamento.z = -passo; break;
        case SDLK_DOWN:     deslocamento.z =  passo; break;
        case SDLK_PAGEUP:   deslocamento.y =  passo; break;
        case SDLK_PAGEDOWN: deslocamento.y = -passo; break;
        default: return;
    }

    if (mod->modo == MODO_OBJETO) {
        bool moveu = false;
        for (size_t i = 0; i < mod->contagem_objetos; ++i) {
            if (mod->objetos[i].selecionado) {
                mod->objetos[i].posição = vetor3_somar(mod->objetos[i].posição, deslocamento);
                moveu = true;
            }
        }
        if (moveu) histórico_registar(mod);
        return;
    }

    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (ativo) {
        malha_mover_seleção(&ativo->malha, deslocamento, mod->espelho);
        histórico_registar(mod);
    }
}

static void aplicação_preencher_buracos_teclado(Aplicação *app) {
    Modelador *mod = &app->modelador;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    if (!ativo || mod->modo == MODO_OBJETO) {
        return;
    }

    bool preencheu = malha_preencher_buracos(&ativo->malha, true);
    if (!preencheu) {
        preencheu = malha_preencher_buracos(&ativo->malha, false);
    }

    if (preencheu) {
        histórico_registar(mod);
    }
}

static void entrada_numérica_aplicar_objetos(Modelador *mod, Ferramenta ferramenta, Eixo_Gizmo eixo, float valor) {
    Vetor3 dir = gizmo_direção_eixo(eixo);

    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        Objeto_3D *obj = &mod->objetos[i];
        if (!obj->selecionado) continue;

        if (ferramenta == FERRAMENTA_MOVER) {
            obj->posição = vetor3_somar(obj->posição, vetor3_escalar(dir, valor));
        } else if (ferramenta == FERRAMENTA_RODAR) {
            if (eixo == EIXO_X) obj->rotação_rad.x += valor;
            else if (eixo == EIXO_Y) obj->rotação_rad.y += valor;
            else if (eixo == EIXO_Z) obj->rotação_rad.z += valor;
        } else if (ferramenta == FERRAMENTA_ESCALAR) {
            float fator = matemática_limitar(valor, 0.01f, 100.0f);
            if (eixo == EIXO_X) obj->escala.x *= fator;
            else if (eixo == EIXO_Y) obj->escala.y *= fator;
            else if (eixo == EIXO_Z) obj->escala.z *= fator;
        }
    }
}

static void entrada_numérica_confirmar(Aplicação *app) {
    Entrada_Numérica *en = &app->entrada_numérica;
    Modelador *mod = &app->modelador;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);

    const char *cursor = en->texto;
    float valor = 0.0f;
    bool válido = ler_float_manual(&cursor, &valor);

    if (válido) {
        if (en->ferramenta == FERRAMENTA_EXTRUDIR) {
            if (ativo && mod->modo == MODO_FACE) {
                malha_extrudir_faces_selecionadas(&ativo->malha, valor);
                histórico_registar(mod);
                modelador_notificar_estado(mod, "EXTRUSÃO NUMÉRICA APLICADA");
            }
        } else if (mod->modo == MODO_OBJETO) {
            entrada_numérica_aplicar_objetos(mod, en->ferramenta, en->eixo, valor);
            histórico_registar(mod);
        } else if (ativo) {
            Vetor3 pivô = { 0.0f, 0.0f, 0.0f };
            malha_calcular_centro_seleção(&ativo->malha, &pivô);

            if (en->ferramenta == FERRAMENTA_MOVER) {
                Vetor3 dir = gizmo_direção_eixo(en->eixo);
                malha_mover_seleção(&ativo->malha, vetor3_escalar(dir, valor), mod->espelho);
            } else if (en->ferramenta == FERRAMENTA_RODAR) {
                malha_rodar_seleção(&ativo->malha, pivô, en->eixo, valor);
            } else if (en->ferramenta == FERRAMENTA_ESCALAR) {
                float fator = matemática_limitar(valor, 0.01f, 100.0f);
                malha_escalar_seleção(&ativo->malha, pivô, en->eixo, fator, mod->espelho);
            }
            histórico_registar(mod);
        }
    }

    en->ativo = false;
    en->comprimento = 0;
    en->texto[0] = '\0';
}

static bool aplicação_processar_tecla_extrusão(Aplicação *app, SDL_KeyboardEvent tecla) {
    Modelador *mod = &app->modelador;
    if (!mod->extrusão_interativa) return false;

    if (tecla.key == SDLK_RETURN || tecla.key == SDLK_KP_ENTER) {
        modelador_finalizar_extrusão_interativa(mod, true);
        return true;
    }
    if (tecla.key == SDLK_ESCAPE) {
        modelador_finalizar_extrusão_interativa(mod, false);
        return true;
    }
    if (tecla.key == SDLK_X || tecla.key == SDLK_Y || tecla.key == SDLK_Z) {
        Eixo_Gizmo novo = (tecla.key == SDLK_X) ? EIXO_X : (tecla.key == SDLK_Y ? EIXO_Y : EIXO_Z);
        mod->extrusão_eixo_bloqueado = (mod->extrusão_eixo_bloqueado == novo) ? EIXO_NENHUM : novo;
        modelador_atualizar_extrusão_interativa(mod);
        return true;
    }
    bool é_dígito = (tecla.key >= SDLK_0 && tecla.key <= SDLK_9) ||
                    (tecla.key >= SDLK_KP_0 && tecla.key <= SDLK_KP_9) ||
                    tecla.key == SDLK_MINUS || tecla.key == SDLK_KP_MINUS;
    if (é_dígito) {
        modelador_finalizar_extrusão_interativa(mod, false);
        entrada_numérica_iniciar(app, FERRAMENTA_EXTRUDIR, EIXO_NENHUM);
        entrada_numérica_processar_tecla(app, tecla);
        return true;
    }
    return true;
}

static bool entrada_numérica_processar_tecla(Aplicação *app, SDL_KeyboardEvent tecla) {
    Entrada_Numérica *en = &app->entrada_numérica;
    if (!en->ativo) return false;

    if (tecla.key == SDLK_ESCAPE) {
        en->ativo = false;
        en->comprimento = 0;
        en->texto[0] = '\0';
        return true;
    }

    if (tecla.key == SDLK_RETURN || tecla.key == SDLK_KP_ENTER) {
        entrada_numérica_confirmar(app);
        return true;
    }

    if (tecla.key == SDLK_BACKSPACE) {
        if (en->comprimento > 0) {
            en->texto[--en->comprimento] = '\0';
        }
        return true;
    }

    if (en->ferramenta != FERRAMENTA_EXTRUDIR && en->comprimento == 0) {
        if (tecla.key == SDLK_X) { en->eixo = EIXO_X; return true; }
        if (tecla.key == SDLK_Y) { en->eixo = EIXO_Y; return true; }
        if (tecla.key == SDLK_Z) { en->eixo = EIXO_Z; return true; }
    }

    char c = '\0';
    if (tecla.key >= SDLK_0 && tecla.key <= SDLK_9) {
        c = (char)('0' + (tecla.key - SDLK_0));
    } else if (tecla.key >= SDLK_KP_1 && tecla.key <= SDLK_KP_9) {
        c = (char)('1' + (tecla.key - SDLK_KP_1));
    } else if (tecla.key == SDLK_KP_0) {
        c = '0';
    } else if ((tecla.key == SDLK_MINUS || tecla.key == SDLK_KP_MINUS) && en->comprimento == 0) {
        c = '-';
    } else if (tecla.key == SDLK_PERIOD || tecla.key == SDLK_KP_PERIOD || tecla.key == SDLK_COMMA) {
        bool tem_ponto = false;
        for (size_t i = 0; i < en->comprimento; ++i) {
            if (en->texto[i] == '.') { tem_ponto = true; break; }
        }
        if (!tem_ponto) c = '.';
    }

    if (c != '\0' && en->comprimento + 1 < sizeof(en->texto)) {
        en->texto[en->comprimento++] = c;
        en->texto[en->comprimento] = '\0';
    }

    return true;
}

static void entrada_numérica_iniciar(Aplicação *app, Ferramenta ferramenta, Eixo_Gizmo eixo_inicial) {
    app->entrada_numérica = (Entrada_Numérica){
        .ativo = true,
        .ferramenta = ferramenta,
        .eixo = eixo_inicial,
        .comprimento = 0
    };
    app->entrada_numérica.texto[0] = '\0';
    app->modelador.ferramenta = ferramenta;
}

static void malha_selecionar_tudo(Malha *malha, Modo_Edição modo) {
    if (!malha) {
        return;
    }

    if (modo == MODO_VÉRTICE) {
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            malha->vértices[i].selecionado = true;
        }
    } else if (modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            malha->arestas[i].selecionada = true;
        }
    } else if (modo == MODO_FACE) {
        for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
            malha->triângulos[i].selecionado = true;
        }
    }
}

static void malha_inverter_seleção(Malha *malha, Modo_Edição modo) {
    if (!malha) {
        return;
    }

    if (modo == MODO_VÉRTICE) {
        for (size_t i = 0; i < malha->contagem_vértices; ++i) {
            malha->vértices[i].selecionado = !malha->vértices[i].selecionado;
        }
    } else if (modo == MODO_ARESTA) {
        for (size_t i = 0; i < malha->contagem_arestas; ++i) {
            malha->arestas[i].selecionada = !malha->arestas[i].selecionada;
        }
    } else if (modo == MODO_FACE) {
        for (size_t i = 0; i < malha->contagem_triângulos; ++i) {
            malha->triângulos[i].selecionado = !malha->triângulos[i].selecionado;
        }
    }
}

static void modelador_inverter_seleção_objetos(Modelador *mod) {
    if (!mod || mod->contagem_objetos == 0) {
        return;
    }

    size_t primeiro_selecionado = SIZE_MAX;
    for (size_t i = 0; i < mod->contagem_objetos; ++i) {
        if (!mod->objetos[i].visível) {
            continue;
        }
        mod->objetos[i].selecionado = !mod->objetos[i].selecionado;
        if (mod->objetos[i].selecionado && primeiro_selecionado == SIZE_MAX) {
            primeiro_selecionado = i;
        }
    }

    if (primeiro_selecionado != SIZE_MAX) {
        mod->índice_ativo = primeiro_selecionado;
    }
}

static void malha_propagar_seleção_vértices(Malha *malha, bool crescer) {
    size_t n_v = malha->contagem_vértices;
    if (n_v == 0) {
        return;
    }

    bool *estado_inicial = malloc(n_v * sizeof(bool));
    if (!estado_inicial) {
        return;
    }

    for (size_t i = 0; i < n_v; ++i) {
        estado_inicial[i] = malha->vértices[i].selecionado;
    }

    for (size_t i = 0; i < malha->contagem_arestas; ++i) {
        uint32_t v0 = malha->arestas[i].v0;
        uint32_t v1 = malha->arestas[i].v1;
        if (crescer) {
            if (estado_inicial[v0] || estado_inicial[v1]) {
                malha->vértices[v0].selecionado = true;
                malha->vértices[v1].selecionado = true;
            }
        } else {
            if (!estado_inicial[v0] || !estado_inicial[v1]) {
                malha->vértices[v0].selecionado = false;
                malha->vértices[v1].selecionado = false;
            }
        }
    }

    free(estado_inicial);
}

static void malha_propagar_seleção_arestas(Malha *malha, bool crescer) {
    size_t n_v = malha->contagem_vértices;
    size_t n_a = malha->contagem_arestas;
    if (n_v == 0 || n_a == 0) {
        return;
    }

    bool *vértices_fronteira = malloc(n_v * sizeof(bool));
    if (!vértices_fronteira) {
        return;
    }

    for (size_t i = 0; i < n_v; ++i) {
        vértices_fronteira[i] = false;
    }

    for (size_t i = 0; i < n_a; ++i) {
        bool sel = malha->arestas[i].selecionada;
        if ((crescer && sel) || (!crescer && !sel)) {
            vértices_fronteira[malha->arestas[i].v0] = true;
            vértices_fronteira[malha->arestas[i].v1] = true;
        }
    }

    for (size_t i = 0; i < n_a; ++i) {
        uint32_t v0 = malha->arestas[i].v0;
        uint32_t v1 = malha->arestas[i].v1;
        if (vértices_fronteira[v0] || vértices_fronteira[v1]) {
            malha->arestas[i].selecionada = crescer;
        }
    }

    free(vértices_fronteira);
}

static void malha_propagar_seleção_faces(Malha *malha, bool crescer) {
    size_t n_v = malha->contagem_vértices;
    size_t n_t = malha->contagem_triângulos;
    if (n_v == 0 || n_t == 0) {
        return;
    }

    bool *vértices_fronteira = malloc(n_v * sizeof(bool));
    if (!vértices_fronteira) {
        return;
    }

    for (size_t i = 0; i < n_v; ++i) {
        vértices_fronteira[i] = false;
    }

    for (size_t i = 0; i < n_t; ++i) {
        bool sel = malha->triângulos[i].selecionado;
        if ((crescer && sel) || (!crescer && !sel)) {
            const uint32_t *u = malha->triângulos[i].índices;
            vértices_fronteira[u[0]] = true;
            vértices_fronteira[u[1]] = true;
            vértices_fronteira[u[2]] = true;
        }
    }

    for (size_t i = 0; i < n_t; ++i) {
        const uint32_t *u = malha->triângulos[i].índices;
        if (vértices_fronteira[u[0]] || vértices_fronteira[u[1]] || vértices_fronteira[u[2]]) {
            malha->triângulos[i].selecionado = crescer;
        }
    }

    free(vértices_fronteira);
}

static void malha_redimensionar_seleção(Malha *malha, Modo_Edição modo, bool crescer) {
    if (!malha) {
        return;
    }

    if (modo == MODO_VÉRTICE) {
        malha_propagar_seleção_vértices(malha, crescer);
    } else if (modo == MODO_ARESTA) {
        malha_propagar_seleção_arestas(malha, crescer);
    } else if (modo == MODO_FACE) {
        malha_propagar_seleção_faces(malha, crescer);
    }
}

static bool aplicação_processar_atalhos_ctrl(Aplicação *app, SDL_KeyboardEvent tecla) {
    Modelador *mod = &app->modelador;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    bool shift = (tecla.mod & SDL_KMOD_SHIFT) != 0;

    if (tecla.key == SDLK_Z || tecla.key == SDLK_Y) {
        bool refazer = (tecla.key == SDLK_Y) || shift;
        if (refazer) {
            histórico_refazer(mod);
        } else {
            histórico_desfazer(mod);
        }
        return true;
    }

    if (tecla.key == SDLK_J && mod->modo == MODO_OBJETO) {
        if (modelador_juntar_objetos_selecionados(mod)) {
            histórico_registar(mod);
        }
        return true;
    }

    if (tecla.key == SDLK_A) {
        if (mod->modo == MODO_OBJETO && ativo) {
            if (objeto_aplicar_transformação(ativo)) {
                histórico_registar(mod);
            }
        } else if (ativo && (mod->modo == MODO_VÉRTICE || mod->modo == MODO_ARESTA || mod->modo == MODO_FACE)) {
            malha_selecionar_tudo(&ativo->malha, mod->modo);
            histórico_registar(mod);
        }
        return true;
    }

    if (tecla.key == SDLK_I) {
        if (mod->modo == MODO_OBJETO) {
            modelador_inverter_seleção_objetos(mod);
            histórico_registar(mod);
        } else if (ativo && (mod->modo == MODO_VÉRTICE || mod->modo == MODO_ARESTA || mod->modo == MODO_FACE)) {
            malha_inverter_seleção(&ativo->malha, mod->modo);
            histórico_registar(mod);
        }
        return true;
    }

    bool tecla_crescer = (tecla.key == SDLK_EQUALS || tecla.key == SDLK_PLUS || tecla.key == SDLK_KP_PLUS);
    bool tecla_encolher = (tecla.key == SDLK_MINUS || tecla.key == SDLK_KP_MINUS);
    if ((tecla_crescer || tecla_encolher) && ativo &&
        (mod->modo == MODO_VÉRTICE || mod->modo == MODO_ARESTA || mod->modo == MODO_FACE)) {
        malha_redimensionar_seleção(&ativo->malha, mod->modo, tecla_crescer);
        histórico_registar(mod);
        return true;
    }

    if (tecla.key == SDLK_D) {
        if (mod->modo == MODO_OBJETO) {
            if (modelador_duplicar_objetos_selecionados(mod, (Vetor3){ 0.5f, 0.0f, 0.0f })) {
                histórico_registar(mod);
            }
        } else if (ativo && malha_duplicar_seleção(&ativo->malha, mod->modo, (Vetor3){ 0.25f, 0.0f, 0.0f })) {
            histórico_registar(mod);
        }
        return true;
    }

    return false;
}

static void outliner_anexar_texto_utf8(Aplicação *app, const char *entrada) {
    if (app->índice_renomear_outliner == SIZE_MAX || !entrada) return;
    const uint8_t *p = (const uint8_t *)entrada;

    while (*p != 0) {
        size_t bytes_char = 1;
        if ((*p & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) bytes_char = 2;
        else if ((*p & 0xF0) == 0xE0) bytes_char = 3;
        else if ((*p & 0xF8) == 0xF0) bytes_char = 4;

        if (*p >= 32 && app->comprimento_renomear + bytes_char < sizeof(app->texto_renomear)) {
            for (size_t b = 0; b < bytes_char; ++b) {
                app->texto_renomear[app->comprimento_renomear++] = (char)p[b];
            }
            app->texto_renomear[app->comprimento_renomear] = '\0';
        }
        p += bytes_char;
    }
}

static bool outliner_processar_tecla(Aplicação *app, SDL_KeyboardEvent tecla) {
    if (app->índice_renomear_outliner == SIZE_MAX) return false;

    if (tecla.key == SDLK_ESCAPE) {
        outliner_terminar_renomear(app, false);
        return true;
    }
    if (tecla.key == SDLK_RETURN || tecla.key == SDLK_KP_ENTER) {
        outliner_terminar_renomear(app, true);
        return true;
    }
    if (tecla.key == SDLK_BACKSPACE) {
        while (app->comprimento_renomear > 0) {
            uint8_t último = (uint8_t)app->texto_renomear[--app->comprimento_renomear];
            app->texto_renomear[app->comprimento_renomear] = '\0';
            if ((último & 0xC0) != 0x80) break; /* Recua um ponto de código UTF-8 inteiro */
        }
        return true;
    }
    return true;
}

static void caminho_garantir_extensão_obj(const char *origem, char *destino, size_t máximo) {
    if (!origem || !destino || máximo == 0) return;
    size_t len = texto_anexar(destino, 0, máximo, origem);

    bool tem_extensão = false;
    if (len >= 4 && destino[len - 4] == '.') {
        char c1 = destino[len - 3];
        char c2 = destino[len - 2];
        char c3 = destino[len - 1];
        if ((c1 == 'o' || c1 == 'O') && (c2 == 'b' || c2 == 'B') && (c3 == 'j' || c3 == 'J')) {
            tem_extensão = true;
        }
    }

    if (!tem_extensão) {
        texto_anexar(destino, len, máximo, ".obj");
    }
}

static void SDLCALL retorno_diálogo_guardar_obj(void *dados_utilizador, const char *const *lista_ficheiros, int filtro) {
    (void)filtro;
    Aplicação *app = (Aplicação *)dados_utilizador;
    if (!app || !lista_ficheiros || !lista_ficheiros[0]) {
        return;
    }

    Objeto_3D *ativo = modelador_objeto_ativo(&app->modelador);
    if (!ativo) {
        return;
    }

    char caminho_final[512];
    caminho_garantir_extensão_obj(lista_ficheiros[0], caminho_final, sizeof(caminho_final));

    if (malha_exportar_obj(&ativo->malha, caminho_final)) {
        texto_anexar(app->último_caminho_obj, 0, sizeof(app->último_caminho_obj), caminho_final);
    }
}

static void SDLCALL retorno_diálogo_abrir_obj(void *dados_utilizador, const char *const *lista_ficheiros, int filtro) {
    (void)filtro;
    Aplicação *app = (Aplicação *)dados_utilizador;
    if (!app || !lista_ficheiros || !lista_ficheiros[0]) {
        return;
    }

    Modelador *mod = &app->modelador;
    Objeto_3D *imp = modelador_adicionar_objeto(mod, "Importado");
    if (!imp) {
        return;
    }

    if (malha_importar_obj(&imp->malha, lista_ficheiros[0])) {
        texto_anexar(app->último_caminho_obj, 0, sizeof(app->último_caminho_obj), lista_ficheiros[0]);
        histórico_registar(mod);
    } else {
        modelador_apagar_objetos_selecionados(mod);
    }
}

static void aplicação_abrir_diálogo_obj(Aplicação *app, bool guardar) {
    static const SDL_DialogFileFilter filtros[] = {
        { "Wavefront OBJ", "obj" },
        { "Todos os ficheiros", "*" }
    };

    const char *local_inicial = (app->último_caminho_obj[0] != '\0') ? app->último_caminho_obj : nullptr;

    if (guardar) {
        if (!modelador_objeto_ativo_const(&app->modelador)) return;
        SDL_ShowSaveFileDialog(retorno_diálogo_guardar_obj, app, app->janela, filtros, 2, local_inicial);
    } else {
        SDL_ShowOpenFileDialog(retorno_diálogo_abrir_obj, app, app->janela, filtros, 2, local_inicial, false);
    }
}

static void aplicação_processar_teclado(Aplicação *app, SDL_KeyboardEvent tecla) {
    if (outliner_processar_tecla(app, tecla) ||
        painel_lateral_processar_tecla(app, tecla) ||
        aplicação_processar_tecla_extrusão(app, tecla) ||
        entrada_numérica_processar_tecla(app, tecla)) {
        return;
    }

    Modelador *mod = &app->modelador;
    Objeto_3D *ativo = modelador_objeto_ativo(mod);
    bool ctrl = (tecla.mod & SDL_KMOD_CTRL) != 0;
    bool shift = (tecla.mod & SDL_KMOD_SHIFT) != 0;
    bool alt = (tecla.mod & SDL_KMOD_ALT) != 0;

    if (ctrl && tecla.key == SDLK_F2 && ativo) {
        outliner_iniciar_renomear(app, mod->índice_ativo);
        return;
    }

    if ((ctrl && aplicação_processar_atalhos_ctrl(app, tecla)) || aplicação_processar_tecla_escultura(mod, tecla.key)) {
        return;
    }

    switch (tecla.key) {
        case SDLK_ESCAPE: mod->em_execução = false; break;
        case SDLK_F1: case SDLK_F2: case SDLK_F3: case SDLK_F4: case SDLK_R:
            aplicação_adicionar_primitiva(app, tecla.key);
            break;
        case SDLK_TAB: mod->modo = (mod->modo == MODO_OBJETO) ? MODO_FACE : MODO_OBJETO; break;
        case SDLK_1: mod->modo = MODO_FACE; break;
        case SDLK_2: mod->modo = MODO_VÉRTICE; break;
        case SDLK_3: mod->modo = MODO_ARESTA; break;
        case SDLK_4: mod->modo = MODO_OBJETO; break;
        case SDLK_5: mod->modo = MODO_ESCULTURA; break;
        case SDLK_KP_1: câmara_definir_vista_rápida(&mod->câmara, ctrl ? VISTA_RÁPIDA_TRÁS : VISTA_RÁPIDA_FRENTE); break;
        case SDLK_KP_3: câmara_definir_vista_rápida(&mod->câmara, ctrl ? VISTA_RÁPIDA_ESQUERDA : VISTA_RÁPIDA_DIREITA); break;
        case SDLK_KP_7: câmara_definir_vista_rápida(&mod->câmara, ctrl ? VISTA_RÁPIDA_BASE : VISTA_RÁPIDA_TOPO); break;
        case SDLK_KP_5: case SDLK_P: mod->câmara.ortográfica = !mod->câmara.ortográfica; break;
        case SDLK_V: mod->modo_visualização = (Modo_Visualização)((mod->modo_visualização + 1) % VISTA_CONTAGEM); break;
        case SDLK_G: entrada_numérica_iniciar(app, FERRAMENTA_MOVER, EIXO_X); break;
        case SDLK_T: entrada_numérica_iniciar(app, FERRAMENTA_RODAR, EIXO_Y); break;
        case SDLK_X: entrada_numérica_iniciar(app, FERRAMENTA_ESCALAR, EIXO_X); break;
        case SDLK_N:
            if (ativo && shift) {
                malha_recalcular_normais_exterior(&ativo->malha);
                histórico_registar(mod);
                modelador_notificar_estado(mod, "NORMAIS RECALCULADAS PARA O EXTERIOR");
            } else if (ativo && alt) {
                malha_inverter_normais_seleção(&ativo->malha, malha_contar_triângulos_selecionados(&ativo->malha) > 0);
                histórico_registar(mod);
                modelador_notificar_estado(mod, "NORMAIS INVERTIDAS");
            } else {
                mod->sombreamento_suave = !mod->sombreamento_suave;
            }
            break;
        case SDLK_F5: mod->espelho.ativo = !mod->espelho.ativo; break;
        case SDLK_F6:
            if (mod->espelho.ativo) {
                mod->espelho.eixo = (mod->espelho.eixo == EIXO_X) ? EIXO_Y : ((mod->espelho.eixo == EIXO_Y) ? EIXO_Z : EIXO_X);
            }
            break;
        case SDLK_F7:
            if (ativo && mod->espelho.ativo && malha_aplicar_espelho(&ativo->malha, mod->espelho)) {
                mod->espelho.ativo = false;
                histórico_registar(mod);
                modelador_notificar_estado(mod, "ESPELHO APLICADO À MALHA");
            }
            break;
        case SDLK_F8:
            aplicação_executar_ação_barra(app, AÇÃO_ALTERNAR_ATRAÇÃO);
            break;
        case SDLK_F: aplicação_preencher_buracos_teclado(app); break;
        case SDLK_C:
            if (ativo && mod->modo == MODO_ARESTA && malha_colapsar_arestas_selecionadas(&ativo->malha)) {
                histórico_registar(mod);
                modelador_notificar_estado(mod, "ARESTAS COLAPSADAS");
            }
            break;
        case SDLK_LEFT: case SDLK_RIGHT: case SDLK_UP: case SDLK_DOWN: case SDLK_PAGEUP: case SDLK_PAGEDOWN:
            aplicação_mover_teclado_passo(app, tecla.key, shift);
            break;
        case SDLK_A:
            if (mod->modo == MODO_OBJETO) modelador_limpar_seleção_objetos(mod);
            else if (ativo) malha_limpar_seleção(&ativo->malha);
            break;
        case SDLK_BACKSPACE:
            if (ativo && malha_dissolver_seleção(&ativo->malha, mod->modo)) histórico_registar(mod);
            break;
        case SDLK_DELETE:
            if (mod->modo == MODO_OBJETO) {
                if (modelador_apagar_objetos_selecionados(mod)) histórico_registar(mod);
            } else if (ativo && ctrl && malha_dissolver_seleção(&ativo->malha, mod->modo)) {
                histórico_registar(mod);
            } else if (ativo && !ctrl && malha_apagar_seleção(&ativo->malha, mod->modo)) {
                histórico_registar(mod);
            }
            break;
        case SDLK_E:
            if (ativo && mod->modo == MODO_FACE) {
                if (shift) entrada_numérica_iniciar(app, FERRAMENTA_EXTRUDIR, EIXO_NENHUM);
                else modelador_iniciar_extrusão_interativa(mod);
            }
            break;
        case SDLK_I:
            if (ativo && mod->modo == MODO_FACE && malha_inserir_faces_selecionadas(&ativo->malha, 0.25f)) histórico_registar(mod);
            break;
        case SDLK_D:
            if (ativo && ((shift && malha_subdividir_suave(&ativo->malha)) || (!shift && malha_subdividir(&ativo->malha, false)))) {
                histórico_registar(mod);
            }
            break;
        case SDLK_M: aplicação_executar_fusão_teclado(app); break;
        case SDLK_S: aplicação_abrir_diálogo_obj(app, true); break;
        case SDLK_O: aplicação_abrir_diálogo_obj(app, false); break;
        default: break;
    }
}

static void aplicação_processar_eventos(Aplicação *app) {
    Modelador *mod = &app->modelador;
    mod->rato.delta_x = 0;
    mod->rato.delta_y = 0;
    mod->rato.roda = 0.0f;
    mod->rato.shift_pressionado = (SDL_GetModState() & SDL_KMOD_SHIFT) != 0;

    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        switch (evento.type) {
            case SDL_EVENT_QUIT:
                mod->em_execução = false;
                break;

            case SDL_EVENT_WINDOW_RESIZED: {
                uint32_t nova_largura = (uint32_t)evento.window.data1;
                uint32_t nova_altura = (uint32_t)evento.window.data2;

                if (nova_largura > 0 && nova_altura > 0) {
                    if (!tela_redimensionar(&mod->tela, nova_largura, nova_altura)) {
                        mod->em_execução = false;
                        break;
                    }
                    SDL_DestroyTexture(app->textura_ecrã);
                    app->textura_ecrã = SDL_CreateTexture(
                        app->renderizador_sdl,
                        SDL_PIXELFORMAT_RGBA32,
                        SDL_TEXTUREACCESS_STREAMING,
                        (int)nova_largura,
                        (int)nova_altura
                    );
                }
                break;
            }

            case SDL_EVENT_MOUSE_MOTION:
                mod->rato.x = (int32_t)evento.motion.x;
                mod->rato.y = (int32_t)evento.motion.y;
                mod->rato.delta_x += (int32_t)evento.motion.xrel;
                mod->rato.delta_y += (int32_t)evento.motion.yrel;
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if (mod->extrusão_interativa) {
                    if (evento.button.button == SDL_BUTTON_LEFT) modelador_finalizar_extrusão_interativa(mod, true);
                    else if (evento.button.button == SDL_BUTTON_RIGHT) modelador_finalizar_extrusão_interativa(mod, false);
                    break;
                }
                if (evento.button.button == SDL_BUTTON_LEFT) {
                    mod->rato.x = (int32_t)evento.button.x;
                    mod->rato.y = (int32_t)evento.button.y;
                    if (mod->rato.y >= (int32_t)mod->tela.altura - ALTURA_BARRA_ESTADO) {
                        break;
                    }
                    if (mod->rato.y < ALTURA_BARRA_SUPERIOR) {
                        outliner_terminar_renomear(app, true);
                        Ação_Barra ação = barra_superior_verificar_clique(mod);
                        if (ação != AÇÃO_NENHUMA) {
                            aplicação_executar_ação_barra(app, ação);
                        }
                    } else if (!painel_lateral_verificar_clique(app)) {
                        mod->rato.botão_esquerdo = true;
                    }
                }
                if (evento.button.button == SDL_BUTTON_RIGHT)  mod->rato.botão_direito = true;
                if (evento.button.button == SDL_BUTTON_MIDDLE) mod->rato.botão_meio = true;
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                if (evento.button.button == SDL_BUTTON_LEFT)   mod->rato.botão_esquerdo = false;
                if (evento.button.button == SDL_BUTTON_RIGHT)  mod->rato.botão_direito = false;
                if (evento.button.button == SDL_BUTTON_MIDDLE) mod->rato.botão_meio = false;
                break;

            case SDL_EVENT_MOUSE_WHEEL: {
                int32_t x0 = (int32_t)viewport_largura_útil(&mod->tela);
                if (ponto_dentro_caixa(mod->rato.x, mod->rato.y, x0 + 8, ALTURA_BARRA_SUPERIOR + 22, x0 + LARGURA_PAINEL_LATERAL - 8, ALTURA_BARRA_SUPERIOR + 154)) {
                    if (evento.wheel.y > 0.0f && app->deslocamento_outliner > 0) {
                        app->deslocamento_outliner--;
                    } else if (evento.wheel.y < 0.0f) {
                        app->deslocamento_outliner++;
                        outliner_garantir_limites(app);
                    }
                } else {
                    mod->rato.roda += evento.wheel.y;
                }
                break;
            }

            case SDL_EVENT_TEXT_INPUT:
                outliner_anexar_texto_utf8(app, evento.text.text);
                break;

            case SDL_EVENT_KEY_DOWN:
                aplicação_processar_teclado(app, evento.key);
                break;

            default:
                break;
        }
    }
    outliner_garantir_limites(app);
}

static void aplicação_atualizar_e_renderizar(Aplicação *app) {
    Modelador *mod = &app->modelador;
    modelador_processar_interação(mod);
    if (app->eixo_gizmo_anterior != EIXO_NENHUM && mod->gizmo.eixo_ativo == EIXO_NENHUM) {
        histórico_registar(mod);
    }
    app->eixo_gizmo_anterior = mod->gizmo.eixo_ativo;
    if (mod->modo == MODO_ESCULTURA && app->traço_escultura_anterior && !mod->escultura.traço_ativo) {
        histórico_registar(mod);
    }
    app->traço_escultura_anterior = mod->escultura.traço_ativo;
    janela_atualizar_título(app);
    modelador_renderizar_cena(mod);
    renderizar_painel_lateral(&mod->tela, app);
    renderizar_barra_estado(&mod->tela, app);
    if (app->textura_ecrã && mod->tela.píxeis) {
        int pitch = (int)(mod->tela.largura * sizeof(uint32_t));
        SDL_UpdateTexture(app->textura_ecrã, nullptr, mod->tela.píxeis, pitch);
        SDL_RenderClear(app->renderizador_sdl);
        SDL_RenderTexture(app->renderizador_sdl, app->textura_ecrã, nullptr, nullptr);
        SDL_RenderPresent(app->renderizador_sdl);
    }
}

static void aplicação_libertar(Aplicação *app) {
    escultura_libertar(&app->modelador.escultura);
    modelador_libertar_objetos(&app->modelador);
    tela_libertar(&app->modelador.tela);

    if (app->textura_ecrã) {
        SDL_DestroyTexture(app->textura_ecrã);
    }
    if (app->renderizador_sdl) {
        SDL_DestroyRenderer(app->renderizador_sdl);
    }
    if (app->janela) {
        SDL_DestroyWindow(app->janela);
    }
    SDL_Quit();
}

int main(int argc, char *argv[]) {
    Aplicação app;
    if (!aplicação_inicializar(&app, 1024, 768)) {
        aplicação_libertar(&app);
        return 1;
    }

    if (argc > 1 && argv[1] && argv[1][0] != '\0') {
        Objeto_3D *imp = modelador_adicionar_objeto(&app.modelador, "Importado");
        if (imp && malha_importar_obj(&imp->malha, argv[1])) {
            texto_anexar(app.último_caminho_obj, 0, sizeof(app.último_caminho_obj), argv[1]);
            histórico_registar(&app.modelador);
        } else if (imp) {
            modelador_apagar_objetos_selecionados(&app.modelador);
        }
    }

    while (app.modelador.em_execução) {
        aplicação_processar_eventos(&app);
        aplicação_atualizar_e_renderizar(&app);
    }

    aplicação_libertar(&app);
    return 0;
}

/* ============================================================================
 * INSTRUÇÕES DE UTILIZAÇÃO E COMPILAÇÃO
 * ============================================================================
 *
 * COMPILAÇÃO (GCC / Clang com C23 e sanitizadores):
 *   gcc -fsanitize=address,leak -g -lSDL3 -O3 -std=c23 -Wall -Wextra -Wpedantic modelador.c -o modelador
 *
 * CONTROLOS DA CÂMARA E VISTAS RÁPIDAS:
 *   - Botão Direito (arrastar) : Orbitar em torno do alvo
 *   - Botão do Meio (arrastar) : Translação lateral (Pan)
 *   - Roda do Rato             : Aproximar / Afastar (Zoom)
 *   - [Numpad 5] / [P]         : Alternar projeção Perspetiva / Ortográfica
 *   - [Numpad 1]               : Vista Frontal (com Ctrl: Vista Traseira)
 *   - [Numpad 3]               : Vista Direita (com Ctrl: Vista Esquerda)
 *   - [Numpad 7]               : Vista de Topo (com Ctrl: Vista de Base)
 *
 * SELEÇÃO E MANIPULAÇÃO (Rato):
 *   - Botão Esquerdo (clicar)   : Selecionar Objeto, Face, Vértice ou Aresta
 *   - Botão Esquerdo (arrastar) : Manipular o Gizmo 3D nos eixos X, Y ou Z
 *   - Shift + Botão Esquerdo    : Adicionar ou remover elemento/objeto da seleção múltipla
 *   - Arrastar no Vazio         : Seleção por Caixa (retângulo 2D no ecrã)
 *   - Shift + Caixa             : Acumular elementos/objetos da caixa na seleção atual
 *
 * PAINEL LATERAL E OUTLINER (Rato / Teclado):
 *   - Clicar no objeto         : Selecionar e tornar objeto ativo
 *   - Clicar em [V] / [ ]      : Alternar visibilidade do objeto na cena
 *   - Duplo clique / [Ctrl+F2] : Renomear objeto ativo (Enter confirma, Esc cancela)
 *   - Campos Numéricos         : Clicar em Posição, Rotação, Escala, Raio ou Força para editar
 *   - Paleta de Cores          : Aplicar cor às faces selecionadas (ou a todo o objeto)
 *
 * MODOS DE EDIÇÃO E VISUALIZAÇÃO (Teclado / Barra Superior):
 *   - [Tab]       : Alternar entre Modo Objeto e Modo Face
 *   - [1]         : Modo Face
 *   - [2]         : Modo Vértice
 *   - [3]         : Modo Aresta
 *   - [4]         : Modo Objeto
 *   - [5]         : Modo Escultura
 *   - [V]         : Alternar Modo de Visualização (Sólido+Arame / Sólido / Arame / Raio-X / Normais)
 *   - [N]         : Alternar entre sombreamento suave e plano
 *   - [Shift + N] : Recalcular normais consistentemente para o exterior
 *   - [Alt + N]   : Inverter normais das faces selecionadas (ou de toda a malha)
 *
 * MODO ESCULTURA (Objeto Ativo):
 *   - Botão Esquerdo (arrastar) : Aplicar pincel ativo na superfície da malha
 *   - [Q]                       : Pincel Insuflar (desloca vértices ao longo da normal)
 *   - [W]                       : Pincel Suavizar (média laplaciana dos vizinhos)
 *   - [H]                       : Pincel Agarrar (arrasta área no plano da câmara)
 *   - Ctrl + Botão Esquerdo     : Inverter direção do pincel Insuflar (esculpir para dentro)
 *   - Shift + Botão Esquerdo    : Suavização rápida temporária durante o traço
 *   - [[] / []]                 : Diminuir / Aumentar raio do pincel
 *   - [-] / [+]                 : Diminuir / Aumentar força do pincel
 *
 * FERRAMENTAS DO GIZMO E ENTRADA NUMÉRICA MODAL:
 *   - [G] : Ferramenta Mover (Translação) e inicia modo numérico
 *   - [T] : Ferramenta Rodar (Rotação em radianos) e inicia modo numérico
 *   - [X] : Ferramenta Escalar (Escala) e inicia modo numérico
 *   - [Shift + E] : Iniciar extrusão com distância numérica exata (no Modo Face)
 *   - Durante o modo numérico:
 *       * [X] / [Y] / [Z] : Escolher eixo antes de digitar dígitos
 *       * [0-9], [-], [.] : Digitar valor numérico exato
 *       * [Backspace]     : Apagar último carácter
 *       * [Enter]         : Confirmar e aplicar transformação
 *       * [ESC]           : Cancelar entrada numérica
 *
 * GESTÃO DE OBJETOS NA CENA (Modo Objeto):
 *   - [Ctrl + D] : Duplicar objetos selecionados na cena
 *   - [Ctrl + J] : Juntar todos os objetos selecionados no objeto ativo
 *   - [Ctrl + A] : Aplicar posição, rotação e escala à malha do objeto ativo
 *   - [Ctrl + I] : Inverter seleção de objetos visíveis na cena
 *   - [Delete]   : Remover os objetos selecionados da cena
 *
 * ADICIONAR PRIMITIVAS 3D À CENA:
 *   - [F1] / [R] : Adicionar Cubo
 *   - [F2]       : Adicionar Plano
 *   - [F3]       : Adicionar Cilindro
 *   - [F4]       : Adicionar Esfera UV
 *
 * ESPELHAMENTO E SIMETRIA EM TEMPO REAL (Objeto Ativo):
 *   - [F5] : Ativar / Desativar espelho não-destrutivo (com recorte central)
 *   - [F6] : Alternar eixo de simetria (X / Y / Z)
 *   - [F7] : Aplicar espelho definitivamente e fundir a costura central
 *
 * OPERAÇÕES DE MODELAÇÃO E FICHEIROS (Objeto Ativo):
 *   - [E]                       : Extrudir faces selecionadas em 0.5 unidades (no Modo Face)
 *   - [Ctrl + D]                : Duplicar elementos selecionados (faces, arestas ou vértices)
 *   - [D]                       : Subdividir toda a malha
 *   - [Shift + D]               : Subdividir suavemente toda a malha (Loop Subdivision)
 *   - [M]                       : Fundir vértices próximos (selecionados ou duplicados)
 *   - [C]                       : Colapsar arestas selecionadas no ponto médio (no Modo Aresta)
 *   - [I]                       : Inserir face (Inset) nas faces selecionadas (no Modo Face)
 *   - [Delete]                  : Apagar elementos selecionados (em Modo Face, Vértice ou Aresta)
 *   - [Ctrl + Delete / Backsp.] : Dissolver arestas ou vértices selecionados sem deixar buracos
 *   - [F]                       : Preencher buracos (contorno selecionado ou todos)
 *   - [A]                       : Limpar seleção atual (objetos ou elementos da malha)
 *   - [Ctrl + A]                : Selecionar todos os elementos (nos Modos Face, Vértice ou Aresta)
 *   - [Ctrl + I]                : Inverter seleção atual (nos Modos Face, Vértice ou Aresta)
 *   - [Ctrl + +] / [Ctrl + -]   : Crescer / Encolher seleção pelos vértices partilhados (Modos de Edição)
 *   - [S]                       : Exportar malha do objeto ativo para "modelo_exportado.obj"
 *   - [O]                       : Importar "modelo_exportado.obj" como novo objeto na cena
 *   - [Setas / PgUp / PgDn]     : Mover seleção em passos fixos (0.25; com Shift: passo fino 0.05)
 *
 * HISTÓRICO DE AÇÕES:
 *   - [Ctrl + Z]           : Desfazer (Undo)
 *   - [Ctrl + Y]           : Refazer (Redo)
 *   - [Ctrl + Shift + Z]   : Refazer (Redo alternativo)
 *
 * SISTEMA:
 *   - [ESC] : Sair da aplicação
 * ============================================================================ */
