#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    float x;
    float z;
} PontoPlano2D;

typedef struct {
    float x, y, z;
} Vetor3;

typedef struct {
    float x, y, z, w;
} Vetor4;

typedef struct {
    float m[4][4];
} Matriz4;

typedef enum {
    PLATAFORMA_NORMAL = 0,
    PLATAFORMA_ELÁSTICA,
    PLATAFORMA_FRÁGIL,
    PLATAFORMA_GELO,
    PLATAFORMA_CÍCLICA,
    PLATAFORMA_INTERRUPTOR,
    PLATAFORMA_FECHADURA,
    PLATAFORMA_ESTEIRA,
    PLATAFORMA_IMPULSO,
    PLATAFORMA_PORTAL,
    PLATAFORMA_GRAVIDADE,
    PLATAFORMA_ÁGUA,
    TOTAL_TIPOS_PLATAFORMA,
} TipoPlataforma;

typedef struct {
    Vetor3 posição;
    Vetor3 posição_base;
    Vetor3 rotação;
    int canal_fechadura;
    int índice_plataforma_pai;
    uint32_t cor;
    bool coletada;
} Chave;

typedef struct {
    Vetor3 posição;
    Vetor3 tamanho_base;
    float altura_corrente;
    float força_ascendente;
    float rotação_hélices;
    float temporizador_partículas;
} Ventoinha;

typedef struct {
    Vetor3 posição;
    Vetor3 posição_base;
    Vetor3 rotação;
    float fase_flutuação;
    int valor_pontos;
    int índice_plataforma_pai;
    bool coletado;
} Colecionável;

typedef struct {
    Vetor3 ponto_inicial;
    Vetor3 ponto_final;
    float velocidade;
    uint32_t cor;
} Tirolesa;

typedef struct {
    Vetor3 posição;
    float alcance;
    uint32_t cor;
} Gancho;

constexpr size_t MÁX_GANCHOS = 8;
constexpr size_t MÁX_TIROLESAS = 8;

typedef struct {
    Vetor3 posição;
    Vetor3 posição_base;
    Vetor3 amplitude;
    float frequência;
    Vetor3 tamanho;
    Vetor3 rotação;
    Vetor3 velocidade;
    uint32_t cor;

    bool no_chão;
    bool a_saltar;
    bool na_parede;
    Vetor3 normal_parede;
    float tempo_salto_parede;
    bool salto_premido_antes;
    bool no_gelo;
    int saltos_restantes;
    bool a_planar;
    bool pode_planar;
    bool gravidade_invertida;

    bool agachado;
    float tempo_agachado;
    float altura_base;

    bool salto_bomba_ativo;
    float tempo_preparação_salto_bomba;
    bool agachar_premido_antes;

    bool agarrado_borda;
    Vetor3 normal_borda;
    float tempo_largar_borda;

    bool na_tirolesa;
    int índice_tirolesa;
    float progresso_tirolesa;
    float tempo_largar_tirolesa;

    TipoPlataforma tipo;
    bool pisada;
    bool destruída;
    float temporizador_estado;
    float duração_visível;
    float duração_oculta;
    float desfasamento_ciclo;
    int canal_interruptor;
    int canal_fechadura;

    float temporizador_coyote;
    float temporizador_buffer_salto;

    Vetor3 velocidade_angular;
    Vetor3 normal_chão;

    float guinada_visual;
    Vetor3 escala_visual;
    float fase_corrida;

    Vetor3 velocidade_esteira;
    int canal_portal;
    float tempo_recarga_portal;

    bool no_gancho;
    int índice_gancho;
    float comprimento_corda;
    float tempo_largar_gancho;
    bool gancho_premido_antes;

    bool na_água;
    float oxigénio;
    float temporizador_bolhas;
} Entidade;

typedef enum {
    INIMIGO_PATRULHA = 0,
    INIMIGO_SALTADOR,
    INIMIGO_PERSEGUIDOR,
    INIMIGO_ESPINHOS,
    INIMIGO_BLINDADO,
    INIMIGO_ESCUDO,
    INIMIGO_TORRETA,
    INIMIGO_BOMBARDEIRO,
    INIMIGO_EXPLOSIVO,
    TOTAL_TIPOS_INIMIGO,
} TipoInimigo;

typedef struct {
    TipoInimigo tipo;
    Vetor3 posição;
    Vetor3 ponto_inicial;
    Vetor3 ponto_final;
    Vetor3 tamanho;
    Vetor3 rotação;
    float velocidade;
    float progresso;
    int direção;
    float fase_salto;
    float altura_salto;
    float raio_deteção;
    float intervalo_disparo;
    float temporizador_disparo;
    int índice_plataforma_pai;
    bool blindagem_ativa;
    float temporizador_atordoamento;
    bool derrotado;
} Inimigo;

typedef struct {
    Vetor3 posição;
    Vetor3 tamanho_base;
    int canal_alvo;
    float duração_ativa;
    float tempo_restante;
} Interruptor;

typedef struct {
    Vetor3 posição;
    Vetor3 velocidade;
    Vetor3 rotação;
    float tamanho_inicial;
    float tempo_vida;
    float duração_total;
    uint32_t cor;
    bool ativa;
} Partícula;

typedef struct {
    Vetor3 posição;
    Vetor3 direção_disparo;
    float intervalo_disparo;
    float desfasamento_inicial;
    float velocidade_projétil;
    float duração_projétil;
    float temporizador;
} Canhão;

typedef struct {
    Vetor3 posição;
    Vetor3 velocidade;
    float tempo_restante;
    bool ativo;
} Projétil;

typedef enum {
    POWERUP_NENHUM = 0,
    POWERUP_SALTO_TRIPLO,    // Ciano: permite até 3 saltos seguidos
    POWERUP_INVENCIBILIDADE, // Dourado: derrota inimigos ao contacto e ignora projéteis/espinhos
    POWERUP_VELOCIDADE,      // Magenta: aumenta velocidade máxima e aceleração
    POWERUP_ÍMAN,            // Verde: atrai colecionáveis próximos
    POWERUP_BAIXA_GRAVIDADE, // Azul-celeste: reduz gravidade e suaviza a queda
    POWERUP_CONGELAR_TEMPO,  // Branco-glacial: imobiliza inimigos, canhões, projéteis e plataformas
    TOTAL_TIPOS_POWERUP,
} TipoPowerUp;

typedef struct {
    TipoPowerUp tipo;
    Vetor3 posição;
    Vetor3 posição_base;
    Vetor3 rotação;
    float duração_efeito;
    float tempo_regeneração;
    int índice_plataforma_pai;
    bool coletado;
} PowerUp;

constexpr size_t MÁX_POWERUPS = 8;

typedef struct {
    Vetor3 posição;
    float guinada;          // Yaw (radianos)
    float arfagem;          // Pitch (radianos)
    float campo_visão;      // FOV atual (radianos)
    float campo_visão_base; // FOV base (radianos)
    float plano_próximo;
    float plano_distante;
    float distância;        // Distância orbital ao jogador
} Câmara;

typedef enum {
    TEXTURA_NENHUMA = 0,
    TEXTURA_XADREZ,
    TEXTURA_ALVO,
    TEXTURA_FISSURAS,
    TEXTURA_GELO,
    TEXTURA_CÍCLICA,
    TEXTURA_ESTEIRA,
    TEXTURA_PORTAL,
    TEXTURA_SOMBRA_SUAVE,
} TipoTextura;

typedef struct {
    float passo_x_w0, passo_y_w0;
    float passo_x_w1, passo_y_w1;
    float passo_x_w2, passo_y_w2;
    float dz_dx, dinv_w_dx;
    float duw_dx, dvw_dx;
    float luz;
    uint32_t cor;
    uint32_t cor_nevoeiro;
    TipoTextura textura;
    float tempo;
} GradientesTriângulo;

typedef struct {
    Vetor4 posição;
    PontoPlano2D uv;
} VérticeProjeção;

typedef struct {
    float x, y, z, inv_w;
    float u_sobre_w, v_sobre_w;
} VérticeEcrã;

typedef struct {
    uint32_t* píxeis;       // Buffer de cor RGBA8888
    float* profundidade;    // Z-Buffer
    uint32_t* linha_pós;    // Buffer auxiliar dinâmico para pós-processamento
    int largura;
    int altura;
} Tela;

constexpr int TAXA_AMOSTRAGEM_ÁUDIO = 44100;
constexpr int VIDAS_INICIAIS = 3;
constexpr float DURAÇÃO_INVULNERABILIDADE = 1.6f;

typedef enum {
    SOM_SALTO = 0,
    SOM_SALTO_DUPLO,
    SOM_SALTO_PAREDE,
    SOM_ATERRAGEM,
    SOM_TRAMPOLIM,
    SOM_PLATAFORMA_FRÁGIL,
    SOM_QUEDA,
    SOM_OBJETIVO,
    SOM_COLECIONÁVEL,
    SOM_DERROTAR_INIMIGO,
    SOM_INTERRUPTOR,
    SOM_PONTO_CONTROLO,
    SOM_DISPARO_CANHÃO,
    SOM_CHAVE,
    SOM_FECHADURA,
    SOM_DANO,
    SOM_ESCUDO_RICOCHETE,
    SOM_POWERUP,
    SOM_GANCHO,
    SOM_TIROLESA,
    SOM_PORTAL,
    SOM_GRAVIDADE,
    SOM_SALTO_BOMBA,
    SOM_SALTO_LONGO,
    SOM_BOLHA_ÁGUA,
} TipoSom;

typedef enum {
    ONDA_SENO = 0,
    ONDA_QUADRADA,
    ONDA_TRIANGULAR,
    ONDA_RUÍDO,
} FormaOnda;

typedef struct {
    bool ativo;
    FormaOnda onda;
    float fase;
    float freq_inicial;
    float freq_final;
    float volume;
    float tempo_decorrido;
    float duração;
} CanalÁudio;

constexpr size_t MÁX_VOZES_ACORDE = 4;

typedef struct {
    float freq_melodia;
    float freq_baixo;
    float freqs_acorde[MÁX_VOZES_ACORDE];
    float duração;
} NotaMusical;

constexpr size_t MÁX_CANAIS_ÁUDIO   = 8;

typedef struct {
    SDL_AudioStream* fluxo;
    CanalÁudio canais[MÁX_CANAIS_ÁUDIO];
    uint32_t semente_ruído;
    size_t índice_nota_música;
    float tempo_nota_música;
    float fase_melodia;
    float fase_baixo;
    float fase_arpejo;
    float fases_acorde[MÁX_VOZES_ACORDE];
    float fase_bumbo;
    float amostra_filtro_música;
    float amostra_ruído_caixa;
    float corte_filtro_música;
    float intensidade_percussão;
    float multiplicador_andamento;
    size_t tema_musical;
    bool música_ativa;
} SistemaÁudio;

typedef struct {
    Vetor3 posição;
    Vetor3 posição_renascimento;
    bool ativado;
} PontoControlo;

typedef enum {
    FASE_MENU = 0,
    FASE_A_JOGAR,
    FASE_PAUSA,
    FASE_DERROTA,
    FASE_VITÓRIA,
    FASE_EDITOR,
} FaseJogo;

typedef enum {
    ELEMENTO_PLATAFORMA = 0,
    ELEMENTO_COLECIONÁVEL,
    ELEMENTO_INIMIGO,
    ELEMENTO_VENTOINHA,
    ELEMENTO_CANHÃO,
    ELEMENTO_CHAVE,
    ELEMENTO_POWERUP,
    ELEMENTO_PONTO_CONTROLO,
    ELEMENTO_OBJETIVO,
    ELEMENTO_TIROLESA,
    ELEMENTO_GANCHO,
    ELEMENTO_INTERRUPTOR,
    TOTAL_CATEGORIAS_EDITOR,
} CategoriaElementoEditor;

constexpr size_t MÁX_HISTÓRICO_EDITOR = 32;
constexpr size_t MÁX_PLATAFORMAS = 32;
constexpr size_t MÁX_PONTOS_CONTROLO = 8;
constexpr size_t MÁX_COLECIONÁVEIS = 32;
constexpr size_t MÁX_INIMIGOS = 16;
constexpr size_t MÁX_VENTOINHAS = 8;
constexpr size_t MÁX_INTERRUPTORES = 8;
constexpr size_t MÁX_CANHÕES = 16;
constexpr size_t MÁX_CHAVES = 8;
constexpr size_t MÁX_PARTÍCULAS = 64;
constexpr size_t MÁX_PROJÉTEIS = 64;

typedef struct {
    Vetor3 posição_inicial;
    Vetor3 posição_objetivo;
    Entidade plataformas[MÁX_PLATAFORMAS];
    size_t total_plataformas;
    Colecionável colecionáveis[MÁX_COLECIONÁVEIS];
    size_t total_colecionáveis;
    Inimigo inimigos[MÁX_INIMIGOS];
    size_t total_inimigos;
    Ventoinha ventoinhas[MÁX_VENTOINHAS];
    size_t total_ventoinhas;
    Canhão canhões[MÁX_CANHÕES];
    size_t total_canhões;
    Chave chaves[MÁX_CHAVES];
    size_t total_chaves;
    PowerUp powerups[MÁX_POWERUPS];
    size_t total_powerups;
    PontoControlo pontos_controlo[MÁX_PONTOS_CONTROLO];
    size_t total_pontos_controlo;
    Tirolesa tirolesas[MÁX_TIROLESAS];
    size_t total_tirolesas;
    Gancho ganchos[MÁX_GANCHOS];
    size_t total_ganchos;
    Interruptor interruptores[MÁX_INTERRUPTORES];
    size_t total_interruptores;
} InstânciaNívelEditor;

typedef enum {
    ARRASTO_NENHUM = 0,
    ARRASTO_PLANO_XZ,
    ARRASTO_PONTO_INICIAL,
    ARRASTO_PONTO_FINAL,
} ModoArrastoEditor;

typedef enum {
    BOTÃO_EDITOR_NENHUM = 0,
    BOTÃO_EDITOR_CATEGORIA_BASE = 100,
    BOTÃO_EDITOR_SUBTIPO_MENOS = 200,
    BOTÃO_EDITOR_SUBTIPO_MAIS,
    BOTÃO_EDITOR_PLANO_DESCER,
    BOTÃO_EDITOR_PLANO_SUBIR,
    BOTÃO_EDITOR_ZOOM_APROXIMAR,
    BOTÃO_EDITOR_ZOOM_AFASTAR,
    BOTÃO_EDITOR_GRELHA,
    BOTÃO_EDITOR_DESFAZER,
    BOTÃO_EDITOR_REFAZER,
    BOTÃO_EDITOR_DUPLICAR,
    BOTÃO_EDITOR_APAGAR,
    BOTÃO_EDITOR_GUARDAR,
    BOTÃO_EDITOR_CARREGAR,
    BOTÃO_EDITOR_TESTAR,
    BOTÃO_PROP_POS_X_MENOS = 300,
    BOTÃO_PROP_POS_X_MAIS,
    BOTÃO_PROP_POS_Y_MENOS,
    BOTÃO_PROP_POS_Y_MAIS,
    BOTÃO_PROP_POS_Z_MENOS,
    BOTÃO_PROP_POS_Z_MAIS,
    BOTÃO_PROP_TAM_X_MENOS,
    BOTÃO_PROP_TAM_X_MAIS,
    BOTÃO_PROP_TAM_Y_MENOS,
    BOTÃO_PROP_TAM_Y_MAIS,
    BOTÃO_PROP_TAM_Z_MENOS,
    BOTÃO_PROP_TAM_Z_MAIS,
    BOTÃO_PROP_ROT_Y_MENOS,
    BOTÃO_PROP_ROT_Y_MAIS,
    BOTÃO_PROP_EXTRA_MENOS,
    BOTÃO_PROP_EXTRA_MAIS,
    BOTÃO_PROP_DESSELECIONAR,
} AçãoBotãoEditor;

typedef struct {
    Vetor3 cursor;
    Vetor3 alvo_câmara;
    float distância_câmara_anterior;
    CategoriaElementoEditor categoria;
    int subtipo;
    int índice_selecionado;
    CategoriaElementoEditor categoria_selecionada;
    int índice_alvo_raio;
    CategoriaElementoEditor categoria_alvo_raio;
    bool grelha_ativa;
    float passo_grelha;
    float temporizador_guardado;
    float rato_x;
    float rato_y;
    bool a_rodar_câmara;
    float altura_plano_construção;
    ModoArrastoEditor modo_arrasto;
    ModoArrastoEditor pega_sob_rato;
    ModoArrastoEditor ponto_secundário_alvo;
    Vetor3 ponto_início_arrasto;
    Vetor3 pos_início_arrasto;
    Vetor3 tam_início_arrasto;
    Vetor3 rot_início_arrasto;
    bool houve_alteração_arrasto;
    AçãoBotãoEditor botão_premido;
    float temporizador_repetição_botão;
    InstânciaNívelEditor histórico[MÁX_HISTÓRICO_EDITOR];
    size_t total_histórico;
    size_t índice_histórico;
    bool histórico_inicializado;
} EstadoEditor;

typedef struct {
    Vetor3 posição_inicial;
    Vetor3 posição_objetivo;
    uint32_t cor_céu;

    Entidade plataformas[MÁX_PLATAFORMAS];
    size_t total_plataformas;

    PontoControlo pontos_controlo[MÁX_PONTOS_CONTROLO];
    size_t total_pontos_controlo;

    Colecionável colecionáveis[MÁX_COLECIONÁVEIS];
    size_t total_colecionáveis;

    Inimigo inimigos[MÁX_INIMIGOS];
    size_t total_inimigos;

    Ventoinha ventoinhas[MÁX_VENTOINHAS];
    size_t total_ventoinhas;

    Interruptor interruptores[MÁX_INTERRUPTORES];
    size_t total_interruptores;

    Canhão canhões[MÁX_CANHÕES];
    size_t total_canhões;

    Chave chaves[MÁX_CHAVES];
    size_t total_chaves;

    Tirolesa tirolesas[MÁX_TIROLESAS];
    size_t total_tirolesas;

    PowerUp powerups[MÁX_POWERUPS];
    size_t total_powerups;

    Gancho ganchos[MÁX_GANCHOS];
    size_t total_ganchos;
} DefiniçãoNível;

typedef struct {
    Entidade jogador;
    Entidade objetivo;
    Vetor3 posição_inicial_jogador;
    uint32_t cor_céu;
    size_t nível_atual;
    size_t nível_selecionado_menu;
    FaseJogo fase_atual;

    Entidade plataformas[MÁX_PLATAFORMAS];
    size_t total_plataformas;
    Colecionável colecionáveis[MÁX_COLECIONÁVEIS];
    size_t total_colecionáveis;
    Inimigo inimigos[MÁX_INIMIGOS];
    size_t total_inimigos;
    Ventoinha ventoinhas[MÁX_VENTOINHAS];
    size_t total_ventoinhas;
    Interruptor interruptores[MÁX_INTERRUPTORES];
    size_t total_interruptores;
    Canhão canhões[MÁX_CANHÕES];
    size_t total_canhões;
    Projétil projéteis[MÁX_PROJÉTEIS];
    Tirolesa tirolesas[MÁX_TIROLESAS];
    size_t total_tirolesas;

    PowerUp powerups[MÁX_POWERUPS];
    size_t total_powerups;
    TipoPowerUp powerup_ativo;
    float tempo_powerup_restante;
    float duração_powerup_total;

    int pontuação;
    int vidas;
    float tempo_invulnerável;
    float tempo_nível;

    PontoControlo pontos_controlo[MÁX_PONTOS_CONTROLO];
    size_t total_pontos_controlo;
    bool colecionáveis_guardados[MÁX_COLECIONÁVEIS];
    int pontuação_guardada;
    Chave chaves[MÁX_CHAVES];
    size_t total_chaves;
    bool chaves_guardadas[MÁX_CHAVES];
    bool fechaduras_abertas[MÁX_PLATAFORMAS];
    bool fechaduras_guardadas[MÁX_PLATAFORMAS];

    int total_coletados;
    Partícula partículas[MÁX_PARTÍCULAS];
    uint32_t semente_aleatória;
    Câmara câmara;
    Matriz4 projeção;
    float tempo_decorrido;

    float intensidade_tremor;
    float flash_dano;

    EstadoEditor editor;

    Gancho ganchos[MÁX_GANCHOS];
    size_t total_ganchos;
} EstadoJogo;

typedef struct {
    bool colidiu;
    Vetor3 normal_mundo;
    float penetração;
} ResultadoColisão;

typedef struct {
    Entidade caixa;
    TipoTextura textura;
    float distância_quadrada;
} ItemTransparente;

// ============================================================================
// 2. MATEMÁTICA SEM BIBLIOTECAS (Aproximações Polinomiais / Séries)
// ============================================================================

constexpr float PI          = 3.14159265358979323846f;
constexpr float DOIS_PI     = 6.28318530717958647692f;
constexpr float MEIO_PI     = 1.57079632679489661923f;
constexpr float INV_DOIS_PI = 0.15915494309189533577f;

// Normaliza qualquer ângulo para o intervalo [-PI, PI]
float matemática_normalizar_ângulo(float radianos);

// Aproximação rápida de seno e cosseno (Bhaskara I ou Taylor reduzido)
float matemática_seno(float radianos);
float matemática_cosseno(float radianos);
float matemática_tangente(float radianos);
float matemática_arco_tangente2(float y, float x);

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

void rasterizar_triângulo(Tela* tela, VérticeProjeção v0, VérticeProjeção v1, VérticeProjeção v2, float luz, uint32_t cor, uint32_t cor_nevoeiro, TipoTextura textura, float tempo);
void desenhar_caixa(Tela* tela, Entidade caixa, Matriz4 vista_projeção, Vetor3 posição_câmara, Vetor3 direção_luz, uint32_t cor_nevoeiro, TipoTextura textura, float tempo);
void desenhar_sombra_projetada(Tela* tela, Entidade entidade, const Entidade* plataformas, size_t total_plataformas, Matriz4 vista_projeção, uint32_t cor_nevoeiro);
void desenhar_octaedro(Tela* tela, Entidade forma, Matriz4 vista_projeção, Vetor3 posição_câmara, Vetor3 direção_luz, uint32_t cor_nevoeiro, TipoTextura textura, float tempo);
void desenhar_pirâmide(Tela* tela, Entidade forma, Matriz4 vista_projeção, Vetor3 posição_câmara, Vetor3 direção_luz, uint32_t cor_nevoeiro, TipoTextura textura, float tempo);
void desenhar_prisma(Tela* tela, Entidade forma, Matriz4 vista_projeção, Vetor3 posição_câmara, Vetor3 direção_luz, uint32_t cor_nevoeiro, TipoTextura textura, float tempo);

// ============================================================================
// 5. FÍSICA, COLISÕES E LÓGICA DO JOGO
// ============================================================================

bool verificar_colisão_aabb(Entidade a, Entidade b);
void atualizar_câmara(Câmara* câmara, Entidade alvo, TipoPowerUp powerup_ativo, float delta_tempo);
void atualizar_plataformas(Entidade* plataformas, size_t total_plataformas, float tempo_decorrido, float delta_tempo);
void inicializar_nível(EstadoJogo* jogo, int largura_tela, int altura_tela);
void carregar_nível(EstadoJogo* jogo, size_t índice_nível);
void renderizar_jogo(Tela* tela, const EstadoJogo* jogo);
bool inicializar_áudio(SistemaÁudio* áudio);
void libertar_áudio(SistemaÁudio* áudio);
void tocar_som(SistemaÁudio* áudio, TipoSom tipo);
void tocar_som_posicional(SistemaÁudio* áudio, TipoSom tipo, Vetor3 origem_som, Vetor3 posição_ouvinte, float alcance_máximo);
void atualizar_áudio(SistemaÁudio* áudio, float delta_tempo);
void resolver_colisões_jogador(Entidade* jogador, Entidade* plataformas, size_t total_plataformas, TipoPowerUp powerup_ativo, SistemaÁudio* áudio, float delta_tempo);
void atualizar_física(
    Entidade* jogador,
    const bool* estado_teclado,
    const Entidade* plataformas,
    size_t total_plataformas,
    float guinada_câmara,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio,
    float delta_tempo
);

void atualizar_jogo(EstadoJogo* jogo, const bool* estado_teclado, SistemaÁudio* áudio, float delta_tempo);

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

// Gera um inteiro pseudoaleatório de 32 bits (Xorshift32)
static inline uint32_t próximo_aleatório_u32(uint32_t* semente) {
    uint32_t x = *semente;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *semente = x;
    return x;
}

// Devolve um float no intervalo [-1.0f, 1.0f]
static inline float aleatório_simétrico(uint32_t* semente) {
    uint32_t bits = próximo_aleatório_u32(semente) & 0x00FFFFFFu;
    return ((float)bits / (float)0x007FFFFFu) - 1.0f;
}

// Reduz qualquer ângulo para o intervalo [-PI, PI] sem usar fmodf
float matemática_normalizar_ângulo(float radianos) {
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
float matemática_seno(float radianos) {
    float x = matemática_normalizar_ângulo(radianos);

    constexpr float B = 4.0f / PI;
    constexpr float C = -4.0f / (PI * PI);
    constexpr float P = 0.225f;

    float y = B * x + C * x * valor_absoluto(x);
    return P * (y * valor_absoluto(y) - y) + y;
}

// cos(x) = sin(x + PI/2)
float matemática_cosseno(float radianos) {
    return matemática_seno(radianos + MEIO_PI);
}

float matemática_tangente(float radianos) {
    float cos_val = matemática_cosseno(radianos);
    if (valor_absoluto(cos_val) < 1e-6f) {
        return cos_val >= 0.0f ? 1e6f : -1e6f;
    }
    return matemática_seno(radianos) / cos_val;
}

float matemática_arco_tangente2(float y, float x) {
    if (x == 0.0f) {
        if (y > 0.0f) return MEIO_PI;
        if (y < 0.0f) return -MEIO_PI;
        return 0.0f;
    }

    float abs_y = valor_absoluto(y);
    float abs_x = valor_absoluto(x);
    float a = mínimo(abs_x, abs_y) / máximo(abs_x, abs_y);
    float s = a * a;

    float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;
    if (abs_y > abs_x) r = MEIO_PI - r;
    if (x < 0.0f) r = PI - r;
    if (y < 0.0f) r = -r;
    return r;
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

static Vetor3 rodar_vetor_y(Vetor3 v, float radianos) {
    float s = matemática_seno(radianos);
    float c = matemática_cosseno(radianos);
    return (Vetor3){
        v.x * c + v.z * s,
        v.y,
        -v.x * s + v.z * c
    };
}

static Vetor3 projetar_no_plano(Vetor3 vetor, Vetor3 normal) {
    float comp_normal = vetor3_produto_interno(vetor, normal);
    return vetor3_subtrair(vetor, vetor3_escalar(normal, comp_normal));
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

static Matriz4 obter_matriz_rotação(Vetor3 rotação) {
    Matriz4 rot_x = matriz4_rotação_x(rotação.x);
    Matriz4 rot_y = matriz4_rotação_y(rotação.y);
    Matriz4 rot_z = matriz4_rotação_z(rotação.z);
    return matriz4_multiplicar(matriz4_multiplicar(rot_z, rot_x), rot_y);
}

static Vetor3 rodar_local_para_mundo(Vetor3 v, Matriz4 rot) {
    return (Vetor3){
        v.x * rot.m[0][0] + v.y * rot.m[1][0] + v.z * rot.m[2][0],
        v.x * rot.m[0][1] + v.y * rot.m[1][1] + v.z * rot.m[2][1],
        v.x * rot.m[0][2] + v.y * rot.m[1][2] + v.z * rot.m[2][2]
    };
}

// A inversa de uma rotação ortogonal é a sua transposta
static Vetor3 rodar_mundo_para_local(Vetor3 v, Matriz4 rot) {
    return (Vetor3){
        v.x * rot.m[0][0] + v.y * rot.m[0][1] + v.z * rot.m[0][2],
        v.x * rot.m[1][0] + v.y * rot.m[1][1] + v.z * rot.m[1][2],
        v.x * rot.m[2][0] + v.y * rot.m[2][1] + v.z * rot.m[2][2]
    };
}

Matriz4 matriz4_rotação_x(float radianos) {
    float s = matemática_seno(radianos);
    float c = matemática_cosseno(radianos);
    return (Matriz4){{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f,  c,    s,   0.0f },
        { 0.0f, -s,    c,   0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_y(float radianos) {
    float s = matemática_seno(radianos);
    float c = matemática_cosseno(radianos);
    return (Matriz4){{
        {  c,   0.0f, -s,   0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        {  s,   0.0f,  c,   0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

Matriz4 matriz4_rotação_z(float radianos) {
    float s = matemática_seno(radianos);
    float c = matemática_cosseno(radianos);
    return (Matriz4){{
        {  c,    s,   0.0f, 0.0f },
        { -s,    c,   0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
}

// Matriz de Vista (LookAt) em sistema de mão esquerda (+Z aponta para dentro do ecrã)
Matriz4 matriz4_vista(Câmara câmara) {
    float cos_arfagem = matemática_cosseno(câmara.arfagem);
    Vetor3 frente = {
        matemática_seno(câmara.guinada) * cos_arfagem,
        matemática_seno(câmara.arfagem),
        matemática_cosseno(câmara.guinada) * cos_arfagem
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
    float escala_y = 1.0f / matemática_tangente(fov_rad * 0.5f);
    float escala_x = escala_y / aspeto;
    float alcance  = distante / (distante - próximo);

    return (Matriz4){{
        { escala_x, 0.0f,     0.0f,               0.0f },
        { 0.0f,     escala_y, 0.0f,               0.0f },
        { 0.0f,     0.0f,     alcance,            1.0f },
        { 0.0f,     0.0f,    -próximo * alcance,  0.0f }
    }};
}

static inline uint32_t compor_alfa_rgba(uint32_t cor_origem, uint32_t cor_destino) {
    uint32_t alfa = cor_origem & 0xFFu;
    if (alfa == 255u) return cor_origem;
    if (alfa == 0u)   return cor_destino;

    uint32_t inv_alfa = 255u - alfa;

    uint32_t r1 = (cor_origem  >> 24) & 0xFFu;
    uint32_t g1 = (cor_origem  >> 16) & 0xFFu;
    uint32_t b1 = (cor_origem  >>  8) & 0xFFu;

    uint32_t r2 = (cor_destino >> 24) & 0xFFu;
    uint32_t g2 = (cor_destino >> 16) & 0xFFu;
    uint32_t b2 = (cor_destino >>  8) & 0xFFu;

    uint32_t r = (r1 * alfa + r2 * inv_alfa + 127u) / 255u;
    uint32_t g = (g1 * alfa + g2 * inv_alfa + 127u) / 255u;
    uint32_t b = (b1 * alfa + b2 * inv_alfa + 127u) / 255u;

    return (r << 24) | (g << 16) | (b << 8) | 0xFFu;
}

static inline uint32_t misturar_cores_rgba(uint32_t cor_origem, uint32_t cor_nevoeiro, float fator) {
    float t = limitar(fator, 0.0f, 1.0f);
    float inv_t = 1.0f - t;

    uint32_t r1 = (cor_origem >> 24) & 0xFFu;
    uint32_t g1 = (cor_origem >> 16) & 0xFFu;
    uint32_t b1 = (cor_origem >>  8) & 0xFFu;
    uint32_t a1 =  cor_origem        & 0xFFu;

    uint32_t r2 = (cor_nevoeiro >> 24) & 0xFFu;
    uint32_t g2 = (cor_nevoeiro >> 16) & 0xFFu;
    uint32_t b2 = (cor_nevoeiro >>  8) & 0xFFu;

    uint32_t r = (uint32_t)((float)r1 * inv_t + (float)r2 * t);
    uint32_t g = (uint32_t)((float)g1 * inv_t + (float)g2 * t);
    uint32_t b = (uint32_t)((float)b1 * inv_t + (float)b2 * t);

    return (r << 24) | (g << 16) | (b << 8) | a1;
}

static inline float parte_fracionária(float x) {
    int inteiro = (int)x;
    float frac = x - (float)inteiro;
    return frac < 0.0f ? frac + 1.0f : frac;
}

static inline float módulo_positivo(float x, float divisor) {
    float q = x / divisor;
    return x - (float)((int)q - (q < 0.0f ? 1 : 0)) * divisor;
}

static uint32_t aplicar_textura_procedimental(
    uint32_t cor_base,
    TipoTextura tipo,
    float u,
    float v,
    float tempo
) {
    if (tipo == TEXTURA_NENHUMA) {
        return cor_base;
    }

    if (tipo == TEXTURA_SOMBRA_SUAVE) {
        float dx = u * 2.0f - 1.0f;
        float dy = v * 2.0f - 1.0f;
        float dist_quad = dx * dx + dy * dy;
        if (dist_quad >= 1.0f) {
            return cor_base & 0xFFFFFF00u;
        }
        float queda = 1.0f - dist_quad;
        float alfa_fator = queda * queda * limitar(tempo, 0.0f, 1.0f);
        uint32_t alfa_base = cor_base & 0xFFu;
        uint32_t alfa_final = (uint32_t)((float)alfa_base * alfa_fator);
        return (cor_base & 0xFFFFFF00u) | alfa_final;
    }

    float fator = 1.0f;

    if (tipo == TEXTURA_XADREZ) {
        int gx = (int)(u * 2.0f);
        int gy = (int)(v * 2.0f);
        bool par = ((gx + gy) & 1) == 0;
        fator = par ? 1.08f : 0.88f;
    } else if (tipo == TEXTURA_ALVO) {
        float dx = parte_fracionária(u) - 0.5f;
        float dy = parte_fracionária(v) - 0.5f;
        float dist = raiz_quadrada(dx * dx + dy * dy);
        float anel = parte_fracionária(dist * 4.0f - tempo * 1.5f);
        fator = (anel < 0.35f) ? 1.25f : 0.85f;
    } else if (tipo == TEXTURA_FISSURAS) {
        float d1 = módulo_positivo(u + v, 0.8f);
        float d2 = módulo_positivo(u - v, 0.8f);
        bool fenda = (d1 < 0.05f) || (d2 < 0.05f);
        fator = fenda ? 0.55f : 1.04f;
    } else if (tipo == TEXTURA_GELO) {
        float faixa = módulo_positivo(u * 0.7f + v * 0.7f, 1.2f);
        fator = (faixa < 0.14f) ? 1.30f : 0.94f;
    } else if (tipo == TEXTURA_CÍCLICA) {
        float risca = módulo_positivo(u - v + tempo * 0.8f, 0.6f);
        fator = (risca < 0.22f) ? 1.28f : 0.82f;
    } else if (tipo == TEXTURA_ESTEIRA) {
        float centro_u = valor_absoluto(parte_fracionária(u * 0.5f) - 0.5f);
        float onda = módulo_positivo(v - centro_u * 1.6f - tempo * 2.4f, 0.55f);
        fator = (onda < 0.18f) ? 1.35f : 0.78f;
    } else if (tipo == TEXTURA_PORTAL) {
        float dx = parte_fracionária(u * 0.5f) - 0.5f;
        float dy = parte_fracionária(v * 0.5f) - 0.5f;
        float dist = raiz_quadrada(dx * dx + dy * dy);
        float espiral = parte_fracionária(dist * 5.0f + tempo * 2.2f);
        fator = (espiral < 0.45f) ? 1.40f : 0.70f;
    }

    uint32_t r = (uint32_t)limitar((float)((cor_base >> 24) & 0xFFu) * fator, 0.0f, 255.0f);
    uint32_t g = (uint32_t)limitar((float)((cor_base >> 16) & 0xFFu) * fator, 0.0f, 255.0f);
    uint32_t b = (uint32_t)limitar((float)((cor_base >>  8) & 0xFFu) * fator, 0.0f, 255.0f);
    uint32_t a = cor_base & 0xFFu;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

static size_t recortar_polígono_contra_aresta(
    const PontoPlano2D* entrada,
    size_t total_entrada,
    PontoPlano2D* saída,
    int eixo,
    float limite,
    bool manter_maior
) {
    if (total_entrada == 0) return 0;

    size_t total_saída = 0;
    PontoPlano2D anterior = entrada[total_entrada - 1];
    float val_ant = (eixo == 0) ? anterior.x : anterior.z;
    bool dentro_ant = manter_maior ? (val_ant >= limite) : (val_ant <= limite);

    for (size_t i = 0; i < total_entrada; i++) {
        PontoPlano2D atual = entrada[i];
        float val_atu = (eixo == 0) ? atual.x : atual.z;
        bool dentro_atu = manter_maior ? (val_atu >= limite) : (val_atu <= limite);

        if (dentro_atu != dentro_ant) {
            float denom = val_atu - val_ant;
            float t = (valor_absoluto(denom) > 1e-6f) ? ((limite - val_ant) / denom) : 0.0f;
            saída[total_saída++] = (PontoPlano2D){
                .x = anterior.x + (atual.x - anterior.x) * t,
                .z = anterior.z + (atual.z - anterior.z) * t
            };
        }

        if (dentro_atu) {
            saída[total_saída++] = atual;
        }

        anterior   = atual;
        val_ant    = val_atu;
        dentro_ant = dentro_atu;
    }

    return total_saída;
}

static size_t recortar_sombra_no_retângulo_local(
    const PontoPlano2D cantos_iniciais[4],
    float meia_largura_x,
    float meia_profundidade_z,
    PontoPlano2D saída[8]
) {
    PontoPlano2D buffer_a[8];
    PontoPlano2D buffer_b[8];

    for (size_t i = 0; i < 4; i++) {
        buffer_a[i] = cantos_iniciais[i];
    }

    size_t n = 4;
    n = recortar_polígono_contra_aresta(buffer_a, n, buffer_b, 0, -meia_largura_x,      true);
    n = recortar_polígono_contra_aresta(buffer_b, n, buffer_a, 0,  meia_largura_x,      false);
    n = recortar_polígono_contra_aresta(buffer_a, n, buffer_b, 1, -meia_profundidade_z, true);
    n = recortar_polígono_contra_aresta(buffer_b, n, saída,    1,  meia_profundidade_z, false);

    return n;
}

static void projetar_sombra_numa_plataforma(
    Tela* tela,
    Entidade entidade,
    const Entidade* alvo,
    Matriz4 vista_projeção,
    uint32_t cor_nevoeiro,
    float distância_vertical
) {
    constexpr float ALTURA_MÁXIMA_SOMBRA = 14.0f;
    constexpr float DESVIO_Y_ZBUFFER     = 0.008f;

    Matriz4 rot_alvo = obter_matriz_rotação(alvo->rotação);
    Vetor3 dir_local_queda = rodar_mundo_para_local((Vetor3){ 0.0f, -1.0f, 0.0f }, rot_alvo);
    if (dir_local_queda.y >= -0.05f) return;

    float fator_altura  = 1.0f - limitar(distância_vertical / ALTURA_MÁXIMA_SOMBRA, 0.0f, 1.0f);
    float escala_sombra = 0.55f + 0.65f * fator_altura;
    float rx = máximo(entidade.tamanho.x, entidade.tamanho.z) * escala_sombra * 1.25f;
    float rz = rx;

    Vetor3 cantos_base[4] = {
        { -rx, -entidade.tamanho.y, -rz },
        { -rx, -entidade.tamanho.y,  rz },
        {  rx, -entidade.tamanho.y,  rz },
        {  rx, -entidade.tamanho.y, -rz }
    };

    Matriz4 rot_ent = obter_matriz_rotação(entidade.rotação);
    PontoPlano2D polígono_bruto[4];

    for (int i = 0; i < 4; i++) {
        Vetor3 canto_mundo = vetor3_somar(entidade.posição, rodar_local_para_mundo(cantos_base[i], rot_ent));
        Vetor3 canto_local = rodar_mundo_para_local(vetor3_subtrair(canto_mundo, alvo->posição), rot_alvo);
        float t = (alvo->tamanho.y - canto_local.y) / dir_local_queda.y;
        polígono_bruto[i] = (PontoPlano2D){
            .x = canto_local.x + dir_local_queda.x * t,
            .z = canto_local.z + dir_local_queda.z * t
        };
    }

    PontoPlano2D polígono_recortado[8];
    size_t total_vértices = recortar_sombra_no_retângulo_local(
        polígono_bruto, alvo->tamanho.x, alvo->tamanho.z, polígono_recortado
    );
    if (total_vértices < 3) return;

    Vetor3 centro_local = rodar_mundo_para_local(vetor3_subtrair(entidade.posição, alvo->posição), rot_alvo);
    float t_centro = (alvo->tamanho.y - centro_local.y) / dir_local_queda.y;
    float cx_proj = centro_local.x + dir_local_queda.x * t_centro;
    float cz_proj = centro_local.z + dir_local_queda.z * t_centro;

    float y_local = alvo->tamanho.y + DESVIO_Y_ZBUFFER;
    VérticeProjeção vértices_proj[8];

    for (size_t i = 0; i < total_vértices; i++) {
        Vetor3 p_local = { polígono_recortado[i].x, y_local, polígono_recortado[i].z };
        Vetor3 p_mundo = vetor3_somar(alvo->posição, rodar_local_para_mundo(p_local, rot_alvo));
        vértices_proj[i] = (VérticeProjeção){
            .posição = matriz4_transformar_vetor4((Vetor4){ p_mundo.x, p_mundo.y, p_mundo.z, 1.0f }, vista_projeção),
            .uv = {
                .x = 0.5f + (polígono_recortado[i].x - cx_proj) / (2.0f * rx),
                .z = 0.5f + (polígono_recortado[i].z - cz_proj) / (2.0f * rz)
            }
        };
    }

    float opacidade = 0.35f + 0.50f * fator_altura;
    uint32_t cor_sombra = 0x090D16D8u;

    for (size_t i = 1; i + 1 < total_vértices; i++) {
        rasterizar_triângulo(
            tela, vértices_proj[0], vértices_proj[i], vértices_proj[i + 1],
            1.0f, cor_sombra, cor_nevoeiro, TEXTURA_SOMBRA_SUAVE, opacidade
        );
    }
}

static GradientesTriângulo calcular_gradientes_triângulo(
    VérticeEcrã v0,
    VérticeEcrã v1,
    VérticeEcrã v2,
    float inv_área,
    float luz,
    uint32_t cor,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    float px_w0 = v1.y - v2.y, py_w0 = v2.x - v1.x;
    float px_w1 = v2.y - v0.y, py_w1 = v0.x - v2.x;
    float px_w2 = v0.y - v1.y, py_w2 = v1.x - v0.x;

    float db0_dx = px_w0 * inv_área;
    float db1_dx = px_w1 * inv_área;
    float db2_dx = px_w2 * inv_área;

    return (GradientesTriângulo){
        .passo_x_w0   = px_w0, .passo_y_w0 = py_w0,
        .passo_x_w1   = px_w1, .passo_y_w1 = py_w1,
        .passo_x_w2   = px_w2, .passo_y_w2 = py_w2,
        .dz_dx        = db0_dx * v0.z         + db1_dx * v1.z         + db2_dx * v2.z,
        .dinv_w_dx    = db0_dx * v0.inv_w     + db1_dx * v1.inv_w     + db2_dx * v2.inv_w,
        .duw_dx       = db0_dx * v0.u_sobre_w + db1_dx * v1.u_sobre_w + db2_dx * v2.u_sobre_w,
        .dvw_dx       = db0_dx * v0.v_sobre_w + db1_dx * v1.v_sobre_w + db2_dx * v2.v_sobre_w,
        .luz          = luz,
        .cor          = cor,
        .cor_nevoeiro = cor_nevoeiro,
        .textura      = textura,
        .tempo        = tempo
    };
}

// Função auxiliar estática para modular os canais RGB de uma cor RGBA8888 pela intensidade da luz
static inline uint32_t aplicar_iluminação_rgba(uint32_t cor, float intensidade) {
    // Garante uma luz ambiente mínima de 25% para que as faces na sombra não fiquem totalmente pretas
    float fator = limitar(intensidade, 0.25f, 1.0f);

    uint32_t r = (uint32_t)((float)((cor >> 24) & 0xFF) * fator);
    uint32_t g = (uint32_t)((float)((cor >> 16) & 0xFF) * fator);
    uint32_t b = (uint32_t)((float)((cor >> 8)  & 0xFF) * fator);
    uint32_t a = cor & 0xFF;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

static inline void processar_amostra_varrimento(
    uint32_t* píxeis_linha,
    float* profundidade_linha,
    int x,
    float z,
    float inv_w,
    float uw,
    float vw,
    const GradientesTriângulo* grad
) {
    constexpr float DISTÂNCIA_INÍCIO = 22.0f;
    constexpr float DISTÂNCIA_FIM    = 55.0f;

    if (z < 0.0f || z > 1.0f || z >= profundidade_linha[x]) {
        return;
    }

    float w_real = (inv_w > 0.0001f) ? (1.0f / inv_w) : 1.0f;
    uint32_t cor_final = grad->cor;

    if (grad->textura != TEXTURA_NENHUMA) {
        cor_final = aplicar_textura_procedimental(
            cor_final, grad->textura, uw * w_real, vw * w_real, grad->tempo
        );
    }

    cor_final = aplicar_iluminação_rgba(cor_final, grad->luz);

    if (w_real > DISTÂNCIA_INÍCIO) {
        float fator = (w_real - DISTÂNCIA_INÍCIO) / (DISTÂNCIA_FIM - DISTÂNCIA_INÍCIO);
        cor_final = misturar_cores_rgba(cor_final, grad->cor_nevoeiro, fator);
    }

    uint32_t alfa = cor_final & 0xFFu;
    if (alfa == 255u) {
        profundidade_linha[x] = z;
        píxeis_linha[x] = cor_final;
    } else if (alfa > 0u) {
        píxeis_linha[x] = compor_alfa_rgba(cor_final, píxeis_linha[x]);
    }
}

static void preencher_bloco_triângulo(
    Tela* tela,
    VérticeEcrã v0,
    VérticeEcrã v1,
    VérticeEcrã v2,
    float inv_área,
    const GradientesTriângulo* grad,
    int x0, int y0, int x1, int y1
) {
    float px0 = (float)x0 + 0.5f;
    float py0 = (float)y0 + 0.5f;

    float linha_w0 = (v2.x - v1.x) * (py0 - v1.y) - (v2.y - v1.y) * (px0 - v1.x);
    float linha_w1 = (v0.x - v2.x) * (py0 - v2.y) - (v0.y - v2.y) * (px0 - v2.x);
    float linha_w2 = (v1.x - v0.x) * (py0 - v0.y) - (v1.y - v0.y) * (px0 - v0.x);

    float dx_total = (float)(x1 - x0);
    float dy_total = (float)(y1 - y0);

    float c00_w0 = linha_w0, c10_w0 = linha_w0 + grad->passo_x_w0 * dx_total;
    float c01_w0 = linha_w0 + grad->passo_y_w0 * dy_total, c11_w0 = c10_w0 + grad->passo_y_w0 * dy_total;

    float c00_w1 = linha_w1, c10_w1 = linha_w1 + grad->passo_x_w1 * dx_total;
    float c01_w1 = linha_w1 + grad->passo_y_w1 * dy_total, c11_w1 = c10_w1 + grad->passo_y_w1 * dy_total;

    float c00_w2 = linha_w2, c10_w2 = linha_w2 + grad->passo_x_w2 * dx_total;
    float c01_w2 = linha_w2 + grad->passo_y_w2 * dy_total, c11_w2 = c10_w2 + grad->passo_y_w2 * dy_total;

    if ((c00_w0 < 0.0f && c10_w0 < 0.0f && c01_w0 < 0.0f && c11_w0 < 0.0f) ||
        (c00_w1 < 0.0f && c10_w1 < 0.0f && c01_w1 < 0.0f && c11_w1 < 0.0f) ||
        (c00_w2 < 0.0f && c10_w2 < 0.0f && c01_w2 < 0.0f && c11_w2 < 0.0f)) {
        return;
    }

    bool totalmente_dentro =
        (c00_w0 >= 0.0f && c10_w0 >= 0.0f && c01_w0 >= 0.0f && c11_w0 >= 0.0f) &&
        (c00_w1 >= 0.0f && c10_w1 >= 0.0f && c01_w1 >= 0.0f && c11_w1 >= 0.0f) &&
        (c00_w2 >= 0.0f && c10_w2 >= 0.0f && c01_w2 >= 0.0f && c11_w2 >= 0.0f);

    size_t deslocamento = (size_t)y0 * (size_t)tela->largura;

    for (int y = y0; y <= y1; y++) {
        float b0 = linha_w0 * inv_área;
        float b1 = linha_w1 * inv_área;
        float b2 = linha_w2 * inv_área;

        float z     = b0 * v0.z         + b1 * v1.z         + b2 * v2.z;
        float inv_w = b0 * v0.inv_w     + b1 * v1.inv_w     + b2 * v2.inv_w;
        float uw    = b0 * v0.u_sobre_w + b1 * v1.u_sobre_w + b2 * v2.u_sobre_w;
        float vw    = b0 * v0.v_sobre_w + b1 * v1.v_sobre_w + b2 * v2.v_sobre_w;

        uint32_t* píxeis_linha    = tela->píxeis + deslocamento;
        float* profundidade_linha = tela->profundidade + deslocamento;

        if (totalmente_dentro) {
            for (int x = x0; x <= x1; x++) {
                processar_amostra_varrimento(píxeis_linha, profundidade_linha, x, z, inv_w, uw, vw, grad);
                z += grad->dz_dx; inv_w += grad->dinv_w_dx;
                uw += grad->duw_dx; vw += grad->dvw_dx;
            }
        } else {
            float w0 = linha_w0, w1 = linha_w1, w2 = linha_w2;
            for (int x = x0; x <= x1; x++) {
                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f) {
                    processar_amostra_varrimento(píxeis_linha, profundidade_linha, x, z, inv_w, uw, vw, grad);
                }
                w0 += grad->passo_x_w0; w1 += grad->passo_x_w1; w2 += grad->passo_x_w2;
                z += grad->dz_dx; inv_w += grad->dinv_w_dx;
                uw += grad->duw_dx; vw += grad->dvw_dx;
            }
        }

        linha_w0 += grad->passo_y_w0;
        linha_w1 += grad->passo_y_w1;
        linha_w2 += grad->passo_y_w2;
        deslocamento += (size_t)tela->largura;
    }
}

static void preencher_varrimento_triângulo(
    Tela* tela,
    VérticeEcrã v0,
    VérticeEcrã v1,
    VérticeEcrã v2,
    float luz,
    uint32_t cor,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    constexpr int TAMANHO_BLOCO = 32;

    float área_total = (v1.x - v0.x) * (v2.y - v0.y) - (v1.y - v0.y) * (v2.x - v0.x);
    if (área_total <= 0.0f) {
        return;
    }
    float inv_área = 1.0f / área_total;

    int mín_x = (int)máximo(0.0f, mínimo(v0.x, mínimo(v1.x, v2.x)));
    int máx_x = (int)mínimo((float)(tela->largura - 1), máximo(v0.x, máximo(v1.x, v2.x)));
    int mín_y = (int)máximo(0.0f, mínimo(v0.y, mínimo(v1.y, v2.y)));
    int máx_y = (int)mínimo((float)(tela->altura - 1), máximo(v0.y, máximo(v1.y, v2.y)));

    if (mín_x > máx_x || mín_y > máx_y) {
        return;
    }

    GradientesTriângulo grad = calcular_gradientes_triângulo(
        v0, v1, v2, inv_área, luz, cor, cor_nevoeiro, textura, tempo
    );

    int início_bx = (mín_x / TAMANHO_BLOCO) * TAMANHO_BLOCO;
    int início_by = (mín_y / TAMANHO_BLOCO) * TAMANHO_BLOCO;

    for (int by = início_by; by <= máx_y; by += TAMANHO_BLOCO) {
        int y0 = (by < mín_y) ? mín_y : by;
        int y1 = by + TAMANHO_BLOCO - 1;
        if (y1 > máx_y) y1 = máx_y;

        for (int bx = início_bx; bx <= máx_x; bx += TAMANHO_BLOCO) {
            int x0 = (bx < mín_x) ? mín_x : bx;
            int x1 = bx + TAMANHO_BLOCO - 1;
            if (x1 > máx_x) x1 = máx_x;

            preencher_bloco_triângulo(tela, v0, v1, v2, inv_área, &grad, x0, y0, x1, y1);
        }
    }
}

static VérticeProjeção interpolar_vértice_projeção(
    VérticeProjeção a,
    VérticeProjeção b,
    float fator
) {
    return (VérticeProjeção){
        .posição = {
            .x = a.posição.x + (b.posição.x - a.posição.x) * fator,
            .y = a.posição.y + (b.posição.y - a.posição.y) * fator,
            .z = a.posição.z + (b.posição.z - a.posição.z) * fator,
            .w = a.posição.w + (b.posição.w - a.posição.w) * fator
        },
        .uv = {
            .x = a.uv.x + (b.uv.x - a.uv.x) * fator,
            .z = a.uv.z + (b.uv.z - a.uv.z) * fator
        }
    };
}

static float avaliar_plano_recorte(VérticeProjeção v, int plano) {
    constexpr float W_MÍNIMO = 0.001f;
    switch (plano) {
        case 0:  return v.posição.w - W_MÍNIMO;         // w >= W_MÍNIMO
        case 1:  return v.posição.z;                    // z >= 0 (plano próximo)
        case 2:  return v.posição.w - v.posição.z;      // z <= w (plano distante)
        case 3:  return v.posição.x + v.posição.w;      // x >= -w (esquerda)
        case 4:  return v.posição.w - v.posição.x;      // x <= w (direita)
        case 5:  return v.posição.y + v.posição.w;      // y >= -w (fundo)
        default: return v.posição.w - v.posição.y;      // y <= w (topo)
    }
}

static size_t recortar_polígono_plano(
    const VérticeProjeção* entrada,
    size_t total_entrada,
    VérticeProjeção* saída,
    int plano
) {
    if (total_entrada == 0) return 0;

    size_t total_saída = 0;
    VérticeProjeção anterior = entrada[total_entrada - 1];
    float dist_ant = avaliar_plano_recorte(anterior, plano);

    for (size_t i = 0; i < total_entrada; i++) {
        VérticeProjeção atual = entrada[i];
        float dist_atu = avaliar_plano_recorte(atual, plano);

        if ((dist_ant >= 0.0f) != (dist_atu >= 0.0f)) {
            float t = dist_ant / (dist_ant - dist_atu);
            saída[total_saída++] = interpolar_vértice_projeção(anterior, atual, t);
        }
        if (dist_atu >= 0.0f) {
            saída[total_saída++] = atual;
        }

        anterior = atual;
        dist_ant = dist_atu;
    }

    return total_saída;
}

static size_t recortar_triângulo_frusto(
    const VérticeProjeção entrada[3],
    VérticeProjeção saída[12]
) {
    VérticeProjeção buf_a[12] = { entrada[0], entrada[1], entrada[2] };
    VérticeProjeção buf_b[12];
    size_t contagem = 3;

    for (int plano = 0; plano < 7; plano++) {
        if ((plano & 1) == 0) {
            contagem = recortar_polígono_plano(buf_a, contagem, buf_b, plano);
        } else {
            contagem = recortar_polígono_plano(buf_b, contagem, buf_a, plano);
        }
        if (contagem < 3) return 0;
    }

    for (size_t i = 0; i < contagem; i++) {
        saída[i] = buf_b[i];
    }
    return contagem;
}

void rasterizar_triângulo(
    Tela* tela,
    VérticeProjeção v0,
    VérticeProjeção v1,
    VérticeProjeção v2,
    float luz,
    uint32_t cor,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    VérticeProjeção entrada[3] = { v0, v1, v2 };
    VérticeProjeção recortados[12];

    size_t total_vértices = recortar_triângulo_frusto(entrada, recortados);
    if (total_vértices < 3) {
        return;
    }

    float meia_largura = (float)tela->largura * 0.5f;
    float meia_altura  = (float)tela->altura * 0.5f;
    VérticeEcrã ve[12];

    for (size_t i = 0; i < total_vértices; i++) {
        float inv_w = 1.0f / recortados[i].posição.w;
        ve[i] = (VérticeEcrã){
            .x         = (recortados[i].posição.x * inv_w + 1.0f) * meia_largura,
            .y         = (1.0f - recortados[i].posição.y * inv_w) * meia_altura,
            .z         = recortados[i].posição.z * inv_w,
            .inv_w     = inv_w,
            .u_sobre_w = recortados[i].uv.x * inv_w,
            .v_sobre_w = recortados[i].uv.z * inv_w
        };
    }

    for (size_t i = 1; i + 1 < total_vértices; i++) {
        preencher_varrimento_triângulo(tela, ve[0], ve[i], ve[i + 1], luz, cor, cor_nevoeiro, textura, tempo);
    }
}

static void obter_escala_uv_face(int face, Vetor3 tamanho, float* escala_u, float* escala_v) {
    if (face == 0 || face == 1) {
        *escala_u = tamanho.x;
        *escala_v = tamanho.y;
    } else if (face == 2 || face == 3) {
        *escala_u = tamanho.z;
        *escala_v = tamanho.y;
    } else {
        *escala_u = tamanho.x;
        *escala_v = tamanho.z;
    }
}

void desenhar_caixa(
    Tela* tela,
    Entidade caixa,
    Matriz4 vista_projeção,
    Vetor3 posição_câmara,
    Vetor3 direção_luz,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    Matriz4 rotação    = obter_matriz_rotação(caixa.rotação);
    Matriz4 escala     = matriz4_escala(caixa.tamanho);
    Matriz4 translação = matriz4_translação(caixa.posição);
    Matriz4 modelo     = matriz4_multiplicar(matriz4_multiplicar(escala, rotação), translação);
    Matriz4 mvp        = matriz4_multiplicar(modelo, vista_projeção);
    Vetor3 luz_norm    = vetor3_normalizar(direção_luz);

    static constexpr Vetor4 vértices_locais[8] = {
        { -1.0f, -1.0f, -1.0f, 1.0f }, {  1.0f, -1.0f, -1.0f, 1.0f },
        {  1.0f,  1.0f, -1.0f, 1.0f }, { -1.0f,  1.0f, -1.0f, 1.0f },
        { -1.0f, -1.0f,  1.0f, 1.0f }, {  1.0f, -1.0f,  1.0f, 1.0f },
        {  1.0f,  1.0f,  1.0f, 1.0f }, { -1.0f,  1.0f,  1.0f, 1.0f }
    };

    Vetor4 v[8];
    for (int i = 0; i < 8; i++) {
        v[i] = matriz4_transformar_vetor4(vértices_locais[i], mvp);
    }

    typedef struct {
        int índices[4];
        Vetor3 normal;
    } FaceCaixa;

    static constexpr FaceCaixa faces[6] = {
        { { 0, 3, 2, 1 }, {  0.0f,  0.0f, -1.0f } },
        { { 5, 6, 7, 4 }, {  0.0f,  0.0f,  1.0f } },
        { { 4, 7, 3, 0 }, { -1.0f,  0.0f,  0.0f } },
        { { 1, 2, 6, 5 }, {  1.0f,  0.0f,  0.0f } },
        { { 3, 7, 6, 2 }, {  0.0f,  1.0f,  0.0f } },
        { { 4, 0, 1, 5 }, {  0.0f, -1.0f,  0.0f } }
    };

    bool opaca = (caixa.cor & 0xFFu) == 255u;

    for (int i = 0; i < 6; i++) {
        Vetor3 normal_mundo = rodar_local_para_mundo(faces[i].normal, rotação);

        if (opaca) {
            Vetor3 deslocamento_local = {
                faces[i].normal.x * caixa.tamanho.x,
                faces[i].normal.y * caixa.tamanho.y,
                faces[i].normal.z * caixa.tamanho.z
            };
            Vetor3 centro_face = vetor3_somar(caixa.posição, rodar_local_para_mundo(deslocamento_local, rotação));
            Vetor3 para_câmara = vetor3_subtrair(posição_câmara, centro_face);
            if (vetor3_produto_interno(normal_mundo, para_câmara) <= 0.0f) {
                continue;
            }
        }

        float difusa   = máximo(0.0f, vetor3_produto_interno(normal_mundo, luz_norm));
        float luz_face = 0.28f + 0.72f * difusa;

        float eu, ev;
        obter_escala_uv_face(i, caixa.tamanho, &eu, &ev);

        int i0 = faces[i].índices[0], i1 = faces[i].índices[1];
        int i2 = faces[i].índices[2], i3 = faces[i].índices[3];

        VérticeProjeção p0 = { v[i0], { 0.0f, ev   } };
        VérticeProjeção p1 = { v[i1], { 0.0f, 0.0f } };
        VérticeProjeção p2 = { v[i2], { eu,   0.0f } };
        VérticeProjeção p3 = { v[i3], { eu,   ev   } };

        TipoTextura tex_face = (i == 4 || textura == TEXTURA_XADREZ || textura == TEXTURA_GELO)
            ? textura : TEXTURA_NENHUMA;

        rasterizar_triângulo(tela, p0, p1, p2, luz_face, caixa.cor, cor_nevoeiro, tex_face, tempo);
        rasterizar_triângulo(tela, p0, p2, p3, luz_face, caixa.cor, cor_nevoeiro, tex_face, tempo);
    }
}

static void emitir_triângulo_malha(
    Tela* tela,
    Vetor3 p0, Vetor3 p1, Vetor3 p2,
    PontoPlano2D uv0, PontoPlano2D uv1, PontoPlano2D uv2,
    Entidade forma,
    Matriz4 rotação,
    Matriz4 mvp,
    Vetor3 posição_câmara,
    Vetor3 luz_norm,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    Vetor3 e1 = vetor3_subtrair(p1, p0);
    Vetor3 e2 = vetor3_subtrair(p2, p0);
    Vetor3 normal_face_mundo = vetor3_normalizar(rodar_local_para_mundo(vetor3_produto_externo(e1, e2), rotação));

    if ((forma.cor & 0xFFu) == 255u) {
        Vetor3 centro_local = {
            (p0.x + p1.x + p2.x) * (1.0f / 3.0f) * forma.tamanho.x,
            (p0.y + p1.y + p2.y) * (1.0f / 3.0f) * forma.tamanho.y,
            (p0.z + p1.z + p2.z) * (1.0f / 3.0f) * forma.tamanho.z
        };
        Vetor3 centro_mundo = vetor3_somar(forma.posição, rodar_local_para_mundo(centro_local, rotação));
        if (vetor3_produto_interno(normal_face_mundo, vetor3_subtrair(posição_câmara, centro_mundo)) <= 0.0f) {
            return;
        }
    }

    float difusa   = máximo(0.0f, vetor3_produto_interno(normal_face_mundo, luz_norm));
    float luz_face = 0.28f + 0.72f * difusa;

    VérticeProjeção vp0 = { matriz4_transformar_vetor4((Vetor4){ p0.x, p0.y, p0.z, 1.0f }, mvp), uv0 };
    VérticeProjeção vp1 = { matriz4_transformar_vetor4((Vetor4){ p1.x, p1.y, p1.z, 1.0f }, mvp), uv1 };
    VérticeProjeção vp2 = { matriz4_transformar_vetor4((Vetor4){ p2.x, p2.y, p2.z, 1.0f }, mvp), uv2 };

    rasterizar_triângulo(tela, vp0, vp1, vp2, luz_face, forma.cor, cor_nevoeiro, textura, tempo);
}

void desenhar_octaedro(
    Tela* tela,
    Entidade forma,
    Matriz4 vista_projeção,
    Vetor3 posição_câmara,
    Vetor3 direção_luz,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    Matriz4 rotação = obter_matriz_rotação(forma.rotação);
    Matriz4 modelo  = matriz4_multiplicar(matriz4_multiplicar(matriz4_escala(forma.tamanho), rotação), matriz4_translação(forma.posição));
    Matriz4 mvp     = matriz4_multiplicar(modelo, vista_projeção);
    Vetor3 luz_norm = vetor3_normalizar(direção_luz);

    static constexpr Vetor3 v[6] = {
        {  0.0f,  1.0f,  0.0f }, {  0.0f, -1.0f,  0.0f },
        {  1.0f,  0.0f,  0.0f }, {  0.0f,  0.0f,  1.0f },
        { -1.0f,  0.0f,  0.0f }, {  0.0f,  0.0f, -1.0f }
    };
    static constexpr int f[8][3] = {
        { 0, 2, 3 }, { 0, 3, 4 }, { 0, 4, 5 }, { 0, 5, 2 },
        { 1, 3, 2 }, { 1, 4, 3 }, { 1, 5, 4 }, { 1, 2, 5 }
    };

    for (int i = 0; i < 8; i++) {
        Vetor3 p0 = v[f[i][0]], p1 = v[f[i][1]], p2 = v[f[i][2]];
        emitir_triângulo_malha(
            tela, p0, p1, p2,
            (PontoPlano2D){ 0.5f, 0.0f }, (PontoPlano2D){ 0.0f, 1.0f }, (PontoPlano2D){ 1.0f, 1.0f },
            forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo
        );
    }
}

void desenhar_pirâmide(
    Tela* tela,
    Entidade forma,
    Matriz4 vista_projeção,
    Vetor3 posição_câmara,
    Vetor3 direção_luz,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    Matriz4 rotação = obter_matriz_rotação(forma.rotação);
    Matriz4 modelo  = matriz4_multiplicar(matriz4_multiplicar(matriz4_escala(forma.tamanho), rotação), matriz4_translação(forma.posição));
    Matriz4 mvp     = matriz4_multiplicar(modelo, vista_projeção);
    Vetor3 luz_norm = vetor3_normalizar(direção_luz);

    static constexpr Vetor3 v[5] = {
        {  0.0f,  1.0f,  0.0f },
        { -1.0f, -1.0f, -1.0f }, {  1.0f, -1.0f, -1.0f },
        {  1.0f, -1.0f,  1.0f }, { -1.0f, -1.0f,  1.0f }
    };
    static constexpr int lados[4][2] = { { 2, 1 }, { 3, 2 }, { 4, 3 }, { 1, 4 } };

    for (int i = 0; i < 4; i++) {
        Vetor3 p1 = v[lados[i][0]], p2 = v[lados[i][1]];
        emitir_triângulo_malha(
            tela, v[0], p1, p2,
            (PontoPlano2D){ 0.5f, 0.0f }, (PontoPlano2D){ 0.0f, 1.0f }, (PontoPlano2D){ 1.0f, 1.0f },
            forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo
        );
    }

    emitir_triângulo_malha(tela, v[1], v[2], v[3], (PontoPlano2D){ 0.0f, 0.0f }, (PontoPlano2D){ 1.0f, 0.0f }, (PontoPlano2D){ 1.0f, 1.0f }, forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo);
    emitir_triângulo_malha(tela, v[1], v[3], v[4], (PontoPlano2D){ 0.0f, 0.0f }, (PontoPlano2D){ 1.0f, 1.0f }, (PontoPlano2D){ 0.0f, 1.0f }, forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo);
}

void desenhar_prisma(
    Tela* tela,
    Entidade forma,
    Matriz4 vista_projeção,
    Vetor3 posição_câmara,
    Vetor3 direção_luz,
    uint32_t cor_nevoeiro,
    TipoTextura textura,
    float tempo
) {
    constexpr int LADOS = 8;
    Matriz4 rotação = obter_matriz_rotação(forma.rotação);
    Matriz4 modelo  = matriz4_multiplicar(matriz4_multiplicar(matriz4_escala(forma.tamanho), rotação), matriz4_translação(forma.posição));
    Matriz4 mvp     = matriz4_multiplicar(modelo, vista_projeção);
    Vetor3 luz_norm = vetor3_normalizar(direção_luz);

    Vetor3 cima_c = { 0.0f, 1.0f, 0.0f }, base_c = { 0.0f, -1.0f, 0.0f };
    for (int i = 0; i < LADOS; i++) {
        float a0 = (float)i * (DOIS_PI / (float)LADOS);
        float a1 = (float)(i + 1) * (DOIS_PI / (float)LADOS);
        float c0 = matemática_cosseno(a0), s0 = matemática_seno(a0);
        float c1 = matemática_cosseno(a1), s1 = matemática_seno(a1);

        Vetor3 t0 = { c0,  1.0f, s0 }, t1 = { c1,  1.0f, s1 };
        Vetor3 b0 = { c0, -1.0f, s0 }, b1 = { c1, -1.0f, s1 };

        emitir_triângulo_malha(tela, cima_c, t1, t0, (PontoPlano2D){ 0.5f, 0.5f }, (PontoPlano2D){ 1.0f, 0.0f }, (PontoPlano2D){ 0.0f, 0.0f }, forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo);
        emitir_triângulo_malha(tela, base_c, b0, b1, (PontoPlano2D){ 0.5f, 0.5f }, (PontoPlano2D){ 0.0f, 1.0f }, (PontoPlano2D){ 1.0f, 1.0f }, forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo);
        emitir_triângulo_malha(tela, t0, t1, b1, (PontoPlano2D){ 0.0f, 0.0f }, (PontoPlano2D){ 1.0f, 0.0f }, (PontoPlano2D){ 1.0f, 1.0f }, forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo);
        emitir_triângulo_malha(tela, t0, b1, b0, (PontoPlano2D){ 0.0f, 0.0f }, (PontoPlano2D){ 1.0f, 1.0f }, (PontoPlano2D){ 0.0f, 1.0f }, forma, rotação, mvp, posição_câmara, luz_norm, cor_nevoeiro, textura, tempo);
    }
}

void desenhar_sombra_projetada(
    Tela* tela,
    Entidade entidade,
    const Entidade* plataformas,
    size_t total_plataformas,
    Matriz4 vista_projeção,
    uint32_t cor_nevoeiro
) {
    constexpr float ALTURA_MÁXIMA_SOMBRA = 14.0f;

    Vetor3 base_entidade = {
        entidade.posição.x,
        entidade.posição.y - entidade.tamanho.y,
        entidade.posição.z
    };

    float raio_sombra = máximo(entidade.tamanho.x, entidade.tamanho.z) * 1.5f;

    for (size_t i = 0; i < total_plataformas; i++) {
        if (plataformas[i].destruída || (plataformas[i].cor & 0xFFu) < 255u) {
            continue;
        }

        Matriz4 rot = obter_matriz_rotação(plataformas[i].rotação);
        Vetor3 origem_local = rodar_mundo_para_local(vetor3_subtrair(base_entidade, plataformas[i].posição), rot);
        Vetor3 dir_local    = rodar_mundo_para_local((Vetor3){ 0.0f, -1.0f, 0.0f }, rot);

        if (dir_local.y >= -0.05f) continue;

        float t = (plataformas[i].tamanho.y - origem_local.y) / dir_local.y;
        if (t < -0.15f || t > ALTURA_MÁXIMA_SOMBRA) continue;

        Vetor3 impacto = vetor3_somar(origem_local, vetor3_escalar(dir_local, t));
        if (valor_absoluto(impacto.x) > plataformas[i].tamanho.x + raio_sombra ||
            valor_absoluto(impacto.z) > plataformas[i].tamanho.z + raio_sombra) {
            continue;
        }

        projetar_sombra_numa_plataforma(
            tela, entidade, &plataformas[i], vista_projeção, cor_nevoeiro, máximo(0.0f, t)
        );
    }
}

bool verificar_colisão_aabb(Entidade a, Entidade b) {
    // A distância entre os centros em cada eixo deve ser menor que a soma das metades dos tamanhos
    bool colide_x = valor_absoluto(a.posição.x - b.posição.x) < (a.tamanho.x + b.tamanho.x);
    bool colide_y = valor_absoluto(a.posição.y - b.posição.y) < (a.tamanho.y + b.tamanho.y);
    bool colide_z = valor_absoluto(a.posição.z - b.posição.z) < (a.tamanho.z + b.tamanho.z);

    return colide_x && colide_y && colide_z;
}

static ResultadoColisão testar_colisão_obb_jogador(Entidade jogador, Entidade plat) {
    ResultadoColisão res = { .colidiu = false };
    Matriz4 rot = obter_matriz_rotação(plat.rotação);

    // 1. Vetor do centro da plataforma até ao jogador no espaço local da plataforma
    Vetor3 rel_mundo = vetor3_subtrair(jogador.posição, plat.posição);
    Vetor3 rel_local = rodar_mundo_para_local(rel_mundo, rot);

    // 2. Raio projetado da AABB do jogador sobre cada eixo local da plataforma
    float raio_jog_x =
        valor_absoluto(rot.m[0][0]) * jogador.tamanho.x +
        valor_absoluto(rot.m[0][1]) * jogador.tamanho.y +
        valor_absoluto(rot.m[0][2]) * jogador.tamanho.z;

    float raio_jog_y =
        valor_absoluto(rot.m[1][0]) * jogador.tamanho.x +
        valor_absoluto(rot.m[1][1]) * jogador.tamanho.y +
        valor_absoluto(rot.m[1][2]) * jogador.tamanho.z;

    float raio_jog_z =
        valor_absoluto(rot.m[2][0]) * jogador.tamanho.x +
        valor_absoluto(rot.m[2][1]) * jogador.tamanho.y +
        valor_absoluto(rot.m[2][2]) * jogador.tamanho.z;

    float sobrep_x = (plat.tamanho.x + raio_jog_x) - valor_absoluto(rel_local.x);
    float sobrep_y = (plat.tamanho.y + raio_jog_y) - valor_absoluto(rel_local.y);
    float sobrep_z = (plat.tamanho.z + raio_jog_z) - valor_absoluto(rel_local.z);

    if (sobrep_x <= 0.0f || sobrep_y <= 0.0f || sobrep_z <= 0.0f) {
        return res;
    }

    // 3. Escolhe o eixo de menor penetração no espaço local
    Vetor3 normal_local = { 0.0f, 0.0f, 0.0f };
    if (sobrep_x < sobrep_y && sobrep_x < sobrep_z) {
        res.penetração = sobrep_x;
        normal_local.x = (rel_local.x >= 0.0f) ? 1.0f : -1.0f;
    } else if (sobrep_y < sobrep_z) {
        res.penetração = sobrep_y;
        normal_local.y = (rel_local.y >= 0.0f) ? 1.0f : -1.0f;
    } else {
        res.penetração = sobrep_z;
        normal_local.z = (rel_local.z >= 0.0f) ? 1.0f : -1.0f;
    }

    res.colidiu      = true;
    res.normal_mundo = vetor3_normalizar(rodar_local_para_mundo(normal_local, rot));
    return res;
}

static inline float aproximar_valor(float atual, float alvo, float passo_máximo) {
    float diferença = alvo - atual;
    if (diferença > passo_máximo)  return atual + passo_máximo;
    if (diferença < -passo_máximo) return atual - passo_máximo;
    return alvo;
}

static void atualizar_movimento_borda(
    Entidade* jogador,
    const bool* estado_teclado,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    constexpr float VELOCIDADE_DESLIZE_BORDA = 3.2f;

    Vetor3 tangente = { -jogador->normal_borda.z, 0.0f, jogador->normal_borda.x };
    float lateral = 0.0f;
    if (estado_teclado[SDL_SCANCODE_D] || estado_teclado[SDL_SCANCODE_RIGHT]) lateral += 1.0f;
    if (estado_teclado[SDL_SCANCODE_A] || estado_teclado[SDL_SCANCODE_LEFT ]) lateral -= 1.0f;

    jogador->velocidade.x = tangente.x * lateral * VELOCIDADE_DESLIZE_BORDA - jogador->normal_borda.x * 0.8f;
    jogador->velocidade.z = tangente.z * lateral * VELOCIDADE_DESLIZE_BORDA - jogador->normal_borda.z * 0.8f;
    jogador->velocidade.y = 0.0f;
    jogador->guinada_visual = matemática_arco_tangente2(-jogador->normal_borda.x, -jogador->normal_borda.z);

    if (estado_teclado[SDL_SCANCODE_S] || estado_teclado[SDL_SCANCODE_DOWN]) {
        jogador->agarrado_borda     = false;
        jogador->tempo_largar_borda = 0.30f;
        jogador->velocidade.x       = jogador->normal_borda.x * 2.5f;
        jogador->velocidade.z       = jogador->normal_borda.z * 2.5f;
    } else if (estado_teclado[SDL_SCANCODE_W] || estado_teclado[SDL_SCANCODE_UP]) {
        jogador->agarrado_borda     = false;
        jogador->tempo_largar_borda = 0.25f;
        jogador->velocidade.y       = 8.5f;
        jogador->velocidade.x       = -jogador->normal_borda.x * 4.5f;
        jogador->velocidade.z       = -jogador->normal_borda.z * 4.5f;
        tocar_som(áudio, SOM_SALTO);
    }

    (void)delta_tempo;
}

static bool pode_levantar_jogador(const Entidade* jogador, const Entidade* plataformas, size_t total_plataformas) {
    float altura_original = (jogador->altura_base > 0.05f) ? jogador->altura_base : 0.5f;
    float diferença = altura_original - jogador->tamanho.y;
    if (diferença <= 0.001f) return true;

    Entidade teste = *jogador;
    teste.tamanho.y = altura_original;
    teste.posição.y += diferença;

    for (size_t i = 0; i < total_plataformas; i++) {
        if (!plataformas[i].destruída && testar_colisão_obb_jogador(teste, plataformas[i]).colidiu) {
            return false;
        }
    }
    return true;
}

static void atualizar_agachamento(
    Entidade* jogador,
    const bool* estado_teclado,
    const Entidade* plataformas,
    size_t total_plataformas,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    constexpr float ALTURA_AGACHADO = 0.28f;

    if (jogador->altura_base <= 0.05f) {
        jogador->altura_base = jogador->tamanho.y;
    }

    bool tecla_agachar = estado_teclado[SDL_SCANCODE_LCTRL] || estado_teclado[SDL_SCANCODE_C];
    bool acabou_de_agachar = tecla_agachar && !jogador->agachar_premido_antes;
    jogador->agachar_premido_antes = tecla_agachar;

    if (acabou_de_agachar &&
        !jogador->no_chão &&
        !jogador->salto_bomba_ativo &&
        !jogador->na_tirolesa &&
        !jogador->no_gancho &&
        !jogador->agarrado_borda) {
        jogador->salto_bomba_ativo            = true;
        jogador->tempo_preparação_salto_bomba = 0.14f;
        jogador->a_planar                     = false;
        jogador->a_saltar                     = false;
        jogador->velocidade                   = (Vetor3){ 0.0f, 0.0f, 0.0f };
        tocar_som(áudio, SOM_SALTO_BOMBA);
        return;
    }

    if (jogador->salto_bomba_ativo) {
        return;
    }

    bool quer_agachar = tecla_agachar && !jogador->na_tirolesa && !jogador->agarrado_borda;

    if (quer_agachar) {
        if (!jogador->agachado) {
            float diff = jogador->altura_base - ALTURA_AGACHADO;
            jogador->tamanho.y = ALTURA_AGACHADO;
            if (jogador->no_chão) {
                jogador->posição.y -= diff;
            }
            jogador->agachado = true;
            jogador->tempo_agachado = 0.0f;
        }
        if (jogador->no_chão) {
            jogador->tempo_agachado = mínimo(1.0f, jogador->tempo_agachado + delta_tempo);
        }
    } else if (jogador->agachado) {
        if (pode_levantar_jogador(jogador, plataformas, total_plataformas)) {
            float diff = jogador->altura_base - jogador->tamanho.y;
            jogador->tamanho.y = jogador->altura_base;
            if (jogador->no_chão) {
                jogador->posição.y += diff;
            }
            jogador->agachado = false;
            jogador->tempo_agachado = 0.0f;
        }
    }
}

static inline int saltos_aéreos_máximos(TipoPowerUp powerup) {
    return (powerup == POWERUP_SALTO_TRIPLO) ? 2 : 1;
}

static void emitir_partículas(
    EstadoJogo* jogo,
    Vetor3 origem,
    Vetor3 direção_base,
    size_t quantidade,
    uint32_t cor
) {
    size_t emitidas = 0;

    for (size_t i = 0; i < MÁX_PARTÍCULAS && emitidas < quantidade; i++) {
        if (jogo->partículas[i].ativa) {
            continue;
        }

        float rx = aleatório_simétrico(&jogo->semente_aleatória);
        float ry = valor_absoluto(aleatório_simétrico(&jogo->semente_aleatória));
        float rz = aleatório_simétrico(&jogo->semente_aleatória);

        jogo->partículas[i] = (Partícula){
            .posição = {
                origem.x + rx * 0.25f,
                origem.y,
                origem.z + rz * 0.25f
            },
            .velocidade = {
                direção_base.x + rx * 3.5f,
                direção_base.y + 1.5f + ry * 3.0f,
                direção_base.z + rz * 3.5f
            },
            .rotação         = { rx * PI, ry * PI, rz * PI },
            .tamanho_inicial = 0.08f + ry * 0.05f,
            .tempo_vida      = 0.35f + ry * 0.15f,
            .duração_total   = 0.35f + ry * 0.15f,
            .cor             = cor,
            .ativa           = true
        };
        emitidas++;
    }
}

static void atualizar_ganchos(
    EstadoJogo* jogo,
    const bool* estado_teclado,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    Entidade* jog = &jogo->jogador;
    bool tecla_gancho = estado_teclado[SDL_SCANCODE_E];
    bool acabou_de_premir = tecla_gancho && !jog->gancho_premido_antes;
    jog->gancho_premido_antes = tecla_gancho;

    if (jog->tempo_largar_gancho > 0.0f) {
        jog->tempo_largar_gancho = máximo(0.0f, jog->tempo_largar_gancho - delta_tempo);
    }

    if (jog->no_gancho) {
        const Gancho* g = &jogo->ganchos[jog->índice_gancho];
        if (!tecla_gancho || jog->no_chão) {
            jog->no_gancho           = false;
            jog->tempo_largar_gancho = 0.25f;
            jog->velocidade.y        = máximo(jog->velocidade.y, 4.5f);
            tocar_som(áudio, SOM_SALTO);
            return;
        }

        float avançar = 0.0f, lateral = 0.0f;
        if (estado_teclado[SDL_SCANCODE_W] || estado_teclado[SDL_SCANCODE_UP   ]) avançar += 1.0f;
        if (estado_teclado[SDL_SCANCODE_S] || estado_teclado[SDL_SCANCODE_DOWN ]) avançar -= 1.0f;
        if (estado_teclado[SDL_SCANCODE_D] || estado_teclado[SDL_SCANCODE_RIGHT]) lateral += 1.0f;
        if (estado_teclado[SDL_SCANCODE_A] || estado_teclado[SDL_SCANCODE_LEFT ]) lateral -= 1.0f;

        Vetor3 frente  = { matemática_seno(jogo->câmara.guinada), 0.0f, matemática_cosseno(jogo->câmara.guinada) };
        Vetor3 direita = { matemática_cosseno(jogo->câmara.guinada), 0.0f, -matemática_seno(jogo->câmara.guinada) };
        Vetor3 impulso = vetor3_somar(vetor3_escalar(frente, avançar), vetor3_escalar(direita, lateral));

        jog->velocidade = vetor3_somar(jog->velocidade, vetor3_escalar(impulso, 18.0f * delta_tempo));
        jog->velocidade = vetor3_escalar(jog->velocidade, 1.0f - 0.35f * delta_tempo);

        Vetor3 para_âncora = vetor3_subtrair(g->posição, jog->posição);
        float dist = raiz_quadrada(vetor3_produto_interno(para_âncora, para_âncora));
        if (dist > 0.05f) {
            Vetor3 dir_corda = vetor3_escalar(para_âncora, 1.0f / dist);
            if (dist > jog->comprimento_corda) {
                jog->posição = vetor3_subtrair(g->posição, vetor3_escalar(dir_corda, jog->comprimento_corda));
                float vel_radial = vetor3_produto_interno(jog->velocidade, dir_corda);
                if (vel_radial < 0.0f) {
                    jog->velocidade = vetor3_subtrair(jog->velocidade, vetor3_escalar(dir_corda, vel_radial));
                }
            }
            jog->guinada_visual = matemática_arco_tangente2(jog->velocidade.x, jog->velocidade.z);
        }

        jog->no_chão          = false;
        jog->na_parede        = false;
        jog->agarrado_borda   = false;
        jog->a_planar         = false;
        jog->saltos_restantes = saltos_aéreos_máximos(jogo->powerup_ativo);
        return;
    }

    if (!acabou_de_premir || jog->tempo_largar_gancho > 0.0f || jog->na_tirolesa) {
        return;
    }

    int melhor_índice = -1;
    float melhor_dist = 1e9f;

    for (size_t i = 0; i < jogo->total_ganchos; i++) {
        const Gancho* g = &jogo->ganchos[i];
        float alcance = (g->alcance > 0.5f) ? g->alcance : 11.5f;
        Vetor3 delta = vetor3_subtrair(g->posição, jog->posição);
        float dist = raiz_quadrada(vetor3_produto_interno(delta, delta));

        if (dist >= 1.2f && dist <= alcance && g->posição.y > jog->posição.y - 0.5f && dist < melhor_dist) {
            melhor_dist   = dist;
            melhor_índice = (int)i;
        }
    }

    if (melhor_índice >= 0) {
        jog->no_gancho         = true;
        jog->índice_gancho     = melhor_índice;
        jog->comprimento_corda = melhor_dist * 0.92f;
        jog->velocidade.y      = máximo(jog->velocidade.y, 3.5f);
        emitir_partículas(jogo, jogo->ganchos[melhor_índice].posição, (Vetor3){ 0.0f, -1.5f, 0.0f }, 10, 0x00F5D4FF);
        tocar_som(áudio, SOM_GANCHO);
    }
}

static void renderizar_ganchos(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    float rot = matemática_normalizar_ângulo(jogo->tempo_decorrido * 3.0f);

    for (size_t i = 0; i < jogo->total_ganchos; i++) {
        const Gancho* g = &jogo->ganchos[i];
        uint32_t cor = (g->cor != 0) ? g->cor : 0x00F5D4FF;

        Entidade âncora = {
            .posição = g->posição,
            .tamanho = { 0.28f, 0.28f, 0.28f },
            .rotação = { rot, rot, 0.0f },
            .cor     = cor
        };
        desenhar_octaedro(tela, âncora, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        Vetor3 delta = vetor3_subtrair(g->posição, jogo->jogador.posição);
        float alcance = (g->alcance > 0.5f) ? g->alcance : 11.5f;
        if (!jogo->jogador.no_gancho && vetor3_produto_interno(delta, delta) <= alcance * alcance) {
            Entidade mira = {
                .posição = { g->posição.x, g->posição.y + 0.42f, g->posição.z },
                .tamanho = { 0.34f, 0.05f, 0.34f },
                .rotação = { 0.0f, -rot * 1.5f, 0.0f },
                .cor     = 0xFFD166FF
            };
            desenhar_caixa(tela, mira, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
        }
    }

    if (jogo->jogador.no_gancho && (size_t)jogo->jogador.índice_gancho < jogo->total_ganchos) {
        const Gancho* g = &jogo->ganchos[jogo->jogador.índice_gancho];
        Vetor3 origem_mão = {
            jogo->jogador.posição.x,
            jogo->jogador.posição.y + jogo->jogador.tamanho.y * 0.8f,
            jogo->jogador.posição.z
        };
        Vetor3 delta = vetor3_subtrair(g->posição, origem_mão);
        float comp = raiz_quadrada(vetor3_produto_interno(delta, delta));
        if (comp > 0.05f) {
            Vetor3 dir = vetor3_escalar(delta, 1.0f / comp);
            float guinada = matemática_arco_tangente2(dir.x, dir.z);
            float arfagem = -matemática_arco_tangente2(dir.y, raiz_quadrada(dir.x * dir.x + dir.z * dir.z));

            Entidade corda = {
                .posição = vetor3_escalar(vetor3_somar(origem_mão, g->posição), 0.5f),
                .tamanho = { 0.045f, 0.045f, comp * 0.5f },
                .rotação = { arfagem, guinada, 0.0f },
                .cor     = 0xF1FAEEFF
            };
            desenhar_caixa(tela, corda, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
        }
    }
}

static void atualizar_movimento_horizontal(
    Entidade* jogador,
    const bool* estado_teclado,
    float guinada_câmara,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    float mult_vel = (powerup_ativo == POWERUP_VELOCIDADE) ? 1.45f : 1.0f;
    if (jogador->agachado && jogador->no_chão) {
        mult_vel *= 0.45f;
    }

    float velocidade_máxima = 7.0f * mult_vel;
    float aceleração_chão   = 55.0f * mult_vel;
    constexpr float ATRITO_CHÃO     = 65.0f;
    float aceleração_gelo   = 14.0f * mult_vel;
    constexpr float ATRITO_GELO     = 4.0f;
    float aceleração_ar     = 22.0f * mult_vel;
    constexpr float ATRITO_AR       = 6.0f;

    if (jogador->tempo_largar_borda > 0.0f) {
        jogador->tempo_largar_borda = máximo(0.0f, jogador->tempo_largar_borda - delta_tempo);
    }
    if (jogador->tempo_largar_tirolesa > 0.0f) {
        jogador->tempo_largar_tirolesa = máximo(0.0f, jogador->tempo_largar_tirolesa - delta_tempo);
    }

    if (jogador->na_tirolesa || jogador->no_gancho || jogador->salto_bomba_ativo) return;

    if (jogador->agarrado_borda) {
        atualizar_movimento_borda(jogador, estado_teclado, áudio, delta_tempo);
        return;
    }

    if (jogador->tempo_salto_parede > 0.0f) {
        jogador->tempo_salto_parede -= delta_tempo;
        return;
    }

    float avançar = 0.0f;
    float lateral = 0.0f;
    if (estado_teclado[SDL_SCANCODE_W] || estado_teclado[SDL_SCANCODE_UP   ]) avançar += 1.0f;
    if (estado_teclado[SDL_SCANCODE_S] || estado_teclado[SDL_SCANCODE_DOWN ]) avançar -= 1.0f;
    if (estado_teclado[SDL_SCANCODE_D] || estado_teclado[SDL_SCANCODE_RIGHT]) lateral += 1.0f;
    if (estado_teclado[SDL_SCANCODE_A] || estado_teclado[SDL_SCANCODE_LEFT ]) lateral -= 1.0f;

    Vetor3 frente  = { matemática_seno(guinada_câmara), 0.0f, matemática_cosseno(guinada_câmara) };
    Vetor3 direita = { matemática_cosseno(guinada_câmara), 0.0f, -matemática_seno(guinada_câmara) };

    Vetor3 direção = {
        frente.x * avançar + direita.x * lateral,
        0.0f,
        frente.z * avançar + direita.z * lateral
    };

    bool há_comando = (avançar != 0.0f || lateral != 0.0f);
    if (há_comando) {
        direção = vetor3_normalizar(direção);
        if (jogador->no_chão && jogador->normal_chão.y < 0.995f) {
            direção = vetor3_normalizar(projetar_no_plano(direção, jogador->normal_chão));
        }
    }

    float velocidade_alvo_x = direção.x * velocidade_máxima;
    float velocidade_alvo_z = direção.z * velocidade_máxima;

    float taxa_variação = 0.0f;
    if (jogador->no_chão) {
        if (jogador->no_gelo) {
            taxa_variação = há_comando ? aceleração_gelo : ATRITO_GELO;
        } else {
            taxa_variação = há_comando ? aceleração_chão : ATRITO_CHÃO;
        }
    } else {
        float vel_h_quad = jogador->velocidade.x * jogador->velocidade.x +
                           jogador->velocidade.z * jogador->velocidade.z;
        float projeção_dir = jogador->velocidade.x * direção.x + jogador->velocidade.z * direção.z;
        bool impulso_aéreo_ativo = há_comando &&
                                   (vel_h_quad > velocidade_máxima * velocidade_máxima) &&
                                   (projeção_dir > velocidade_máxima * 0.85f);

        if (impulso_aéreo_ativo) {
            taxa_variação = 0.0f;
        } else {
            taxa_variação = há_comando ? aceleração_ar : ATRITO_AR;
        }
    }

    float passo = taxa_variação * delta_tempo;
    jogador->velocidade.x = aproximar_valor(jogador->velocidade.x, velocidade_alvo_x, passo);
    jogador->velocidade.z = aproximar_valor(jogador->velocidade.z, velocidade_alvo_z, passo);

    if (jogador->no_chão && jogador->normal_chão.y < 0.995f && !jogador->a_saltar) {
        float velocidade_alvo_y = direção.y * velocidade_máxima;
        jogador->velocidade.y = aproximar_valor(jogador->velocidade.y, velocidade_alvo_y, passo);
    }
}

static void atualizar_temporizadores_salto(
    Entidade* jogador,
    bool acabou_de_premir_salto,
    float delta_tempo
) {
    constexpr float DURAÇÃO_COYOTE       = 0.12f;
    constexpr float DURAÇÃO_BUFFER_SALTO = 0.12f;

    if (jogador->no_chão) {
        jogador->temporizador_coyote = DURAÇÃO_COYOTE;
    } else if (jogador->temporizador_coyote > 0.0f) {
        jogador->temporizador_coyote -= delta_tempo;
    }

    if (acabou_de_premir_salto) {
        jogador->temporizador_buffer_salto = DURAÇÃO_BUFFER_SALTO;
    } else if (jogador->temporizador_buffer_salto > 0.0f) {
        jogador->temporizador_buffer_salto -= delta_tempo;
    }
}

static void aplicar_gravidade_e_integrar(Entidade* jogador, TipoPowerUp powerup_ativo, float delta_tempo) {
    float sinal = jogador->gravidade_invertida ? -1.0f : 1.0f;
    float gravidade = ((powerup_ativo == POWERUP_BAIXA_GRAVIDADE) ? 13.5f : 28.0f) * sinal;
    float vel_queda_máx = (powerup_ativo == POWERUP_BAIXA_GRAVIDADE) ? 11.0f : 22.0f;
    constexpr float VELOCIDADE_DESLIZE_MÁX = 3.5f;
    constexpr float VELOCIDADE_PLANAR_MÁX  = 2.4f;
    constexpr float VELOCIDADE_SALTO_BOMBA = 28.0f;

    if (jogador->na_tirolesa) {
        return;
    }

    if (jogador->salto_bomba_ativo) {
        jogador->velocidade.x = 0.0f;
        jogador->velocidade.z = 0.0f;
        if (jogador->tempo_preparação_salto_bomba > 0.0f) {
            jogador->tempo_preparação_salto_bomba = máximo(0.0f, jogador->tempo_preparação_salto_bomba - delta_tempo);
            jogador->velocidade.y = 0.0f;
            return;
        }
        jogador->velocidade.y = -VELOCIDADE_SALTO_BOMBA * sinal;
        jogador->posição.y += jogador->velocidade.y * delta_tempo;
        return;
    }

    if (!jogador->agarrado_borda) {
        jogador->velocidade.y -= gravidade * delta_tempo;
    }

    float vel_queda_relativa = jogador->velocidade.y * sinal;
    if (jogador->na_parede && vel_queda_relativa < -VELOCIDADE_DESLIZE_MÁX) {
        jogador->velocidade.y = -VELOCIDADE_DESLIZE_MÁX * sinal;
    } else if (jogador->a_planar && vel_queda_relativa < -VELOCIDADE_PLANAR_MÁX) {
        jogador->velocidade.y = -VELOCIDADE_PLANAR_MÁX * sinal;
    } else if (vel_queda_relativa < -vel_queda_máx) {
        jogador->velocidade.y = -vel_queda_máx * sinal;
    }

    jogador->posição.x += jogador->velocidade.x * delta_tempo;
    jogador->posição.y += jogador->velocidade.y * delta_tempo;
    jogador->posição.z += jogador->velocidade.z * delta_tempo;
}

void atualizar_câmara(Câmara* câmara, Entidade jogador, TipoPowerUp powerup_ativo, float delta_tempo) {
    constexpr float AUMENTO_FOV_VELOCIDADE = 0.16f;
    constexpr float AUMENTO_FOV_TIROLESA   = 0.22f;
    constexpr float AUMENTO_FOV_POWERUP    = 0.12f;

    float fov_base = (câmara->campo_visão_base > 0.1f) ? câmara->campo_visão_base : (PI / 3.0f);
    float vel_h_quad = jogador.velocidade.x * jogador.velocidade.x +
                       jogador.velocidade.z * jogador.velocidade.z;
    float vel_h = raiz_quadrada(vel_h_quad);

    float fator_vel = limitar((vel_h - 4.0f) / 8.0f, 0.0f, 1.0f);
    float fov_alvo = fov_base + fator_vel * AUMENTO_FOV_VELOCIDADE;

    if (jogador.na_tirolesa) {
        fov_alvo += AUMENTO_FOV_TIROLESA;
    }
    if (powerup_ativo == POWERUP_VELOCIDADE) {
        fov_alvo += AUMENTO_FOV_POWERUP;
    }

    float suavização_fov = limitar(8.0f * delta_tempo, 0.0f, 1.0f);
    câmara->campo_visão += (fov_alvo - câmara->campo_visão) * suavização_fov;

    Vetor3 alvo = {
        jogador.posição.x,
        jogador.posição.y + 0.6f,
        jogador.posição.z
    };

    float cos_arfagem = matemática_cosseno(câmara->arfagem);
    Vetor3 frente = {
        matemática_seno(câmara->guinada) * cos_arfagem,
        matemática_seno(câmara->arfagem),
        matemática_cosseno(câmara->guinada) * cos_arfagem
    };

    Vetor3 posição_desejada = {
        alvo.x - frente.x * câmara->distância,
        alvo.y - frente.y * câmara->distância,
        alvo.z - frente.z * câmara->distância
    };

    float suavização = limitar(14.0f * delta_tempo, 0.0f, 1.0f);
    câmara->posição.x += (posição_desejada.x - câmara->posição.x) * suavização;
    câmara->posição.y += (posição_desejada.y - câmara->posição.y) * suavização;
    câmara->posição.z += (posição_desejada.z - câmara->posição.z) * suavização;
}

static void atualizar_plataforma_frágil(Entidade* plat, float delta_tempo) {
    constexpr float TEMPO_ATÉ_CAIR    = 0.8f;
    constexpr float TEMPO_REGENERAÇÃO = 3.0f;

    if (plat->destruída) {
        plat->temporizador_estado -= delta_tempo;
        if (plat->temporizador_estado <= 0.0f) {
            plat->destruída           = false;
            plat->pisada              = false;
            plat->temporizador_estado = 0.0f;
            plat->posição             = plat->posição_base;
            plat->velocidade          = (Vetor3){ 0.0f, 0.0f, 0.0f };
        }
        return;
    }

    if (plat->pisada) {
        plat->temporizador_estado += delta_tempo;
        float tremor = matemática_seno(plat->temporizador_estado * 45.0f) * 0.08f;
        plat->posição.x = plat->posição_base.x + tremor;

        if (plat->temporizador_estado >= TEMPO_ATÉ_CAIR) {
            plat->destruída           = true;
            plat->temporizador_estado = TEMPO_REGENERAÇÃO;
        }
    }
}

static void atualizar_plataforma_cíclica(Entidade* plat, float tempo_decorrido) {
    constexpr float JANELA_AVISO = 0.85f;

    float t_visível = plat->duração_visível > 0.1f ? plat->duração_visível : 2.5f;
    float t_oculta  = plat->duração_oculta  > 0.1f ? plat->duração_oculta  : 1.8f;
    float período   = t_visível + t_oculta;

    float fase = módulo_positivo(tempo_decorrido + plat->desfasamento_ciclo, período);
    plat->destruída = (fase >= t_visível);

    if (!plat->destruída) {
        float tempo_restante = t_visível - fase;
        if (tempo_restante < JANELA_AVISO) {
            float proporção = limitar(tempo_restante / JANELA_AVISO, 0.0f, 1.0f);
            uint32_t alfa = (uint32_t)(70.0f + 185.0f * proporção);
            plat->cor = 0x9B5DE500u | alfa;
        } else {
            plat->cor = 0x9B5DE5FFu;
        }
    }
}

void atualizar_plataformas(Entidade* plataformas, size_t total_plataformas, float tempo_decorrido, float delta_tempo) {
    for (size_t i = 0; i < total_plataformas; i++) {
        Entidade* plat = &plataformas[i];

        if (plat->tipo == PLATAFORMA_FRÁGIL) {
            atualizar_plataforma_frágil(plat, delta_tempo);
            continue;
        }

        if (plat->tipo == PLATAFORMA_CÍCLICA) {
            atualizar_plataforma_cíclica(plat, tempo_decorrido);
            if (plat->destruída) {
                plat->velocidade = (Vetor3){ 0.0f, 0.0f, 0.0f };
                continue;
            }
        }

        plat->rotação.x = matemática_normalizar_ângulo(plat->rotação.x + plat->velocidade_angular.x * delta_tempo);
        plat->rotação.y = matemática_normalizar_ângulo(plat->rotação.y + plat->velocidade_angular.y * delta_tempo);
        plat->rotação.z = matemática_normalizar_ângulo(plat->rotação.z + plat->velocidade_angular.z * delta_tempo);

        if (plat->amplitude.x == 0.0f && plat->amplitude.y == 0.0f && plat->amplitude.z == 0.0f) {
            plat->velocidade = (Vetor3){ 0.0f, 0.0f, 0.0f };
            continue;
        }

        Vetor3 posição_anterior = plat->posição;

        plat->posição.x = plat->posição_base.x + plat->amplitude.x * matemática_seno(tempo_decorrido * plat->frequência);
        plat->posição.y = plat->posição_base.y + plat->amplitude.y * matemática_seno(tempo_decorrido * plat->frequência);
        plat->posição.z = plat->posição_base.z + plat->amplitude.z * matemática_seno(tempo_decorrido * plat->frequência);

        plat->velocidade.x = plat->posição.x - posição_anterior.x;
        plat->velocidade.y = plat->posição.y - posição_anterior.y;
        plat->velocidade.z = plat->posição.z - posição_anterior.z;

        if (plat->tempo_recarga_portal > 0.0f) {
            plat->tempo_recarga_portal = máximo(0.0f, plat->tempo_recarga_portal - delta_tempo);
        }
    }
}

static void atualizar_partículas(Partícula* partículas, size_t total, float delta_tempo) {
    constexpr float GRAVIDADE_PARTÍCULA = 18.0f;

    for (size_t i = 0; i < total; i++) {
        if (!partículas[i].ativa) {
            continue;
        }

        partículas[i].tempo_vida -= delta_tempo;
        if (partículas[i].tempo_vida <= 0.0f) {
            partículas[i].ativa = false;
            continue;
        }

        partículas[i].velocidade.y -= GRAVIDADE_PARTÍCULA * delta_tempo;
        partículas[i].posição.x    += partículas[i].velocidade.x * delta_tempo;
        partículas[i].posição.y    += partículas[i].velocidade.y * delta_tempo;
        partículas[i].posição.z    += partículas[i].velocidade.z * delta_tempo;

        partículas[i].rotação.x = matemática_normalizar_ângulo(partículas[i].rotação.x + 6.0f * delta_tempo);
        partículas[i].rotação.y = matemática_normalizar_ângulo(partículas[i].rotação.y + 6.0f * delta_tempo);
    }
}

static void renderizar_partículas(
    Tela* tela,
    const Partícula* partículas,
    size_t total,
    Matriz4 vista_projeção,
    Vetor3 posição_câmara,
    Vetor3 direção_luz,
    uint32_t cor_nevoeiro
) {
    for (size_t i = 0; i < total; i++) {
        if (!partículas[i].ativa) {
            continue;
        }

        float proporção = limitar(partículas[i].tempo_vida / partículas[i].duração_total, 0.0f, 1.0f);
        float escala    = partículas[i].tamanho_inicial * proporção;

        Entidade cubo_partícula = {
            .posição = partículas[i].posição,
            .tamanho = { escala, escala, escala },
            .rotação = partículas[i].rotação,
            .cor     = partículas[i].cor
        };

        desenhar_caixa(tela, cubo_partícula, vista_projeção, posição_câmara, direção_luz, cor_nevoeiro, TEXTURA_NENHUMA, 0.0f);
    }
}

// ============================================================================
// 6. SÍNTESE DE ÁUDIO PROCEDIMENTAL
// ============================================================================

bool inicializar_áudio(SistemaÁudio* áudio) {
    *áudio = (SistemaÁudio){
        .semente_ruído           = 0x12345678u,
        .corte_filtro_música     = 1.0f,
        .intensidade_percussão   = 0.75f,
        .multiplicador_andamento = 1.0f,
        .música_ativa            = true
    };

    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        return false;
    }

    SDL_AudioSpec especificação = {
        .format   = SDL_AUDIO_F32,
        .channels = 1,
        .freq     = TAXA_AMOSTRAGEM_ÁUDIO
    };

    áudio->fluxo = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &especificação, NULL, NULL
    );
    if (!áudio->fluxo) {
        return false;
    }

    SDL_ResumeAudioStreamDevice(áudio->fluxo);
    return true;
}

static float gerar_amostra_acorde(
    SistemaÁudio* áudio,
    const NotaMusical* nota,
    float passo_tempo,
    float envoltória
) {
    float soma = 0.0f;
    size_t vozes_ativas = 0;

    for (size_t v = 0; v < MÁX_VOZES_ACORDE; v++) {
        float freq = nota->freqs_acorde[v];
        if (freq <= 0.0f) continue;

        áudio->fases_acorde[v] += freq * passo_tempo;
        if (áudio->fases_acorde[v] >= 1.0f) {
            áudio->fases_acorde[v] -= 1.0f;
        }

        float tri  = 4.0f * valor_absoluto(áudio->fases_acorde[v] - 0.5f) - 1.0f;
        float seno = matemática_seno(áudio->fases_acorde[v] * DOIS_PI);
        soma += (tri * 0.40f + seno * 0.60f);
        vozes_ativas++;
    }

    if (vozes_ativas == 0) return 0.0f;
    return (soma / (float)vozes_ativas) * envoltória * 0.142f;
}

static float gerar_amostra_arpejo(
    SistemaÁudio* áudio,
    const NotaMusical* nota,
    float progresso_nota,
    float passo_tempo
) {
    size_t subdivisões = (nota->duração > 0.60f) ? 4 : 2;
    float pos_subdiv = progresso_nota * (float)subdivisões;
    size_t índice = (size_t)pos_subdiv;
    if (índice >= subdivisões) índice = subdivisões - 1;

    size_t voz = (áudio->índice_nota_música + índice) % MÁX_VOZES_ACORDE;
    float freq = nota->freqs_acorde[voz];
    if (freq <= 0.0f) return 0.0f;

    float fase_local = pos_subdiv - (float)índice;
    float envoltória = (fase_local < 0.12f)
        ? (fase_local / 0.12f)
        : (1.0f - (fase_local - 0.12f) * 0.85f);

    áudio->fase_arpejo += freq * passo_tempo;
    if (áudio->fase_arpejo >= 1.0f) {
        áudio->fase_arpejo -= 1.0f;
    }

    float tri = 4.0f * valor_absoluto(áudio->fase_arpejo - 0.5f) - 1.0f;
    return tri * limitar(envoltória, 0.0f, 1.0f) * 0.122f;
}

static NotaMusical obter_nota_tema(size_t tema, size_t* índice_nota, float* tempo_nota, float passo_tempo, float andamento) {
    static constexpr NotaMusical PARTITURA_A[] = {
        { 523.25f, 130.81f, { 261.63f, 329.63f, 392.00f, 493.88f }, 0.48f },
        { 659.25f, 130.81f, { 261.63f, 329.63f, 392.00f, 493.88f }, 0.48f },
        { 783.99f, 196.00f, { 261.63f, 329.63f, 392.00f, 493.88f }, 0.48f },
        { 659.25f, 196.00f, { 261.63f, 329.63f, 392.00f, 493.88f }, 0.48f },
        { 587.33f, 110.00f, { 220.00f, 261.63f, 329.63f, 392.00f }, 0.48f },
        { 523.25f, 110.00f, { 220.00f, 261.63f, 329.63f, 392.00f }, 0.48f },
        { 493.88f, 164.81f, { 220.00f, 261.63f, 329.63f, 392.00f }, 0.96f },
        { 440.00f,  87.31f, { 174.61f, 220.00f, 261.63f, 329.63f }, 0.48f },
        { 523.25f,  87.31f, { 174.61f, 220.00f, 261.63f, 329.63f }, 0.48f },
        { 659.25f, 130.81f, { 174.61f, 220.00f, 261.63f, 329.63f }, 0.48f },
        { 587.33f, 130.81f, { 174.61f, 220.00f, 261.63f, 329.63f }, 0.48f },
        { 392.00f,  98.00f, { 196.00f, 246.94f, 293.66f, 349.23f }, 0.48f },
        { 493.88f,  98.00f, { 196.00f, 246.94f, 293.66f, 349.23f }, 0.48f },
        { 523.25f, 130.81f, { 261.63f, 329.63f, 392.00f, 493.88f }, 0.96f }
    };

    static constexpr NotaMusical PARTITURA_B[] = {
        { 587.33f,  73.42f, { 146.83f, 174.61f, 220.00f, 261.63f }, 0.42f },
        { 659.25f,  73.42f, { 146.83f, 174.61f, 220.00f, 261.63f }, 0.42f },
        { 698.46f, 110.00f, { 146.83f, 174.61f, 220.00f, 261.63f }, 0.42f },
        { 880.00f, 110.00f, { 146.83f, 174.61f, 220.00f, 261.63f }, 0.42f },
        { 783.99f, 116.54f, { 116.54f, 146.83f, 174.61f, 220.00f }, 0.42f },
        { 698.46f, 116.54f, { 116.54f, 146.83f, 174.61f, 220.00f }, 0.42f },
        { 659.25f,  87.31f, { 116.54f, 146.83f, 174.61f, 220.00f }, 0.84f },
        { 523.25f,  65.41f, { 130.81f, 164.81f, 196.00f, 246.94f }, 0.42f },
        { 587.33f,  65.41f, { 130.81f, 164.81f, 196.00f, 246.94f }, 0.42f },
        { 659.25f,  98.00f, { 130.81f, 164.81f, 196.00f, 246.94f }, 0.42f },
        { 523.25f,  98.00f, { 130.81f, 164.81f, 196.00f, 246.94f }, 0.42f },
        { 440.00f, 110.00f, { 110.00f, 138.59f, 164.81f, 220.00f }, 0.42f },
        { 554.37f, 110.00f, { 110.00f, 138.59f, 164.81f, 220.00f }, 0.42f },
        { 587.33f,  73.42f, { 146.83f, 174.61f, 220.00f, 261.63f }, 0.84f }
    };

    constexpr size_t TOTAL_A = sizeof(PARTITURA_A) / sizeof(PARTITURA_A[0]);
    constexpr size_t TOTAL_B = sizeof(PARTITURA_B) / sizeof(PARTITURA_B[0]);

    bool usar_tema_b = (tema % 2) == 1;
    const NotaMusical* partitura = usar_tema_b ? PARTITURA_B : PARTITURA_A;
    size_t total_notas = usar_tema_b ? TOTAL_B : TOTAL_A;

    if (*índice_nota >= total_notas) {
        *índice_nota = 0;
    }

    NotaMusical nota = partitura[*índice_nota];
    nota.duração /= andamento;
    *tempo_nota += passo_tempo;

    if (*tempo_nota >= nota.duração) {
        *tempo_nota -= nota.duração;
        *índice_nota = (*índice_nota + 1) % total_notas;
        nota = partitura[*índice_nota];
        nota.duração /= andamento;
    }

    return nota;
}

static float gerar_amostra_percussão(
    SistemaÁudio* áudio,
    float progresso_nota,
    float duração_nota,
    float passo_tempo
) {
    float intensidade = limitar(áudio->intensidade_percussão, 0.0f, 1.5f);
    if (intensidade <= 0.01f || duração_nota <= 0.01f) {
        return 0.0f;
    }

    size_t subdivisões   = (duração_nota > 0.60f) ? 4 : 2;
    float pos_subdiv     = progresso_nota * (float)subdivisões;
    size_t passo_local   = (size_t)pos_subdiv;
    if (passo_local >= subdivisões) passo_local = subdivisões - 1;

    float instante_local = (pos_subdiv - (float)passo_local) * (duração_nota / (float)subdivisões);
    size_t tempo_compasso = (áudio->índice_nota_música * 2 + passo_local) % 4;
    float saída          = 0.0f;

    if (tempo_compasso == 0 || (tempo_compasso == 2 && (áudio->tema_musical % 2) == 1)) {
        if (instante_local < 0.14f) {
            float t = instante_local / 0.14f;
            float env = (1.0f - t) * (1.0f - t);
            float freq = 135.0f - 93.0f * t;
            áudio->fase_bumbo += freq * passo_tempo;
            if (áudio->fase_bumbo >= 1.0f) áudio->fase_bumbo -= 1.0f;
            saída += matemática_seno(áudio->fase_bumbo * DOIS_PI) * env * 0.24f;
        }
    } else if (tempo_compasso == 2) {
        if (instante_local < 0.12f) {
            float t = instante_local / 0.12f;
            float env = (1.0f - t) * (1.0f - t);
            float bruto = aleatório_simétrico(&áudio->semente_ruído);
            áudio->amostra_ruído_caixa += 0.35f * (bruto - áudio->amostra_ruído_caixa);
            float corpo = matemática_seno(instante_local * 190.0f * DOIS_PI) * 0.35f;
            saída += (áudio->amostra_ruído_caixa * 0.75f + corpo) * env * 0.16f;
        }
    }

    if (instante_local < 0.045f) {
        float t = instante_local / 0.045f;
        float env = (1.0f - t) * (1.0f - t);
        float brilho = matemática_seno(instante_local * 6800.0f * DOIS_PI);
        float ruído  = aleatório_simétrico(&áudio->semente_ruído);
        saída += (brilho * 0.45f + ruído * 0.55f) * env * 0.055f;
    }

    return saída * intensidade;
}

static float gerar_amostra_música(SistemaÁudio* áudio, float passo_tempo) {
    if (!áudio->música_ativa) return 0.0f;

    static constexpr float TRANSPOSIÇÃO_TEMA[6] = { 1.0f, 1.0f, 1.05946f, 0.94387f, 1.12246f, 1.05946f };

    float escala_tom = TRANSPOSIÇÃO_TEMA[áudio->tema_musical % 6];
    float andamento  = (áudio->multiplicador_andamento > 0.2f) ? áudio->multiplicador_andamento : 1.0f;

    NotaMusical nota = obter_nota_tema(
        áudio->tema_musical,
        &áudio->índice_nota_música,
        &áudio->tempo_nota_música,
        passo_tempo,
        andamento
    );

    nota.freq_melodia *= escala_tom;
    nota.freq_baixo   *= escala_tom;
    for (size_t v = 0; v < MÁX_VOZES_ACORDE; v++) {
        nota.freqs_acorde[v] *= escala_tom;
    }

    float progresso   = limitar(áudio->tempo_nota_música / nota.duração, 0.0f, 1.0f);
    float env_melodia = (progresso < 0.04f) ? (progresso / 0.04f) : (1.0f - (progresso - 0.04f) * 0.55f);
    float env_baixo   = (progresso < 0.04f) ? (progresso / 0.04f) : (1.0f - (progresso - 0.04f) * 0.70f);
    float env_acorde  = (progresso < 0.10f) ? (progresso / 0.10f) : (1.0f - (progresso - 0.10f) * 0.45f);

    áudio->fase_melodia += nota.freq_melodia * passo_tempo;
    if (áudio->fase_melodia >= 1.0f) áudio->fase_melodia -= 1.0f;
    float tri_melodia  = 4.0f * valor_absoluto(áudio->fase_melodia - 0.5f) - 1.0f;
    float seno_melodia = matemática_seno(áudio->fase_melodia * DOIS_PI);
    float onda_melodia = ((áudio->tema_musical % 2) == 1)
        ? (tri_melodia * 0.45f + seno_melodia * 0.55f)
        : (tri_melodia * 0.70f + seno_melodia * 0.30f);

    áudio->fase_baixo += nota.freq_baixo * passo_tempo;
    if (áudio->fase_baixo >= 1.0f) áudio->fase_baixo -= 1.0f;
    float onda_baixo = matemática_seno(áudio->fase_baixo * DOIS_PI);

    float amostra_acorde    = gerar_amostra_acorde(áudio, &nota, passo_tempo, env_acorde);
    float amostra_arpejo    = gerar_amostra_arpejo(áudio, &nota, progresso, passo_tempo);
    float amostra_percussão = gerar_amostra_percussão(áudio, progresso, nota.duração, passo_tempo);

    float bruta = (onda_melodia * env_melodia * 0.125f) +
                  (onda_baixo   * env_baixo   * 0.195f) +
                  amostra_acorde +
                  amostra_arpejo +
                  amostra_percussão;

    float alfa = limitar(áudio->corte_filtro_música, 0.04f, 1.0f);
    áudio->amostra_filtro_música += alfa * (bruta - áudio->amostra_filtro_música);
    return áudio->amostra_filtro_música;
}

void libertar_áudio(SistemaÁudio* áudio) {
    if (áudio->fluxo) {
        SDL_DestroyAudioStream(áudio->fluxo);
        áudio->fluxo = NULL;
    }
}

void tocar_som(SistemaÁudio* áudio, TipoSom tipo) {
    if (!áudio || !áudio->fluxo) return;

    CanalÁudio novo = { .ativo = true };

    switch (tipo) {
        case SOM_SALTO:
            novo.onda = ONDA_QUADRADA;
            novo.freq_inicial = 240.0f; novo.freq_final = 560.0f;
            novo.volume = 0.12f; novo.duração = 0.16f;
            break;
        case SOM_SALTO_DUPLO:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 380.0f; novo.freq_final = 840.0f;
            novo.volume = 0.24f; novo.duração = 0.18f;
            break;
        case SOM_SALTO_PAREDE:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 340.0f; novo.freq_final = 760.0f;
            novo.volume = 0.28f; novo.duração = 0.18f;
            break;
        case SOM_ATERRAGEM:
            novo.onda = ONDA_RUÍDO;
            novo.freq_inicial = 180.0f; novo.freq_final = 60.0f;
            novo.volume = 0.12f; novo.duração = 0.11f;
            break;
        case SOM_TRAMPOLIM:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 220.0f; novo.freq_final = 920.0f;
            novo.volume = 0.44f; novo.duração = 0.30f;
            break;
        case SOM_PLATAFORMA_FRÁGIL:
            novo.onda = ONDA_RUÍDO;
            novo.freq_inicial = 400.0f; novo.freq_final = 140.0f;
            novo.volume = 0.12f; novo.duração = 0.14f;
            break;
        case SOM_QUEDA:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 380.0f; novo.freq_final = 75.0f;
            novo.volume = 0.50f; novo.duração = 0.45f;
            break;
        case SOM_OBJETIVO:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 523.25f; novo.freq_final = 1046.50f;
            novo.volume = 0.32f; novo.duração = 0.40f;
            break;
        case SOM_COLECIONÁVEL:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 660.0f; novo.freq_final = 990.0f;
            novo.volume = 0.56f; novo.duração = 0.14f;
            break;
        case SOM_DERROTAR_INIMIGO:
            novo.onda = ONDA_QUADRADA;
            novo.freq_inicial = 480.0f; novo.freq_final = 160.0f;
            novo.volume = 0.15f; novo.duração = 0.18f;
            break;
        case SOM_INTERRUPTOR:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 440.0f; novo.freq_final = 880.0f;
            novo.volume = 0.35f; novo.duração = 0.22f;
            break;
        case SOM_PONTO_CONTROLO:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 493.88f; novo.freq_final = 987.77f;
            novo.volume = 0.34f; novo.duração = 0.28f;
            break;
        case SOM_DISPARO_CANHÃO:
            novo.onda = ONDA_RUÍDO;
            novo.freq_inicial = 160.0f; novo.freq_final = 45.0f;
            novo.volume = 0.10f; novo.duração = 0.22f;
            break;
        case SOM_CHAVE:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 783.99f; novo.freq_final = 1174.66f;
            novo.volume = 0.45f; novo.duração = 0.20f;
            break;
        case SOM_FECHADURA:
            novo.onda = ONDA_QUADRADA;
            novo.freq_inicial = 330.0f; novo.freq_final = 660.0f;
            novo.volume = 0.22f; novo.duração = 0.28f;
            break;
        case SOM_DANO:
            novo.onda = ONDA_QUADRADA;
            novo.freq_inicial = 210.0f; novo.freq_final = 85.0f;
            novo.volume = 0.26f; novo.duração = 0.24f;
            break;
        case SOM_ESCUDO_RICOCHETE:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 920.0f; novo.freq_final = 310.0f;
            novo.volume = 0.36f; novo.duração = 0.16f;
            break;
        case SOM_POWERUP:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 440.0f; novo.freq_final = 1320.0f;
            novo.volume = 0.36f; novo.duração = 0.28f;
            break;
        case SOM_GANCHO:
            novo.onda = ONDA_QUADRADA;
            novo.freq_inicial = 620.0f; novo.freq_final = 1240.0f;
            novo.volume = 0.20f; novo.duração = 0.13f;
            break;
        case SOM_TIROLESA:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 540.0f; novo.freq_final = 960.0f;
            novo.volume = 0.28f; novo.duração = 0.22f;
            break;
        case SOM_PORTAL:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 280.0f; novo.freq_final = 1120.0f;
            novo.volume = 0.42f; novo.duração = 0.32f;
            break;
        case SOM_GRAVIDADE:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 640.0f; novo.freq_final = 190.0f;
            novo.volume = 0.44f; novo.duração = 0.34f;
            break;
        case SOM_SALTO_BOMBA:
            novo.onda = ONDA_QUADRADA;
            novo.freq_inicial = 520.0f; novo.freq_final = 110.0f;
            novo.volume = 0.22f; novo.duração = 0.20f;
            break;
        case SOM_SALTO_LONGO:
            novo.onda = ONDA_TRIANGULAR;
            novo.freq_inicial = 310.0f; novo.freq_final = 780.0f;
            novo.volume = 0.28f; novo.duração = 0.22f;
            break;
        case SOM_BOLHA_ÁGUA:
            novo.onda = ONDA_SENO;
            novo.freq_inicial = 420.0f; novo.freq_final = 890.0f;
            novo.volume = 0.24f; novo.duração = 0.12f;
            break;
    }

    for (size_t i = 0; i < MÁX_CANAIS_ÁUDIO; i++) {
        if (!áudio->canais[i].ativo) {
            áudio->canais[i] = novo;
            return;
        }
    }
    áudio->canais[0] = novo;
}

void tocar_som_posicional(
    SistemaÁudio* áudio,
    TipoSom tipo,
    Vetor3 origem_som,
    Vetor3 posição_ouvinte,
    float alcance_máximo
) {
    if (!áudio || !áudio->fluxo || alcance_máximo <= 0.0f) return;

    Vetor3 delta = vetor3_subtrair(origem_som, posição_ouvinte);
    float dist_quad = vetor3_produto_interno(delta, delta);
    float alcance_quad = alcance_máximo * alcance_máximo;

    if (dist_quad >= alcance_quad) return;

    float distância = raiz_quadrada(dist_quad);
    float fator = 1.0f - (distância / alcance_máximo);
    float ganho = fator * fator;

    tocar_som(áudio, tipo);

    for (size_t i = MÁX_CANAIS_ÁUDIO; i > 0; i--) {
        CanalÁudio* canal = &áudio->canais[i - 1];
        if (canal->ativo && canal->tempo_decorrido == 0.0f) {
            canal->volume *= ganho;
            break;
        }
    }
}

static float gerar_amostra_canal(CanalÁudio* canal, uint32_t* semente) {
    float progresso  = canal->tempo_decorrido / canal->duração;
    float envoltória = (1.0f - progresso) * (1.0f - progresso);
    float freq_atual = canal->freq_inicial + (canal->freq_final - canal->freq_inicial) * progresso;

    canal->fase += freq_atual / (float)TAXA_AMOSTRAGEM_ÁUDIO;
    if (canal->fase >= 1.0f) {
        canal->fase -= 1.0f;
    }

    float onda = 0.0f;
    switch (canal->onda) {
        case ONDA_SENO:
            onda = matemática_seno(canal->fase * DOIS_PI);
            break;
        case ONDA_QUADRADA:
            onda = (canal->fase < 0.5f) ? 1.0f : -1.0f;
            break;
        case ONDA_TRIANGULAR:
            onda = 4.0f * valor_absoluto(canal->fase - 0.5f) - 1.0f;
            break;
        case ONDA_RUÍDO:
            onda = aleatório_simétrico(semente);
            break;
    }

    canal->tempo_decorrido += 1.0f / (float)TAXA_AMOSTRAGEM_ÁUDIO;
    if (canal->tempo_decorrido >= canal->duração) {
        canal->ativo = false;
    }

    return onda * envoltória * canal->volume;
}

void atualizar_áudio(SistemaÁudio* áudio, float delta_tempo) {
    if (!áudio || !áudio->fluxo) return;

    constexpr int AMOSTRAS_ALVO = (TAXA_AMOSTRAGEM_ÁUDIO / 30);
    constexpr float PASSO_TEMPO = 1.0f / (float)TAXA_AMOSTRAGEM_ÁUDIO;

    int bytes_na_fila = SDL_GetAudioStreamQueued(áudio->fluxo);
    int amostras_na_fila = bytes_na_fila / (int)sizeof(float);

    int amostras_gerar = (int)(delta_tempo * (float)TAXA_AMOSTRAGEM_ÁUDIO) + (AMOSTRAS_ALVO - amostras_na_fila);
    if (amostras_gerar <= 0) return;
    if (amostras_gerar > 2048) amostras_gerar = 2048;

    float buffer[2048];
    for (int s = 0; s < amostras_gerar; s++) {
        float mistura = gerar_amostra_música(áudio, PASSO_TEMPO);
        for (size_t c = 0; c < MÁX_CANAIS_ÁUDIO; c++) {
            if (áudio->canais[c].ativo) {
                mistura += gerar_amostra_canal(&áudio->canais[c], &áudio->semente_ruído);
            }
        }
        buffer[s] = limitar(mistura, -0.85f, 0.85f);
    }

    SDL_PutAudioStreamData(áudio->fluxo, buffer, amostras_gerar * (int)sizeof(float));
}

// ============================================================================
// 7. FUNÇÕES MODIFICADAS PARA DISPARAR OS EFEITOS SONOROS
// ============================================================================

static void aplicar_dinâmica_superfície(
    Entidade* jogador,
    const Entidade* plat,
    Vetor3 normal_superfície,
    float delta_tempo
) {
    constexpr float GRAVIDADE_RAMPA        = 28.0f;
    constexpr float LIMIAR_INCLINAÇÃO      = 0.995f;
    constexpr float ATRITO_ESTÁTICO_NORMAL = 6.5f;
    constexpr float ATRITO_ESTÁTICO_GELO   = 1.2f;

    float sinal = jogador->gravidade_invertida ? -1.0f : 1.0f;
    Vetor3 raio_contacto   = vetor3_subtrair(jogador->posição, plat->posição);
    Vetor3 vel_tangencial  = vetor3_produto_externo(plat->velocidade_angular, raio_contacto);
    Vetor3 arrasto_rotação = vetor3_escalar(vel_tangencial, delta_tempo);

    jogador->posição = vetor3_somar(jogador->posição, plat->velocidade);
    jogador->posição = vetor3_somar(jogador->posição, arrasto_rotação);

    if (plat->tipo == PLATAFORMA_ESTEIRA) {
        Matriz4 rot = obter_matriz_rotação(plat->rotação);
        Vetor3 dir_esteira_mundo = rodar_local_para_mundo(plat->velocidade_esteira, rot);
        jogador->posição = vetor3_somar(jogador->posição, vetor3_escalar(dir_esteira_mundo, delta_tempo));
    }

    if (valor_absoluto(plat->velocidade_angular.y) > 1e-5f) {
        float delta_guinada = plat->velocidade_angular.y * delta_tempo;
        jogador->velocidade     = rodar_vetor_y(jogador->velocidade, delta_guinada);
        jogador->guinada_visual = matemática_normalizar_ângulo(jogador->guinada_visual + delta_guinada);
    }

    if ((normal_superfície.y * sinal) < LIMIAR_INCLINAÇÃO) {
        Vetor3 gravidade_mundo = { 0.0f, -GRAVIDADE_RAMPA * sinal, 0.0f };
        Vetor3 acel_rampa      = projetar_no_plano(gravidade_mundo, normal_superfície);
        float mag_acel         = raiz_quadrada(vetor3_produto_interno(acel_rampa, acel_rampa));
        float atrito_estático  = jogador->no_gelo ? ATRITO_ESTÁTICO_GELO : ATRITO_ESTÁTICO_NORMAL;

        if (mag_acel > atrito_estático) {
            float fator_efetivo = (mag_acel - atrito_estático) / mag_acel;
            Vetor3 impulso = vetor3_escalar(acel_rampa, fator_efetivo * delta_tempo);
            jogador->velocidade = vetor3_somar(jogador->velocidade, impulso);
        }

        if ((jogador->velocidade.y * sinal) <= 0.5f) {
            jogador->velocidade = projetar_no_plano(jogador->velocidade, normal_superfície);
            jogador->velocidade.y -= 1.2f * sinal;
        }
    }
}

static bool tentar_agarrar_borda(
    Entidade* jogador,
    const Entidade* plat,
    Vetor3 normal_parede,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio
) {
    if (plat->tipo == PLATAFORMA_FECHADURA ||
        jogador->tempo_largar_borda > 0.0f ||
        jogador->velocidade.y > 2.2f) {
        return false;
    }

    Matriz4 rot = obter_matriz_rotação(plat->rotação);
    Vetor3 cima_plat = rodar_local_para_mundo((Vetor3){ 0.0f, 1.0f, 0.0f }, rot);
    if (cima_plat.y < 0.85f) {
        return false;
    }

    float topo_jogador_mundo = jogador->posição.y + jogador->tamanho.y;
    Vetor3 mãos_mundo = { jogador->posição.x, topo_jogador_mundo, jogador->posição.z };
    Vetor3 mãos_local = rodar_mundo_para_local(vetor3_subtrair(mãos_mundo, plat->posição), rot);
    float diff_topo = mãos_local.y - plat->tamanho.y;

    if (diff_topo < -0.35f || diff_topo > 0.35f) {
        return false;
    }

    Vetor3 alvo_local = { mãos_local.x, plat->tamanho.y - jogador->tamanho.y * 0.85f, mãos_local.z };
    Vetor3 alvo_mundo = vetor3_somar(plat->posição, rodar_local_para_mundo(alvo_local, rot));

    jogador->posição.y        = alvo_mundo.y;
    jogador->velocidade       = (Vetor3){ 0.0f, 0.0f, 0.0f };
    jogador->agarrado_borda   = true;
    jogador->normal_borda     = normal_parede;
    jogador->na_parede        = false;
    jogador->a_saltar         = false;
    jogador->a_planar         = false;
    jogador->saltos_restantes = saltos_aéreos_máximos(powerup_ativo);
    jogador->guinada_visual   = matemática_arco_tangente2(-normal_parede.x, -normal_parede.z);

    tocar_som(áudio, SOM_ATERRAGEM);
    return true;
}

static bool tentar_teletransportar_portal(
    Entidade* jogador,
    Entidade* plataformas,
    size_t total_plataformas,
    size_t índice_origem,
    SistemaÁudio* áudio
) {
    Entidade* origem = &plataformas[índice_origem];
    if (origem->tempo_recarga_portal > 0.0f || origem->canal_portal <= 0) {
        return false;
    }

    for (size_t i = 0; i < total_plataformas; i++) {
        if (i == índice_origem) continue;
        Entidade* destino = &plataformas[i];
        if (destino->tipo != PLATAFORMA_PORTAL || destino->destruída) continue;
        if (destino->canal_portal != origem->canal_portal) continue;

        Matriz4 rot_dest = obter_matriz_rotação(destino->rotação);
        Vetor3 saída_local = { 0.0f, destino->tamanho.y + jogador->tamanho.y + 0.15f, 0.0f };
        jogador->posição = vetor3_somar(destino->posição, rodar_local_para_mundo(saída_local, rot_dest));

        origem->tempo_recarga_portal  = 0.85f;
        destino->tempo_recarga_portal = 0.85f;
        jogador->velocidade.y = máximo(jogador->velocidade.y, 4.5f);
        tocar_som(áudio, SOM_PORTAL);
        return true;
    }
    return false;
}

static void aplicar_resposta_plataforma(
    Entidade* jogador,
    Entidade* plataformas,
    size_t total_plataformas,
    size_t índice_plat,
    ResultadoColisão res,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    Entidade* plat = &plataformas[índice_plat];
    float sinal = jogador->gravidade_invertida ? -1.0f : 1.0f;

    jogador->posição = vetor3_somar(
        jogador->posição,
        vetor3_escalar(res.normal_mundo, res.penetração)
    );

    float vel_normal = vetor3_produto_interno(jogador->velocidade, res.normal_mundo);
    if (vel_normal < 0.0f) {
        jogador->velocidade = vetor3_subtrair(
            jogador->velocidade,
            vetor3_escalar(res.normal_mundo, vel_normal)
        );
    }

    if ((res.normal_mundo.y * sinal) > 0.55f) {
        bool foi_salto_bomba          = jogador->salto_bomba_ativo;
        jogador->salto_bomba_ativo    = false;
        jogador->saltos_restantes     = saltos_aéreos_máximos(powerup_ativo);
        jogador->a_planar             = false;
        jogador->pode_planar          = false;
        jogador->agarrado_borda       = false;

        if (plat->tipo == PLATAFORMA_GRAVIDADE) {
            jogador->gravidade_invertida = !jogador->gravidade_invertida;
            jogador->velocidade.y = 4.5f * (jogador->gravidade_invertida ? 1.0f : -1.0f);
            jogador->no_chão = false;
            tocar_som(áudio, SOM_GRAVIDADE);
            return;
        }

        if (plat->tipo == PLATAFORMA_ELÁSTICA) {
            float força_trampolim = foi_salto_bomba ? 24.5f : 18.5f;
            jogador->velocidade = vetor3_escalar(res.normal_mundo, força_trampolim);
            jogador->no_chão    = false;
            jogador->a_saltar   = true;
            tocar_som(áudio, SOM_TRAMPOLIM);
            return;
        }

        if (plat->tipo == PLATAFORMA_IMPULSO) {
            Matriz4 rot = obter_matriz_rotação(plat->rotação);
            Vetor3 frente = rodar_local_para_mundo((Vetor3){ 0.0f, 0.0f, 1.0f }, rot);
            jogador->velocidade = (Vetor3){ frente.x * 16.5f, 12.5f * sinal, frente.z * 16.5f };
            jogador->no_chão    = false;
            jogador->a_saltar   = true;
            tocar_som(áudio, SOM_TRAMPOLIM);
            return;
        }

        if (plat->tipo == PLATAFORMA_PORTAL) {
            if (tentar_teletransportar_portal(jogador, plataformas, total_plataformas, índice_plat, áudio)) {
                jogador->no_chão = false;
                return;
            }
        }

        jogador->no_chão     = true;
        jogador->na_parede   = false;
        jogador->normal_chão = res.normal_mundo;

        if (plat->tipo == PLATAFORMA_FRÁGIL) {
            if (!plat->pisada) tocar_som(áudio, SOM_PLATAFORMA_FRÁGIL);
            plat->pisada = true;
        }
        if (plat->tipo == PLATAFORMA_GELO) {
            jogador->no_gelo = true;
        }

        aplicar_dinâmica_superfície(jogador, plat, res.normal_mundo, delta_tempo);
    } else if (!jogador->no_chão && valor_absoluto(res.normal_mundo.y) < 0.35f) {
        Vetor3 normal_horiz = vetor3_normalizar((Vetor3){ res.normal_mundo.x, 0.0f, res.normal_mundo.z });
        if (jogador->agarrado_borda) {
            jogador->normal_borda = normal_horiz;
            jogador->posição = vetor3_somar(jogador->posição, plat->velocidade);
        } else if (!jogador->gravidade_invertida && !tentar_agarrar_borda(jogador, plat, normal_horiz, powerup_ativo, áudio)) {
            jogador->na_parede     = true;
            jogador->a_planar      = false;
            jogador->pode_planar   = false;
            jogador->normal_parede = normal_horiz;
        }
    }
}

void resolver_colisões_jogador(
    Entidade* jogador,
    Entidade* plataformas,
    size_t total_plataformas,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    bool estava_agarrado = jogador->agarrado_borda;
    bool tocou_parede    = false;
    float sinal          = jogador->gravidade_invertida ? -1.0f : 1.0f;

    jogador->no_chão   = false;
    jogador->na_parede = false;
    jogador->no_gelo   = false;

    for (size_t i = 0; i < total_plataformas; i++) {
        if (plataformas[i].destruída || plataformas[i].tipo == PLATAFORMA_ÁGUA) continue;

        ResultadoColisão res = testar_colisão_obb_jogador(*jogador, plataformas[i]);
        if (res.colidiu) {
            aplicar_resposta_plataforma(
                jogador, plataformas, total_plataformas, i, res, powerup_ativo, áudio, delta_tempo
            );
            if (valor_absoluto(res.normal_mundo.y) < 0.35f) {
                tocou_parede = true;
            }
        }
    }

    if (estava_agarrado && !tocou_parede) {
        jogador->agarrado_borda = false;
    }

    if (!jogador->no_chão) {
        jogador->normal_chão = (Vetor3){ 0.0f, sinal, 0.0f };
    }
}

static void atualizar_salto(
    Entidade* jogador,
    const bool* estado_teclado,
    const Entidade* plataformas,
    size_t total_plataformas,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    constexpr float FORÇA_SALTO         = 12.0f;
    constexpr float FORÇA_SALTO_ALTURA  = 15.8f;
    constexpr float FORÇA_SALTO_LONGO_V = 9.4f;
    constexpr float FORÇA_SALTO_LONGO_H = 14.2f;
    constexpr float LIMIAR_VEL_LONGO    = 2.8f;
    constexpr float FORÇA_SALTO_DUPLO   = 10.5f;
    constexpr float IMPULSO_PAREDE_H    = 8.5f;
    constexpr float IMPULSO_PAREDE_V    = 11.5f;

    float sinal    = jogador->gravidade_invertida ? -1.0f : 1.0f;
    int max_saltos = saltos_aéreos_máximos(powerup_ativo);

    bool tecla_salto_premida =
        estado_teclado[SDL_SCANCODE_SPACE]  ||
        estado_teclado[SDL_SCANCODE_LSHIFT] ||
        estado_teclado[SDL_SCANCODE_RETURN] ||
        estado_teclado[SDL_SCANCODE_K];

    bool acabou_de_premir_salto = tecla_salto_premida && !jogador->salto_premido_antes;
    jogador->salto_premido_antes = tecla_salto_premida;

    atualizar_temporizadores_salto(jogador, acabou_de_premir_salto, delta_tempo);

    if (jogador->na_tirolesa) {
        if (acabou_de_premir_salto) {
            jogador->na_tirolesa           = false;
            jogador->tempo_largar_tirolesa = 0.35f;
            jogador->velocidade.y          = FORÇA_SALTO * 0.92f * sinal;
            jogador->a_saltar              = true;
            jogador->saltos_restantes      = max_saltos;
            tocar_som(áudio, SOM_SALTO);
        }
        return;
    }
    if (jogador->no_gancho) {
        if (acabou_de_premir_salto) {
            jogador->no_gancho           = false;
            jogador->tempo_largar_gancho = 0.25f;
            jogador->velocidade.y        = FORÇA_SALTO * 1.05f * sinal;
            jogador->a_saltar            = true;
            jogador->saltos_restantes    = max_saltos;
            tocar_som(áudio, SOM_SALTO_DUPLO);
        }
        return;
    }
    if (jogador->agarrado_borda) {
        if (acabou_de_premir_salto) {
            jogador->agarrado_borda     = false;
            jogador->tempo_largar_borda = 0.25f;
            jogador->velocidade.y       = FORÇA_SALTO * 0.95f * sinal;
            jogador->velocidade.x       = -jogador->normal_borda.x * 4.5f;
            jogador->velocidade.z       = -jogador->normal_borda.z * 4.5f;
            jogador->a_saltar           = true;
            jogador->saltos_restantes   = max_saltos;
            tocar_som(áudio, SOM_SALTO);
        }
        return;
    }

    bool pode_saltar_chão = jogador->no_chão || jogador->temporizador_coyote > 0.0f;

    if (jogador->temporizador_buffer_salto > 0.0f && pode_saltar_chão) {
        float força_v = FORÇA_SALTO;
        if (jogador->agachado) {
            float vel_h_quad = jogador->velocidade.x * jogador->velocidade.x +
                               jogador->velocidade.z * jogador->velocidade.z;
            float vel_h = raiz_quadrada(vel_h_quad);

            if (vel_h >= LIMIAR_VEL_LONGO) {
                float mult_pu = (powerup_ativo == POWERUP_VELOCIDADE) ? 1.25f : 1.0f;
                Vetor3 dir_h = { jogador->velocidade.x / vel_h, 0.0f, jogador->velocidade.z / vel_h };
                jogador->velocidade.x = dir_h.x * FORÇA_SALTO_LONGO_H * mult_pu;
                jogador->velocidade.z = dir_h.z * FORÇA_SALTO_LONGO_H * mult_pu;
                força_v = FORÇA_SALTO_LONGO_V;
                tocar_som(áudio, SOM_SALTO_LONGO);
            } else {
                float carga = limitar(jogador->tempo_agachado / 0.25f, 0.35f, 1.0f);
                força_v = FORÇA_SALTO + (FORÇA_SALTO_ALTURA - FORÇA_SALTO) * carga;
                tocar_som(áudio, SOM_TRAMPOLIM);
            }

            if (pode_levantar_jogador(jogador, plataformas, total_plataformas)) {
                float altura_orig = (jogador->altura_base > 0.05f) ? jogador->altura_base : 0.5f;
                jogador->posição.y += (altura_orig - jogador->tamanho.y) * sinal;
                jogador->tamanho.y = altura_orig;
                jogador->agachado = false;
            }
            jogador->tempo_agachado = 0.0f;
        } else {
            tocar_som(áudio, SOM_SALTO);
        }

        jogador->velocidade.y              = força_v * sinal;
        jogador->no_chão                   = false;
        jogador->a_saltar                  = true;
        jogador->a_planar                  = false;
        jogador->pode_planar               = false;
        jogador->saltos_restantes          = max_saltos;
        jogador->temporizador_coyote       = 0.0f;
        jogador->temporizador_buffer_salto = 0.0f;
    } else if (jogador->temporizador_buffer_salto > 0.0f && jogador->na_parede && jogador->tempo_salto_parede <= 0.0f) {
        jogador->velocidade.x              = jogador->normal_parede.x * IMPULSO_PAREDE_H;
        jogador->velocidade.y              = IMPULSO_PAREDE_V * sinal;
        jogador->velocidade.z              = jogador->normal_parede.z * IMPULSO_PAREDE_H;
        jogador->na_parede                 = false;
        jogador->a_saltar                  = true;
        jogador->a_planar                  = false;
        jogador->pode_planar               = false;
        jogador->tempo_salto_parede        = 0.18f;
        jogador->temporizador_buffer_salto = 0.0f;
        tocar_som(áudio, SOM_SALTO_PAREDE);
    } else if (acabou_de_premir_salto && !pode_saltar_chão && jogador->saltos_restantes > 0) {
        jogador->velocidade.y              = FORÇA_SALTO_DUPLO * sinal;
        jogador->a_saltar                  = true;
        jogador->a_planar                  = false;
        jogador->pode_planar               = false;
        jogador->saltos_restantes--;
        jogador->temporizador_buffer_salto = 0.0f;
        tocar_som(áudio, SOM_SALTO_DUPLO);
    } else if (!tecla_salto_premida && jogador->a_saltar && (jogador->velocidade.y * sinal) > 0.0f) {
        jogador->velocidade.y *= 0.5f;
        jogador->a_saltar = false;
    }

    if (jogador->no_chão || jogador->na_parede || jogador->saltos_restantes > 0) {
        jogador->pode_planar = false;
    } else if (!tecla_salto_premida) {
        jogador->pode_planar = true;
    }

    jogador->a_planar =
        tecla_salto_premida &&
        jogador->pode_planar &&
        !jogador->no_chão &&
        !jogador->na_parede &&
        jogador->saltos_restantes == 0 &&
        (jogador->velocidade.y * sinal) < 0.0f;
}

void atualizar_física(
    Entidade* jogador,
    const bool* estado_teclado,
    const Entidade* plataformas,
    size_t total_plataformas,
    float guinada_câmara,
    TipoPowerUp powerup_ativo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    atualizar_agachamento(jogador, estado_teclado, plataformas, total_plataformas, áudio, delta_tempo);
    atualizar_movimento_horizontal(jogador, estado_teclado, guinada_câmara, powerup_ativo, áudio, delta_tempo);
    atualizar_salto(jogador, estado_teclado, plataformas, total_plataformas, powerup_ativo, áudio, delta_tempo);
    aplicar_gravidade_e_integrar(jogador, powerup_ativo, delta_tempo);
}

static Vetor3 transformar_ponto_plataforma(const EstadoJogo* jogo, int índice_pai, Vetor3 ponto_mundo_inicial) {
    if (índice_pai <= 0 || (size_t)índice_pai > jogo->total_plataformas) {
        return ponto_mundo_inicial;
    }

    const Entidade* plat = &jogo->plataformas[índice_pai - 1];
    Vetor3 relativo = vetor3_subtrair(ponto_mundo_inicial, plat->posição_base);
    Matriz4 rot = obter_matriz_rotação(plat->rotação);
    return vetor3_somar(plat->posição, rodar_local_para_mundo(relativo, rot));
}

static uint32_t obter_cor_powerup(TipoPowerUp tipo) {
    switch (tipo) {
        case POWERUP_SALTO_TRIPLO:    return 0x00F5D4FF;
        case POWERUP_INVENCIBILIDADE: return 0xFFD166FF;
        case POWERUP_VELOCIDADE:      return 0xFF006EFF;
        case POWERUP_ÍMAN:            return 0x06D6A0FF;
        case POWERUP_BAIXA_GRAVIDADE: return 0x4CC9F0FF;
        case POWERUP_CONGELAR_TEMPO:  return 0xCAF0F8FF;
        default:                      return 0xFFFFFFFF;
    }
}

static void atualizar_powerups(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    constexpr float TEMPO_REGENERAR = 10.0f;
    constexpr Vetor3 TAMANHO_ITEM   = { 0.36f, 0.36f, 0.36f };

    if (jogo->tempo_powerup_restante > 0.0f) {
        jogo->tempo_powerup_restante -= delta_tempo;
        if (jogo->tempo_powerup_restante <= 0.0f) {
            jogo->tempo_powerup_restante = 0.0f;
            jogo->duração_powerup_total  = 0.0f;
            jogo->powerup_ativo          = POWERUP_NENHUM;
        } else if (matemática_seno(jogo->tempo_decorrido * 24.0f) > 0.6f) {
            uint32_t cor_aura = obter_cor_powerup(jogo->powerup_ativo);
            emitir_partículas(jogo, jogo->jogador.posição, (Vetor3){ 0.0f, 1.2f, 0.0f }, 1, cor_aura);
        }
    }

    for (size_t i = 0; i < jogo->total_powerups; i++) {
        PowerUp* pu = &jogo->powerups[i];
        if (pu->coletado) {
            pu->tempo_regeneração -= delta_tempo;
            if (pu->tempo_regeneração <= 0.0f) {
                pu->coletado = false;
            }
            continue;
        }

        Vetor3 centro = transformar_ponto_plataforma(jogo, pu->índice_plataforma_pai, pu->posição_base);
        pu->rotação.y = matemática_normalizar_ângulo(pu->rotação.y + 3.2f * delta_tempo);
        pu->rotação.z = matemática_seno(jogo->tempo_decorrido * 2.5f + (float)i) * 0.25f;
        pu->posição   = centro;
        pu->posição.y += 0.20f * matemática_seno(jogo->tempo_decorrido * 3.8f + (float)i);

        Entidade hitbox = { .posição = pu->posição, .tamanho = TAMANHO_ITEM };
        if (verificar_colisão_aabb(jogo->jogador, hitbox)) {
            pu->coletado          = true;
            pu->tempo_regeneração = TEMPO_REGENERAR;
            jogo->powerup_ativo          = pu->tipo;
            jogo->duração_powerup_total  = (pu->duração_efeito > 0.5f) ? pu->duração_efeito : 8.0f;
            jogo->tempo_powerup_restante = jogo->duração_powerup_total;

            if (pu->tipo == POWERUP_SALTO_TRIPLO) {
                jogo->jogador.saltos_restantes = 2;
            }

            uint32_t cor = obter_cor_powerup(pu->tipo);
            emitir_partículas(jogo, pu->posição, (Vetor3){ 0.0f, 3.0f, 0.0f }, 16, cor);
            tocar_som(áudio, SOM_POWERUP);
        }
    }
}

static void renderizar_powerups(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_powerups; i++) {
        const PowerUp* pu = &jogo->powerups[i];
        if (pu->coletado) continue;

        uint32_t cor = obter_cor_powerup(pu->tipo);
        Entidade núcleo = {
            .posição = pu->posição,
            .tamanho = { 0.30f, 0.30f, 0.30f },
            .rotação = pu->rotação,
            .cor     = cor
        };

        desenhar_sombra_projetada(tela, núcleo, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
        desenhar_prisma(tela, núcleo, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        Entidade anel = {
            .posição = pu->posição,
            .tamanho = { 0.42f, 0.06f, 0.42f },
            .rotação = { 0.35f, -pu->rotação.y * 1.5f, 0.0f },
            .cor     = 0xF1FAEEFF
        };
        desenhar_caixa(tela, anel, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void atualizar_colecionáveis(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    constexpr Vetor3 TAMANHO_ITEM   = { 0.28f, 0.28f, 0.28f };
    constexpr float RAIO_ÍMAN       = 6.5f;
    constexpr float VELOCIDADE_ÍMAN = 14.0f;

    for (size_t i = 0; i < jogo->total_colecionáveis; i++) {
        Colecionável* item = &jogo->colecionáveis[i];
        if (item->coletado) continue;

        if (jogo->powerup_ativo == POWERUP_ÍMAN) {
            Vetor3 para_jogador = vetor3_subtrair(jogo->jogador.posição, item->posição);
            float dist_quad = vetor3_produto_interno(para_jogador, para_jogador);
            if (dist_quad <= RAIO_ÍMAN * RAIO_ÍMAN && dist_quad > 1e-4f) {
                Vetor3 dir = vetor3_normalizar(para_jogador);
                item->posição_base = vetor3_somar(item->posição_base, vetor3_escalar(dir, VELOCIDADE_ÍMAN * delta_tempo));
                item->índice_plataforma_pai = 0;
            }
        }

        Vetor3 centro_atual = transformar_ponto_plataforma(jogo, item->índice_plataforma_pai, item->posição_base);
        item->rotação.y = matemática_normalizar_ângulo(item->rotação.y + 2.8f * delta_tempo);
        item->rotação.x = 0.45f;
        item->posição   = centro_atual;
        item->posição.y += 0.18f * matemática_seno(jogo->tempo_decorrido * 3.5f + item->fase_flutuação);

        Entidade hitbox_item = {
            .posição = item->posição,
            .tamanho = TAMANHO_ITEM
        };

        if (verificar_colisão_aabb(jogo->jogador, hitbox_item)) {
            item->coletado = true;
            jogo->pontuação += item->valor_pontos;
            jogo->total_coletados++;
            emitir_partículas(jogo, item->posição, (Vetor3){ 0.0f, 2.2f, 0.0f }, 10, 0x06D6A0FF);
            tocar_som(áudio, SOM_COLECIONÁVEL);
        }
    }
}

static void renderizar_colecionáveis(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_colecionáveis; i++) {
        const Colecionável* item = &jogo->colecionáveis[i];
        if (item->coletado) continue;

        uint32_t cor = (item->valor_pontos >= 200) ? 0xFF9F1CFF : 0x06D6A0FF;
        Entidade cristal = {
            .posição = item->posição,
            .tamanho = { 0.26f, 0.36f, 0.26f },
            .rotação = { 0.0f, item->rotação.y, 0.0f },
            .cor     = cor
        };

        desenhar_sombra_projetada(tela, cristal, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
        desenhar_octaedro(tela, cristal, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void desenhar_retângulo_2d(Tela* tela, int x, int y, int largura, int altura, uint32_t cor) {
    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = (x + largura > tela->largura) ? tela->largura : (x + largura);
    int y1 = (y + altura > tela->altura) ? tela->altura : (y + altura);

    for (int py = y0; py < y1; py++) {
        uint32_t* linha = tela->píxeis + (size_t)py * (size_t)tela->largura;
        for (int px = x0; px < x1; px++) {
            linha[px] = cor;
        }
    }
}

static void desenhar_dígito_2d(Tela* tela, int dígito, int x, int y, int escala, uint32_t cor) {
    static constexpr uint8_t FONTE_5X3[10][5] = {
        { 0b111, 0b101, 0b101, 0b101, 0b111 }, // 0
        { 0b010, 0b110, 0b010, 0b010, 0b111 }, // 1
        { 0b111, 0b001, 0b111, 0b100, 0b111 }, // 2
        { 0b111, 0b001, 0b111, 0b001, 0b111 }, // 3
        { 0b101, 0b101, 0b111, 0b001, 0b001 }, // 4
        { 0b111, 0b100, 0b111, 0b001, 0b111 }, // 5
        { 0b111, 0b100, 0b111, 0b101, 0b111 }, // 6
        { 0b111, 0b001, 0b001, 0b001, 0b001 }, // 7
        { 0b111, 0b101, 0b111, 0b101, 0b111 }, // 8
        { 0b111, 0b101, 0b111, 0b001, 0b111 }  // 9
    };

    if (dígito < 0 || dígito > 9) return;

    for (int linha = 0; linha < 5; linha++) {
        for (int col = 0; col < 3; col++) {
            if (FONTE_5X3[dígito][linha] & (1u << (2 - col))) {
                desenhar_retângulo_2d(tela, x + col * escala, y + linha * escala, escala, escala, cor);
            }
        }
    }
}

static void desenhar_número_2d(Tela* tela, int número, int x, int y, int escala, uint32_t cor) {
    if (número < 0) número = 0;

    int dígitos[10];
    int total = 0;

    do {
        dígitos[total++] = número % 10;
        número /= 10;
    } while (número > 0 && total < 10);

    int cursor_x = x;
    for (int i = total - 1; i >= 0; i--) {
        desenhar_dígito_2d(tela, dígitos[i], cursor_x, y, escala, cor);
        cursor_x += 4 * escala;
    }
}

static void desenhar_dois_dígitos_2d(Tela* tela, int valor, int x, int y, int escala, uint32_t cor) {
    int v = (valor < 0) ? 0 : (valor > 99 ? 99 : valor);
    desenhar_dígito_2d(tela, v / 10, x, y, escala, cor);
    desenhar_dígito_2d(tela, v % 10, x + 4 * escala, y, escala, cor);
}

static bool redimensionar_tela(
    Tela* tela,
    SDL_Renderer* renderizador,
    SDL_Texture** textura,
    EstadoJogo* jogo,
    int nova_largura,
    int nova_altura
) {
    if (nova_largura <= 0 || nova_altura <= 0) {
        return true;
    }
    if (tela->largura == nova_largura && tela->altura == nova_altura && *textura != NULL) {
        return true;
    }

    size_t total_píxeis = (size_t)nova_largura * (size_t)nova_altura;
    uint32_t* novos_píxeis    = realloc(tela->píxeis, total_píxeis * sizeof(uint32_t));
    float* nova_profundidade  = realloc(tela->profundidade, total_píxeis * sizeof(float));
    uint32_t* nova_linha_pós  = realloc(tela->linha_pós, (size_t)nova_largura * sizeof(uint32_t));

    if (!novos_píxeis || !nova_profundidade || !nova_linha_pós) {
        if (novos_píxeis)      tela->píxeis       = novos_píxeis;
        if (nova_profundidade) tela->profundidade = nova_profundidade;
        if (nova_linha_pós)    tela->linha_pós    = nova_linha_pós;
        return false;
    }

    SDL_Texture* nova_textura = SDL_CreateTexture(
        renderizador,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        nova_largura,
        nova_altura
    );
    if (!nova_textura) {
        tela->píxeis       = novos_píxeis;
        tela->profundidade = nova_profundidade;
        tela->linha_pós    = nova_linha_pós;
        return false;
    }

    if (*textura) {
        SDL_DestroyTexture(*textura);
    }

    *textura           = nova_textura;
    tela->píxeis       = novos_píxeis;
    tela->profundidade = nova_profundidade;
    tela->linha_pós    = nova_linha_pós;
    tela->largura      = nova_largura;
    tela->altura       = nova_altura;

    jogo->projeção = matriz4_projeção_perspetiva(
        jogo->câmara.campo_visão,
        (float)nova_largura / (float)nova_altura,
        jogo->câmara.plano_próximo,
        jogo->câmara.plano_distante
    );

    return true;
}

static void renderizar_hud(Tela* tela, const EstadoJogo* jogo) {
    // Painel esquerdo: vidas, colecionáveis, pontuação e chaves
    desenhar_retângulo_2d(tela, 16, 16, 206, 76, 0x1D3557FF);
    desenhar_retângulo_2d(tela, 18, 18, 202, 72, 0x0B132BFF);

    for (int v = 0; v < VIDAS_INICIAIS; v++) {
        uint32_t cor_vida = (v < jogo->vidas) ? 0xE63946FF : 0x3A506BFF;
        desenhar_retângulo_2d(tela, 28 + v * 22, 25, 16, 14, cor_vida);
    }

    for (size_t i = 0; i < jogo->total_colecionáveis; i++) {
        uint32_t cor_slot = jogo->colecionáveis[i].coletado ? 0x06D6A0FF : 0x3A506BFF;
        desenhar_retângulo_2d(tela, 28 + (int)i * 22, 46, 16, 8, cor_slot);
    }

    desenhar_número_2d(tela, jogo->pontuação, 28, 62, 3, 0xFFD166FF);

    for (size_t i = 0; i < jogo->total_chaves; i++) {
        uint32_t cor_chave = jogo->chaves[i].coletada ? jogo->chaves[i].cor : 0x3A506BFF;
        desenhar_retângulo_2d(tela, 156 + (int)i * 22, 62, 14, 14, cor_chave);
    }

    // Painel central superior: cronómetro do nível (MM:SS)
    int segundos_totais = (int)jogo->tempo_nível;
    int minutos  = segundos_totais / 60;
    int segundos = segundos_totais % 60;
    int x_crono  = (tela->largura - 116) / 2;

    desenhar_retângulo_2d(tela, x_crono, 16, 116, 36, 0x1D3557FF);
    desenhar_retângulo_2d(tela, x_crono + 2, 18, 112, 32, 0x0B132BFF);
    desenhar_dois_dígitos_2d(tela, minutos, x_crono + 14, 26, 3, 0xF1FAEEFF);
    desenhar_retângulo_2d(tela, x_crono + 56, 29, 3, 3, 0xFFD166FF);
    desenhar_retângulo_2d(tela, x_crono + 56, 36, 3, 3, 0xFFD166FF);
    desenhar_dois_dígitos_2d(tela, segundos, x_crono + 66, 26, 3, 0xF1FAEEFF);

    if (jogo->powerup_ativo != POWERUP_NENHUM && jogo->duração_powerup_total > 0.0f) {
        float proporção = limitar(jogo->tempo_powerup_restante / jogo->duração_powerup_total, 0.0f, 1.0f);
        int largura_barra = (int)(112.0f * proporção);
        uint32_t cor_pu = obter_cor_powerup(jogo->powerup_ativo);

        desenhar_retângulo_2d(tela, x_crono, 56, 116, 12, 0x1D3557FF);
        desenhar_retângulo_2d(tela, x_crono + 2, 58, 112, 8, 0x0B132BFF);
        if (largura_barra > 0) {
            desenhar_retângulo_2d(tela, x_crono + 2, 58, largura_barra, 8, cor_pu);
        }
    }
    if (jogo->jogador.na_água || jogo->jogador.oxigénio < 11.9f) {
        float prop_o2 = limitar(jogo->jogador.oxigénio / 12.0f, 0.0f, 1.0f);
        int larg_o2 = (int)(112.0f * prop_o2);
        uint32_t cor_o2 = (prop_o2 < 0.28f && matemática_seno(jogo->tempo_decorrido * 24.0f) > 0.0f)
            ? 0xE63946FF : 0x48CAE4FF;

        desenhar_retângulo_2d(tela, x_crono, 72, 116, 12, 0x1D3557FF);
        desenhar_retângulo_2d(tela, x_crono + 2, 74, 112, 8, 0x0B132BFF);
        if (larg_o2 > 0) {
            desenhar_retângulo_2d(tela, x_crono + 2, 74, larg_o2, 8, cor_o2);
        }
    }

    // Painel direito: indicador de nível atual
    int x_painel = tela->largura - 88;
    desenhar_retângulo_2d(tela, x_painel, 16, 72, 36, 0x1D3557FF);
    desenhar_retângulo_2d(tela, x_painel + 2, 18, 68, 32, 0x0B132BFF);
    desenhar_retângulo_2d(tela, x_painel + 12, 26, 12, 16, 0xFFD166FF);
    desenhar_número_2d(tela, (int)jogo->nível_atual + 1, x_painel + 34, 26, 3, 0xF1FAEEFF);
}

static constexpr DefiniçãoNível NÍVEL_1 = {
    .posição_inicial  = { 0.0f, 1.5f, 0.0f },
    .posição_objetivo = { 0.0f, 5.2f, 44.0f },
    .cor_céu          = 0x7EC8E3FF,
    .total_plataformas = 5,
    .plataformas = {
        { .posição = { 0.0f, 0.0f,  4.0f }, .tamanho = { 4.5f, 0.5f, 6.0f }, .cor = 0x52B788FF, .tipo = PLATAFORMA_NORMAL   },
        { .posição = { 0.0f, 0.5f, 14.0f }, .tamanho = { 3.8f, 0.5f, 3.8f }, .cor = 0x74C69DFF, .tipo = PLATAFORMA_NORMAL   },
        { .posição = { 0.0f, 0.8f, 22.0f }, .tamanho = { 2.5f, 0.4f, 2.5f }, .cor = 0xF77F00FF, .tipo = PLATAFORMA_ELÁSTICA },
        { .posição = { 0.0f, 3.5f, 30.0f }, .tamanho = { 4.0f, 0.5f, 4.0f }, .cor = 0x457B9DFF, .tipo = PLATAFORMA_NORMAL   },
        { .posição = { 0.0f, 4.0f, 43.0f }, .tamanho = { 4.5f, 0.5f, 4.5f }, .cor = 0x52B788FF, .tipo = PLATAFORMA_NORMAL   }
    },
    .total_inimigos = 1,
    .inimigos = {
        { .tipo = INIMIGO_PATRULHA, .ponto_inicial = { -2.5f, 4.5f, 30.0f }, .ponto_final = { 2.5f, 4.5f, 30.0f }, .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 1.6f, .direção = 1 }
    },
    .total_colecionáveis = 4,
    .colecionáveis = {
        { .posição_base = { 0.0f, 1.3f,  8.0f }, .valor_pontos = 100, .fase_flutuação = 0.0f },
        { .posição_base = { 0.0f, 1.8f, 14.0f }, .valor_pontos = 100, .fase_flutuação = 1.0f },
        { .posição_base = { 0.0f, 4.2f, 22.0f }, .valor_pontos = 200, .fase_flutuação = 2.0f },
        { .posição_base = { 0.0f, 6.2f, 36.5f }, .valor_pontos = 300, .fase_flutuação = 3.0f }
    },
    .total_ganchos = 1,
    .ganchos = {
        { .posição = { 0.0f, 8.5f, 36.5f }, .alcance = 11.5f, .cor = 0x00F5D4FF }
    }
};

static constexpr DefiniçãoNível NÍVEL_2 = {
    .posição_inicial  = { 0.0f,  2.0f,  0.0f },
    .posição_objetivo = { 0.0f, 19.5f, 64.5f },
    .cor_céu          = 0x240046FF, // Crepúsculo púrpura profundo
    .total_plataformas = 17,
    .plataformas = {
        // Início e ponte giratória
        { .posição = {   0.0f,  0.0f,  0.0f }, .tamanho = { 3.5f, 0.5f, 3.5f  }, .cor = 0x3C096CFF },
        { .posição = {   0.0f,  0.5f,  7.5f }, .tamanho = { 4.2f, 0.4f, 1.3f  }, .velocidade_angular = { 0.0f, 1.45f, 0.0f }, .cor = 0x7B2CBFFF },
        
        // Torre central (Checkpoint 1) e corredor de salto na parede (Esquerda)
        { .posição = {   0.0f,  1.2f, 15.5f }, .tamanho = { 3.8f, 0.5f, 3.8f  }, .cor = 0x5A189AFF },
        { .posição = {  -6.2f,  4.5f, 15.5f }, .tamanho = { 0.5f, 3.6f, 2.2f  }, .cor = 0x457B9DFF },
        { .posição = { -10.8f,  6.2f, 15.5f }, .tamanho = { 0.5f, 3.6f, 2.2f  }, .cor = 0x457B9DFF },
        { .posição = { -15.0f,  8.5f, 15.5f }, .tamanho = { 2.2f, 0.5f, 2.2f  }, .cor = 0x355070FF }, // Ilha Chave 1

        // Secção de gelo e salto para a Ilha Chave 2 (Direita)
        { .tipo = PLATAFORMA_GELO,        .posição      = {  6.8f,  1.5f, 15.5f }, .tamanho = { 3.2f, 0.4f, 2.2f  }, .cor = 0xA8DADCFF },
        { .tipo = PLATAFORMA_ELÁSTICA,    .posição      = { 12.2f,  1.5f, 15.5f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0xF77F00FF },
        { .posição = {  16.5f,  7.5f, 15.5f }, .tamanho = { 2.2f, 0.5f, 2.2f  }, .cor = 0x355070FF }, // Ilha Chave 2

        // Travessia central cíclica e Checkpoint 2
        { .tipo = PLATAFORMA_CÍCLICA,     .posição_base = {  0.0f,  2.5f, 23.0f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0x9B5DE5FF, .duração_visível = 2.0f, .duração_oculta = 1.4f, .desfasamento_ciclo = 0.0f },
        { .tipo = PLATAFORMA_CÍCLICA,     .posição_base = {  0.0f,  3.8f, 29.0f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0x9B5DE5FF, .duração_visível = 2.0f, .duração_oculta = 1.4f, .desfasamento_ciclo = 1.7f },
        { .posição = {   0.0f,  5.0f, 36.5f }, .tamanho = { 4.2f, 0.5f, 4.2f  }, .cor = 0x5A189AFF }, // Checkpoint 2

        // Subida final: interruptor + ventoinha + plataformas frágeis
        { .tipo = PLATAFORMA_INTERRUPTOR, .posição_base = {  0.0f,  6.5f, 43.5f }, .tamanho = { 2.0f, 0.4f, 2.0f  }, .cor = 0x00F5D4FF, .canal_interruptor = 1, .destruída = true },
        { .tipo = PLATAFORMA_FRÁGIL,      .posição_base = {  0.0f, 12.5f, 51.5f }, .tamanho = { 2.0f, 0.4f, 2.0f  }, .cor = 0xBC6C25FF },
        
        // Plataforma da meta e fechaduras duplas
        { .posição = {   0.0f, 18.0f, 61.5f }, .tamanho = { 4.2f, 0.5f, 5.2f  }, .cor = 0x3C096CFF },
        { .tipo = PLATAFORMA_FECHADURA,   .posição      = {  0.0f, 20.0f, 59.0f }, .tamanho = { 4.0f, 1.6f, 0.35f }, .cor = 0xFFD166FF, .canal_fechadura = 1 },
        { .tipo = PLATAFORMA_FECHADURA,   .posição      = {  0.0f, 20.0f, 61.2f }, .tamanho = { 4.0f, 1.6f, 0.35f }, .cor = 0x00F5D4FF, .canal_fechadura = 2 }
    },
    .total_chaves = 2,
    .chaves = {
        { .posição_base = { -15.0f,  9.9f, 15.5f }, .canal_fechadura = 1, .cor = 0xFFD166FF },
        { .posição_base = {  16.5f,  8.9f, 15.5f }, .canal_fechadura = 2, .cor = 0x00F5D4FF }
    },
    .total_colecionáveis = 6,
    .colecionáveis = {
        { .posição_base = {   0.0f,  1.8f,  7.5f }, .valor_pontos = 250, .fase_flutuação = 0.0f },
        { .posição_base = { -15.0f, 11.2f, 15.5f }, .valor_pontos = 450, .fase_flutuação = 1.0f },
        { .posição_base = {  16.5f, 10.2f, 15.5f }, .valor_pontos = 450, .fase_flutuação = 2.0f },
        { .posição_base = {   0.0f,  5.2f, 29.0f }, .valor_pontos = 350, .fase_flutuação = 3.0f },
        { .posição_base = {   0.0f, 14.0f, 51.5f }, .valor_pontos = 500, .fase_flutuação = 4.0f },
        { .posição_base = {   0.0f, 19.3f, 62.5f }, .valor_pontos = 800, .fase_flutuação = 5.0f }
    },
    .total_inimigos = 5,
    .inimigos = {
        { .tipo = INIMIGO_TORRETA,     .ponto_inicial = {  0.0f,  2.25f, 15.5f }, .tamanho = { 0.55f, 0.55f, 0.55f }, .raio_deteção = 13.0f, .intervalo_disparo = 1.9f },
        { .tipo = INIMIGO_ESCUDO,      .ponto_inicial = { -2.8f,  5.95f, 35.5f }, .ponto_final = { 2.8f, 5.95f, 35.5f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.7f, .direção = 1 },
        { .tipo = INIMIGO_PERSEGUIDOR, .ponto_inicial = {  0.0f,  5.95f, 37.8f }, .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 3.6f, .raio_deteção = 6.5f },
        { .tipo = INIMIGO_SALTADOR,    .ponto_inicial = { -2.6f, 18.95f, 60.5f }, .ponto_final = { 2.6f, 18.95f, 60.5f }, .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 1.4f, .altura_salto = 1.8f, .direção = 1 },
        { .tipo = INIMIGO_BLINDADO,    .ponto_inicial = { -2.8f, 18.95f, 63.2f }, .ponto_final = { 2.8f, 18.95f, 63.2f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.7f, .direção = -1 }
    },
    .total_ventoinhas = 2,
    .ventoinhas = {
        { .posição = { 0.0f,  7.05f, 43.5f }, .tamanho_base = { 1.5f, 0.25f, 1.5f }, .altura_corrente = 6.2f, .força_ascendente = 50.0f },
        { .posição = { 0.0f, 13.05f, 54.5f }, .tamanho_base = { 1.5f, 0.25f, 1.5f }, .altura_corrente = 6.0f, .força_ascendente = 50.0f }
    },
    .total_interruptores = 1,
    .interruptores = {
        { .posição = { 2.8f, 5.65f, 38.8f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 9.0f }
    },
    .total_canhões = 2,
    .canhões = {
        { .posição = {  5.2f,  4.8f, 26.0f }, .direção_disparo = { -1.0f, 0.0f, 0.0f }, .intervalo_disparo = 1.9f, .velocidade_projétil = 8.5f, .duração_projétil = 1.5f },
        { .posição = { -5.2f, 13.2f, 51.5f }, .direção_disparo = {  1.0f, 0.0f, 0.0f }, .intervalo_disparo = 2.0f, .desfasamento_inicial = 1.0f, .velocidade_projétil = 8.4f, .duração_projétil = 1.5f }
    },
    .total_pontos_controlo = 2,
    .pontos_controlo = {
        { .posição = { -2.4f, 1.82f, 14.0f }, .posição_renascimento = { -1.2f, 3.2f, 15.0f } },
        { .posição = { -2.8f, 5.62f, 34.8f }, .posição_renascimento = { -1.5f, 7.0f, 36.0f } }
    },
    .total_tirolesas = 2,
    .tirolesas = {
        // Regresso rápido das ilhas das chaves para a torre central
        { .ponto_inicial = { -13.5f, 10.6f, 15.5f }, .ponto_final = { -2.5f, 3.4f, 15.5f }, .velocidade = 11.0f, .cor = 0xFFD166FF },
        { .ponto_inicial = {  15.0f,  9.6f, 15.5f }, .ponto_final = {  2.5f, 3.4f, 15.5f }, .velocidade = 11.0f, .cor = 0x00F5D4FF }
    },
    .total_powerups = 2,
    .powerups = {
        { .tipo = POWERUP_SALTO_TRIPLO,    .posição_base = { 0.0f,  6.2f, 36.5f }, .duração_efeito = 10.0f },
        { .tipo = POWERUP_INVENCIBILIDADE, .posição_base = { 0.0f, 19.2f, 61.5f }, .duração_efeito =  8.0f }
    },
};

static constexpr DefiniçãoNível NÍVEL_3 = {
    .posição_inicial  = { 0.0f,  2.0f,  0.0f },
    .posição_objetivo = { 0.0f, 16.5f, 70.5f },
    .cor_céu          = 0x0B132BFF, // Céu noturno estrelado
    .total_plataformas = 16,
    .plataformas = {
        // Zona inicial e rampa de gelo
        { .posição = {   0.0f,  0.0f,  0.0f }, .tamanho = { 3.5f, 0.5f, 3.5f  }, .cor = 0x1D3557FF },
        { .tipo = PLATAFORMA_GELO,        .posição      = {   0.0f, -0.8f,  7.5f }, .tamanho = { 2.4f, 0.4f, 4.5f  }, .rotação = { 0.18f, 0.0f, 0.0f }, .cor = 0xA8DADCFF },
        { .tipo = PLATAFORMA_ELÁSTICA,    .posição      = {   0.0f, -1.6f, 14.5f }, .tamanho = { 2.0f, 0.5f, 2.0f  }, .cor = 0xF77F00FF },
        
        // Torre central e tirolesas laterais
        { .posição = {   0.0f,  4.5f, 22.0f }, .tamanho = { 3.6f, 0.5f, 3.6f  }, .cor = 0x2A9D8FFF },
        { .posição = { -11.5f,  2.5f, 31.0f }, .tamanho = { 2.4f, 0.5f, 2.4f  }, .cor = 0x355070FF }, // Ilha Chave 1 (Esquerda)
        { .posição = {  11.5f,  2.5f, 31.0f }, .tamanho = { 2.4f, 0.5f, 2.4f  }, .cor = 0x355070FF }, // Ilha Chave 2 (Direita)
        
        // Ponte central com plataformas cíclicas e móveis
        { .tipo = PLATAFORMA_CÍCLICA,     .posição_base = {   0.0f,  5.0f, 29.0f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0x9B5DE5FF, .duração_visível = 2.2f, .duração_oculta = 1.4f, .desfasamento_ciclo = 0.0f },
        { .tipo = PLATAFORMA_CÍCLICA,     .posição_base = {   0.0f,  5.8f, 35.0f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0x9B5DE5FF, .duração_visível = 2.2f, .duração_oculta = 1.4f, .desfasamento_ciclo = 1.8f },
        { .posição = {   0.0f,  6.5f, 42.0f }, .tamanho = { 4.2f, 0.5f, 4.2f  }, .cor = 0x1D3557FF }, // Segundo checkpoint
        
        // Subida final com interruptor e plataformas frágeis
        { .tipo = PLATAFORMA_INTERRUPTOR, .posição_base = {   0.0f,  7.8f, 48.5f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0x00F5D4FF, .canal_interruptor = 1, .destruída = true },
        { .tipo = PLATAFORMA_FRÁGIL,      .posição_base = {   0.0f,  9.2f, 54.0f }, .tamanho = { 1.8f, 0.4f, 1.8f  }, .cor = 0xBC6C25FF },
        { .posição_base = {   0.0f, 11.2f, 59.5f }, .amplitude = { 3.2f, 0.0f, 0.0f }, .frequência = 1.5f, .tamanho = { 2.2f, 0.4f, 2.2f }, .cor = 0x457B9DFF },
        
        // Plataforma da meta e fechaduras
        { .posição = {   0.0f, 15.0f, 68.0f }, .tamanho = { 4.0f, 0.5f, 5.0f  }, .cor = 0x264653FF },
        { .tipo = PLATAFORMA_FECHADURA,   .posição      = {   0.0f, 17.0f, 65.0f }, .tamanho = { 3.8f, 1.6f, 0.35f }, .cor = 0xFFD166FF, .canal_fechadura = 1 },
        { .tipo = PLATAFORMA_FECHADURA,   .posição      = {   0.0f, 17.0f, 67.5f }, .tamanho = { 3.8f, 1.6f, 0.35f }, .cor = 0x00F5D4FF, .canal_fechadura = 2 },
        { .posição = {   0.0f, 11.5f, 62.5f }, .tamanho = { 1.4f, 0.25f, 1.4f }, .cor = 0x2B2D42FF } // Base da ventoinha final
    },
    .total_chaves = 2,
    .chaves = {
        { .posição_base = { -11.5f,  4.0f, 31.0f }, .canal_fechadura = 1, .cor = 0xFFD166FF },
        { .posição_base = {  11.5f,  4.0f, 31.0f }, .canal_fechadura = 2, .cor = 0x00F5D4FF }
    },
    .total_colecionáveis = 6,
    .colecionáveis = {
        { .posição_base = {   0.0f,  0.6f,  7.5f }, .valor_pontos = 200, .fase_flutuação = 0.0f },
        { .posição_base = { -11.5f,  5.2f, 31.0f }, .valor_pontos = 400, .fase_flutuação = 1.0f },
        { .posição_base = {  11.5f,  5.2f, 31.0f }, .valor_pontos = 400, .fase_flutuação = 2.0f },
        { .posição_base = {   0.0f,  7.2f, 35.0f }, .valor_pontos = 300, .fase_flutuação = 3.0f },
        { .posição_base = {   0.0f, 12.6f, 59.5f }, .valor_pontos = 450, .fase_flutuação = 4.0f },
        { .posição_base = {   0.0f, 16.3f, 66.2f }, .valor_pontos = 750, .fase_flutuação = 5.0f }
    },
    .total_inimigos = 4,
    .inimigos = {
        { .tipo = INIMIGO_TORRETA,     .ponto_inicial = {   0.0f,  5.55f, 22.0f }, .tamanho = { 0.55f, 0.55f, 0.55f }, .raio_deteção = 12.0f, .intervalo_disparo = 2.0f },
        { .tipo = INIMIGO_ESCUDO,      .ponto_inicial = {  -2.8f,  7.45f, 42.0f }, .ponto_final = { 2.8f, 7.45f, 42.0f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.6f, .direção = 1 },
        { .tipo = INIMIGO_PERSEGUIDOR, .ponto_inicial = {   0.0f,  7.45f, 43.5f }, .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 3.5f, .raio_deteção = 6.5f },
        { .tipo = INIMIGO_BLINDADO,    .ponto_inicial = {  -2.8f, 15.95f, 69.2f }, .ponto_final = { 2.8f, 15.95f, 69.2f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.6f, .direção = -1 }
    },
    .total_ventoinhas = 1,
    .ventoinhas = {
        { .posição = { 0.0f, 11.75f, 62.5f }, .tamanho_base = { 1.4f, 0.25f, 1.4f }, .altura_corrente = 5.5f, .força_ascendente = 48.0f }
    },
    .total_interruptores = 1,
    .interruptores = {
        { .posição = { 2.6f, 7.15f, 44.5f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 8.5f }
    },
    .total_canhões = 2,
    .canhões = {
        { .posição = {  5.5f, 6.2f, 32.0f }, .direção_disparo = { -1.0f, 0.0f, 0.0f }, .intervalo_disparo = 2.0f, .velocidade_projétil = 8.2f, .duração_projétil = 1.5f },
        { .posição = { -5.5f, 9.8f, 54.0f }, .direção_disparo = {  1.0f, 0.0f, 0.0f }, .intervalo_disparo = 2.2f, .desfasamento_inicial = 1.0f, .velocidade_projétil = 8.0f, .duração_projétil = 1.5f }
    },
    .total_pontos_controlo = 2,
    .pontos_controlo = {
        { .posição = { -2.2f, 5.12f, 20.5f }, .posição_renascimento = { -1.2f, 6.5f, 21.5f } },
        { .posição = { -2.6f, 7.12f, 40.5f }, .posição_renascimento = { -1.5f, 8.5f, 41.5f } }
    },
    .total_tirolesas = 4,
    .tirolesas = {
        // Ida da torre central para as ilhas das chaves
        { .ponto_inicial = { -2.5f, 6.6f, 23.0f }, .ponto_final = { -10.5f, 4.6f, 30.0f }, .velocidade = 10.5f, .cor = 0xFFD166FF },
        { .ponto_inicial = {  2.5f, 6.6f, 23.0f }, .ponto_final = {  10.5f, 4.6f, 30.0f }, .velocidade = 10.5f, .cor = 0x00F5D4FF },
        // Regresso das ilhas das chaves para a plataforma do 2.º checkpoint
        { .ponto_inicial = { -10.5f, 4.6f, 32.5f }, .ponto_final = { -2.8f, 8.6f, 41.0f }, .velocidade = 10.5f, .cor = 0xFFD166FF },
        { .ponto_inicial = {  10.5f, 4.6f, 32.5f }, .ponto_final = {  2.8f, 8.6f, 41.0f }, .velocidade = 10.5f, .cor = 0x00F5D4FF }
    },
    .total_powerups = 2,
    .powerups = {
        { .tipo = POWERUP_SALTO_TRIPLO,    .posição_base = { 0.0f, 7.7f, 42.0f }, .duração_efeito = 10.0f },
        { .tipo = POWERUP_INVENCIBILIDADE, .posição_base = { 0.0f, 16.2f, 68.0f }, .duração_efeito =  8.0f }
    },
};

static constexpr DefiniçãoNível NÍVEL_4 = {
    .posição_inicial  = { 0.0f,  1.5f,  0.0f },
    .posição_objetivo = { 0.0f, 12.2f, 75.5f },
    .cor_céu          = 0x0D1B2AFF, // Céu orbital azul-escuro
    .total_plataformas = 17,
    .plataformas = {
        // Plataforma inicial e esteira de aceleração
        { .posição = {  0.0f,  0.0f,  0.0f }, .tamanho = { 3.6f, 0.5f, 3.6f }, .cor = 0x1B263BFF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_ESTEIRA,     .posição = {  0.0f,  0.0f,  8.5f }, .tamanho = { 2.4f, 0.4f, 4.5f }, .cor = 0x4CC9F0FF, .velocidade_esteira = { 0.0f, 0.0f, 5.2f } },
        { .posição = {  0.0f,  0.2f, 16.5f }, .tamanho = { 3.5f, 0.5f, 3.5f }, .cor = 0x415A77FF, .tipo = PLATAFORMA_NORMAL      },

        // Portal 1 -> Ilha suspensa com inversão de gravidade
        { .tipo = PLATAFORMA_PORTAL,      .posição = {  0.0f,  0.7f, 18.2f }, .tamanho = { 1.3f, 0.3f, 1.3f }, .cor = 0x7209B7FF, .canal_portal = 1 },
        { .tipo = PLATAFORMA_PORTAL,      .posição = {  0.0f,  4.8f, 25.0f }, .tamanho = { 1.4f, 0.3f, 1.4f }, .cor = 0x7209B7FF, .canal_portal = 1 },
        { .posição = {  0.0f,  4.5f, 27.5f }, .tamanho = { 3.6f, 0.5f, 3.6f }, .cor = 0x1B263BFF, .tipo = PLATAFORMA_NORMAL      },

        // Corredor de gravidade invertida (teto sólido + inversor de retorno)
        { .tipo = PLATAFORMA_GRAVIDADE,   .posição = {  0.0f,  5.0f, 32.5f }, .tamanho = { 2.2f, 0.4f, 2.2f }, .cor = 0x3A86FFFF },
        { .posição = {  0.0f, 13.5f, 38.5f }, .tamanho = { 3.2f, 0.5f, 7.5f }, .cor = 0x415A77FF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_GRAVIDADE,   .posição = {  0.0f, 13.0f, 44.5f }, .tamanho = { 2.2f, 0.4f, 2.2f }, .cor = 0x3A86FFFF },

        // Patamar central (Checkpoint 2) e ilha lateral da chave (via gancho)
        { .posição = {  0.0f,  6.5f, 49.5f }, .tamanho = { 4.2f, 0.5f, 4.2f }, .cor = 0x1B263BFF, .tipo = PLATAFORMA_NORMAL      },
        { .posição = { 12.5f,  7.2f, 49.5f }, .tamanho = { 2.2f, 0.5f, 2.2f }, .cor = 0x778DA9FF, .tipo = PLATAFORMA_NORMAL      },

        // Salto de impulso + plataforma de interruptor + subida final
        { .tipo = PLATAFORMA_IMPULSO,     .posição = {  0.0f,  7.0f, 54.5f }, .tamanho = { 2.0f, 0.4f, 2.0f }, .cor = 0xFF006EFF },
        { .tipo = PLATAFORMA_INTERRUPTOR, .posição_base = { 0.0f,  9.2f, 62.5f }, .tamanho = { 2.2f, 0.4f, 2.2f }, .cor = 0x00F5D4FF, .canal_interruptor = 1, .destruída = true },
        { .tipo = PLATAFORMA_FRÁGIL,      .posição_base = { 0.0f, 10.0f, 67.5f }, .tamanho = { 2.0f, 0.4f, 2.0f }, .cor = 0xBC6C25FF },

        // Plataforma da meta e fechadura
        { .posição = {  0.0f, 10.8f, 74.0f }, .tamanho = { 4.0f, 0.5f, 4.5f }, .cor = 0x1B263BFF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_FECHADURA,   .posição = {  0.0f, 12.8f, 71.8f }, .tamanho = { 3.8f, 1.6f, 0.35f }, .cor = 0xFFD166FF, .canal_fechadura = 1 },
        { .posição = { -6.5f,  6.5f, 49.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0x415A77FF, .tipo = PLATAFORMA_NORMAL      }
    },
    .total_chaves = 1,
    .chaves = {
        { .posição_base = { 12.5f, 8.6f, 49.5f }, .canal_fechadura = 1, .cor = 0xFFD166FF }
    },
    .total_colecionáveis = 5,
    .colecionáveis = {
        { .posição_base = {  0.0f,  1.4f,  8.5f }, .valor_pontos = 200, .fase_flutuação = 0.0f },
        { .posição_base = {  0.0f, 12.2f, 38.5f }, .valor_pontos = 350, .fase_flutuação = 1.2f },
        { .posição_base = { 12.5f,  9.8f, 49.5f }, .valor_pontos = 400, .fase_flutuação = 2.4f },
        { .posição_base = { -6.5f,  7.9f, 49.5f }, .valor_pontos = 300, .fase_flutuação = 3.6f },
        { .posição_base = {  0.0f, 12.2f, 74.0f }, .valor_pontos = 750, .fase_flutuação = 4.8f }
    },
    .total_inimigos = 4,
    .inimigos = {
        { .tipo = INIMIGO_EXPLOSIVO,   .ponto_inicial = {  0.0f,  1.2f, 15.5f }, .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 2.6f, .raio_deteção = 6.0f },
        { .tipo = INIMIGO_BOMBARDEIRO, .ponto_inicial = { -2.8f, 11.2f, 49.5f }, .ponto_final = { 2.8f, 11.2f, 49.5f }, .tamanho = { 0.52f, 0.42f, 0.52f }, .velocidade = 1.6f, .raio_deteção = 6.5f, .intervalo_disparo = 1.8f, .direção = 1 },
        { .tipo = INIMIGO_ESCUDO,      .ponto_inicial = { -2.8f,  7.5f, 49.5f }, .ponto_final = { 2.8f,  7.5f, 49.5f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.7f, .direção = 1 },
        { .tipo = INIMIGO_BLINDADO,    .ponto_inicial = { -2.6f, 11.8f, 74.2f }, .ponto_final = { 2.6f, 11.8f, 74.2f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.6f, .direção = -1 }
    },
    .total_interruptores = 1,
    .interruptores = {
        { .posição = { -2.6f, 7.15f, 51.8f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 9.0f }
    },
    .total_canhões = 1,
    .canhões = {
        { .posição = { 5.2f, 10.6f, 67.5f }, .direção_disparo = { -1.0f, 0.0f, 0.0f }, .intervalo_disparo = 2.0f, .velocidade_projétil = 8.2f, .duração_projétil = 1.5f }
    },
    .total_pontos_controlo = 2,
    .pontos_controlo = {
        { .posição = { -2.2f, 5.12f, 26.2f }, .posição_renascimento = { -1.2f, 6.5f, 27.0f } },
        { .posição = {  2.6f, 7.12f, 48.0f }, .posição_renascimento = {  1.5f, 8.5f, 49.0f } }
    },
    .total_ganchos = 1,
    .ganchos = {
        { .posição = { 6.5f, 11.2f, 49.5f }, .alcance = 11.0f, .cor = 0x00F5D4FF }
    },
    .total_powerups = 2,
    .powerups = {
        { .tipo = POWERUP_BAIXA_GRAVIDADE, .posição_base = { 0.0f,  7.7f, 49.5f }, .duração_efeito = 10.0f },
        { .tipo = POWERUP_CONGELAR_TEMPO,  .posição_base = { 0.0f, 12.0f, 73.0f }, .duração_efeito =  7.0f }
    }
};

static constexpr DefiniçãoNível NÍVEL_5 = {
    .posição_inicial  = { 0.0f,  2.0f,  0.0f },
    .posição_objetivo = { 0.0f,  9.0f, 77.5f },
    .cor_céu          = 0x1D3557FF,
    .total_plataformas = 16,
    .plataformas = {
        { .posição = {  0.0f,  0.0f,  0.0f }, .tamanho = { 3.5f, 0.5f, 3.5f }, .cor = 0x264653FF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_ÁGUA,        .posição = {  0.0f,  3.0f, 11.5f }, .tamanho = { 4.2f, 3.0f, 6.5f }, .cor = 0x00B4D878 },
        { .posição = {  0.0f, -0.5f, 11.5f }, .tamanho = { 4.2f, 0.5f, 6.5f }, .cor = 0x1B263BFF, .tipo = PLATAFORMA_NORMAL      },
        { .posição = {  0.0f,  1.2f, 20.5f }, .tamanho = { 3.2f, 0.5f, 2.5f }, .cor = 0x2A9D8FFF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_IMPULSO,     .posição = {  0.0f,  1.7f, 24.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0xFF006EFF },
        { .posição = {  0.0f, -0.9f, 38.0f }, .tamanho = { 4.5f, 0.5f, 4.5f }, .cor = 0x264653FF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_CÍCLICA,     .posição_base = { -6.5f, -0.2f, 38.0f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0x9B5DE5FF, .duração_visível = 2.2f, .duração_oculta = 1.3f, .desfasamento_ciclo = 0.0f },
        { .posição = { -12.0f, 0.6f, 38.0f }, .tamanho = { 2.2f, 0.5f, 2.2f }, .cor = 0x457B9DFF, .tipo = PLATAFORMA_NORMAL      },
        { .posição = {  13.5f, 0.8f, 38.0f }, .tamanho = { 2.2f, 0.5f, 2.2f }, .cor = 0x457B9DFF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_INTERRUPTOR, .posição_base = { 0.0f, 0.8f, 46.0f }, .tamanho = { 2.0f, 0.4f, 2.0f }, .cor = 0x00F5D4FF, .canal_interruptor = 1, .destruída = true },
        { .tipo = PLATAFORMA_FRÁGIL,      .posição_base = { 0.0f, 2.2f, 52.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0xBC6C25FF },
        { .tipo = PLATAFORMA_ELÁSTICA,    .posição = {  0.0f,  2.8f, 59.0f }, .tamanho = { 2.0f, 0.4f, 2.0f }, .cor = 0xF77F00FF },
        { .posição = {  0.0f,  8.0f, 74.0f }, .tamanho = { 4.2f, 0.5f, 5.5f }, .cor = 0x264653FF, .tipo = PLATAFORMA_NORMAL      },
        { .tipo = PLATAFORMA_FECHADURA,   .posição = {  0.0f,  9.5f, 71.0f }, .tamanho = { 4.0f, 1.6f, 0.35f }, .cor = 0xFFD166FF, .canal_fechadura = 1 },
        { .tipo = PLATAFORMA_FECHADURA,   .posição = {  0.0f,  9.5f, 73.3f }, .tamanho = { 4.0f, 1.6f, 0.35f }, .cor = 0x00F5D4FF, .canal_fechadura = 2 },
        { .tipo = PLATAFORMA_GELO,        .posição = {  0.0f,  7.6f, 67.0f }, .tamanho = { 2.4f, 0.4f, 2.4f }, .cor = 0xA8DADCFF }
    },
    .total_chaves = 2,
    .chaves = {
        { .posição_base = { -12.0f, 2.0f, 38.0f }, .canal_fechadura = 1, .cor = 0xFFD166FF },
        { .posição_base = {  13.5f, 2.2f, 38.0f }, .canal_fechadura = 2, .cor = 0x00F5D4FF }
    },
    .total_colecionáveis = 6,
    .colecionáveis = {
        { .posição_base = {   0.0f,  1.2f, 11.5f }, .valor_pontos = 200, .fase_flutuação = 0.0f },
        { .posição_base = {   0.0f,  3.2f, 30.5f }, .valor_pontos = 250, .fase_flutuação = 1.0f },
        { .posição_base = { -12.0f,  3.2f, 38.0f }, .valor_pontos = 400, .fase_flutuação = 2.0f },
        { .posição_base = {  13.5f,  3.4f, 38.0f }, .valor_pontos = 400, .fase_flutuação = 3.0f },
        { .posição_base = {   0.0f,  6.4f, 59.0f }, .valor_pontos = 450, .fase_flutuação = 4.0f },
        { .posição_base = {   0.0f,  8.9f, 75.5f }, .valor_pontos = 800, .fase_flutuação = 5.0f }
    },
    .total_inimigos = 4,
    .inimigos = {
        { .tipo = INIMIGO_ESPINHOS,    .ponto_inicial = { -2.2f,  0.25f, 11.5f }, .ponto_final = { 2.2f,  0.25f, 11.5f }, .tamanho = { 0.45f, 0.45f, 0.45f }, .velocidade = 1.4f, .direção = 1 },
        { .tipo = INIMIGO_BOMBARDEIRO, .ponto_inicial = { -3.0f,  3.8f,  38.0f }, .ponto_final = { 3.0f,  3.8f,  38.0f }, .tamanho = { 0.52f, 0.42f, 0.52f }, .velocidade = 1.6f, .raio_deteção = 6.5f, .intervalo_disparo = 1.8f, .direção = 1 },
        { .tipo = INIMIGO_TORRETA,     .ponto_inicial = {  0.0f,  8.55f, 67.0f }, .tamanho = { 0.55f, 0.55f, 0.55f }, .raio_deteção = 12.0f, .intervalo_disparo = 1.9f },
        { .tipo = INIMIGO_BLINDADO,    .ponto_inicial = { -2.8f,  8.45f, 76.0f }, .ponto_final = { 2.8f,  8.45f, 76.0f }, .tamanho = { 0.50f, 0.50f, 0.50f }, .velocidade = 1.7f, .direção = -1 }
    },
    .total_interruptores = 1,
    .interruptores = {
        { .posição = { 0.0f, -0.25f, 40.7f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 9.0f }
    },
    .total_canhões = 1,
    .canhões = {
        { .posição = { -5.4f, 3.0f, 52.5f }, .direção_disparo = { 1.0f, 0.0f, 0.0f }, .intervalo_disparo = 2.0f, .velocidade_projétil = 8.4f, .duração_projétil = 1.5f }
    },
    .total_pontos_controlo = 1,
    .pontos_controlo = {
        { .posição = { -2.6f, -0.28f, 36.0f }, .posição_renascimento = { -1.5f, 1.1f, 37.5f } }
    },
    .total_tirolesas = 1,
    .tirolesas = {
        { .ponto_inicial = { -10.5f, 2.8f, 38.0f }, .ponto_final = { -2.5f, 1.2f, 38.0f }, .velocidade = 11.0f, .cor = 0xFFD166FF }
    },
    .total_ganchos = 1,
    .ganchos = {
        { .posição = { 7.2f, 4.8f, 38.0f }, .alcance = 11.5f, .cor = 0x00F5D4FF }
    },
    .total_powerups = 2,
    .powerups = {
        { .tipo = POWERUP_ÍMAN,           .posição_base = { 0.0f, 0.3f, 38.0f }, .duração_efeito = 10.0f },
        { .tipo = POWERUP_INVENCIBILIDADE, .posição_base = { 0.0f, 8.7f, 74.0f }, .duração_efeito =  8.0f }
    }
};

constexpr size_t TOTAL_NÍVEIS = 6;
static DefiniçãoNível NÍVEL_DINÂMICO = { 0 };
static bool NÍVEL_DINÂMICO_CARREGADO = false;

static const DefiniçãoNível* const TABELA_NÍVEIS[TOTAL_NÍVEIS] = {
    &NÍVEL_1, &NÍVEL_2, &NÍVEL_3, &NÍVEL_4, &NÍVEL_5, &NÍVEL_DINÂMICO
};

static void reiniciar_entidades_nível(EstadoJogo* jogo, bool restaurar_colecionáveis) {
    const DefiniçãoNível* def = TABELA_NÍVEIS[jogo->nível_atual];

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        Entidade* plat = &jogo->plataformas[i];
        if (plat->tipo == PLATAFORMA_FRÁGIL) {
            plat->destruída           = false;
            plat->pisada              = false;
            plat->temporizador_estado = 0.0f;
            plat->posição             = plat->posição_base;
            plat->velocidade          = (Vetor3){ 0.0f, 0.0f, 0.0f };
        } else if (plat->tipo == PLATAFORMA_INTERRUPTOR) {
            plat->destruída           = true;
        }
    }

    if (restaurar_colecionáveis) {
        jogo->total_colecionáveis = def->total_colecionáveis;
        jogo->total_coletados = 0;
        jogo->pontuação = jogo->pontuação_guardada;
        for (size_t i = 0; i < def->total_colecionáveis; i++) {
            jogo->colecionáveis[i] = def->colecionáveis[i];
            jogo->colecionáveis[i].posição = def->colecionáveis[i].posição_base;
            jogo->colecionáveis[i].coletado = jogo->colecionáveis_guardados[i];
            if (jogo->colecionáveis[i].coletado) jogo->total_coletados++;
        }

        jogo->total_chaves = def->total_chaves;
        for (size_t i = 0; i < def->total_chaves; i++) {
            jogo->chaves[i] = def->chaves[i];
            jogo->chaves[i].posição = def->chaves[i].posição_base;
            jogo->chaves[i].coletada = jogo->chaves_guardadas[i];
        }

        for (size_t i = 0; i < jogo->total_plataformas; i++) {
            if (jogo->plataformas[i].tipo == PLATAFORMA_FECHADURA) {
                jogo->fechaduras_abertas[i] = jogo->fechaduras_guardadas[i];
                jogo->plataformas[i].destruída = jogo->fechaduras_abertas[i];
            }
        }
    }

    jogo->total_inimigos = def->total_inimigos;
    for (size_t i = 0; i < def->total_inimigos; i++) {
        jogo->inimigos[i] = def->inimigos[i];
        jogo->inimigos[i].posição = def->inimigos[i].ponto_inicial;
        jogo->inimigos[i].blindagem_ativa = (def->inimigos[i].tipo == INIMIGO_BLINDADO);
        jogo->inimigos[i].temporizador_atordoamento = 0.0f;
        jogo->inimigos[i].derrotado = false;
    }

    jogo->total_interruptores = def->total_interruptores;
    for (size_t i = 0; i < def->total_interruptores; i++) {
        jogo->interruptores[i] = def->interruptores[i];
        jogo->interruptores[i].tempo_restante = 0.0f;
    }

    jogo->total_canhões = def->total_canhões;
    for (size_t i = 0; i < def->total_canhões; i++) {
        jogo->canhões[i] = def->canhões[i];
        jogo->canhões[i].temporizador = def->canhões[i].desfasamento_inicial;
    }

    jogo->powerup_ativo          = POWERUP_NENHUM;
    jogo->tempo_powerup_restante = 0.0f;
    jogo->duração_powerup_total  = 0.0f;

    for (size_t i = 0; i < MÁX_PROJÉTEIS; i++) {
        jogo->projéteis[i].ativo = false;
    }
}

static void aplicar_dano_jogador(
    EstadoJogo* jogo,
    SistemaÁudio* áudio,
    Vetor3 origem_perigo,
    bool queda_abismo
) {
    if (!queda_abismo && jogo->tempo_invulnerável > 0.0f) return;

    jogo->vidas--;
    jogo->jogador.agarrado_borda      = false;
    jogo->jogador.na_tirolesa         = false;
    jogo->jogador.gravidade_invertida = false;
    jogo->jogador.salto_bomba_ativo   = false;
    jogo->intensidade_tremor          = 1.0f;
    jogo->flash_dano                  = 0.85f;
    emitir_partículas(jogo, jogo->jogador.posição, (Vetor3){ 0.0f, 2.5f, 0.0f }, 16, 0xE63946FF);

    if (jogo->vidas <= 0) {
        tocar_som(áudio, SOM_QUEDA);
        jogo->fase_atual = FASE_DERROTA;
        return;
    }

    if (queda_abismo) {
        tocar_som(áudio, SOM_QUEDA);
        reiniciar_entidades_nível(jogo, true);
        jogo->jogador.posição          = jogo->posição_inicial_jogador;
        jogo->jogador.velocidade       = (Vetor3){ 0.0f, 0.0f, 0.0f };
        jogo->jogador.saltos_restantes = 1;
        jogo->jogador.a_planar         = false;
        jogo->tempo_invulnerável       = DURAÇÃO_INVULNERABILIDADE;
        return;
    }

    tocar_som(áudio, SOM_DANO);
    jogo->tempo_invulnerável = DURAÇÃO_INVULNERABILIDADE;

    Vetor3 recuo = vetor3_subtrair(jogo->jogador.posição, origem_perigo);
    recuo.y = 0.0f;
    recuo = vetor3_normalizar(recuo);

    jogo->jogador.velocidade.x = recuo.x * 6.5f;
    jogo->jogador.velocidade.y = 7.5f;
    jogo->jogador.velocidade.z = recuo.z * 6.5f;
    jogo->jogador.no_chão      = false;
    jogo->jogador.a_planar     = false;

    jogo->powerup_ativo          = POWERUP_NENHUM;
    jogo->tempo_powerup_restante = 0.0f;
    jogo->duração_powerup_total  = 0.0f;
}

static void atualizar_natação_jogador(
    EstadoJogo* jogo,
    const bool* estado_teclado,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    constexpr float OXIGÉNIO_MÁXIMO      = 12.0f;
    constexpr float IMPULSÃO_FLUTUAR     = 31.5f;
    constexpr float FORÇA_NADO_CIMA      = 16.0f;
    constexpr float FORÇA_MERGULHO       = 15.0f;
    constexpr float VELOCIDADE_MÁX_ÁGUA  = 4.8f;

    Entidade* jog = &jogo->jogador;
    if (jog->oxigénio <= 0.0f && !jog->na_água) {
        jog->oxigénio = OXIGÉNIO_MÁXIMO;
    }

    bool submerso = false;
    float topo_água = 0.0f;

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        const Entidade* plat = &jogo->plataformas[i];
        if (plat->destruída || plat->tipo != PLATAFORMA_ÁGUA) continue;

        if (testar_colisão_obb_jogador(*jog, *plat).colidiu) {
            submerso = true;
            topo_água = plat->posição.y + plat->tamanho.y;
            break;
        }
    }

    if (!submerso) {
        if (jog->na_água) {
            jog->na_água = false;
            if (jog->velocidade.y > 1.5f) {
                jog->velocidade.y = 9.2f;
                jog->saltos_restantes = saltos_aéreos_máximos(jogo->powerup_ativo);
                tocar_som(áudio, SOM_SALTO);
            }
        }
        jog->oxigénio = mínimo(OXIGÉNIO_MÁXIMO, jog->oxigénio + 3.5f * delta_tempo);
        return;
    }

    if (!jog->na_água) {
        emitir_partículas(jogo, jog->posição, (Vetor3){ 0.0f, 2.2f, 0.0f }, 12, 0x90E0EFFF);
        tocar_som(áudio, SOM_BOLHA_ÁGUA);
    }

    jog->na_água           = true;
    jog->a_planar          = false;
    jog->salto_bomba_ativo = false;
    jog->saltos_restantes  = saltos_aéreos_máximos(jogo->powerup_ativo);

    float sinal = jog->gravidade_invertida ? -1.0f : 1.0f;
    jog->velocidade.y += IMPULSÃO_FLUTUAR * sinal * delta_tempo;

    bool subir = estado_teclado[SDL_SCANCODE_SPACE] || estado_teclado[SDL_SCANCODE_LSHIFT] || estado_teclado[SDL_SCANCODE_K];
    bool descer = estado_teclado[SDL_SCANCODE_LCTRL] || estado_teclado[SDL_SCANCODE_C];

    if (subir) {
        jog->velocidade.y += FORÇA_NADO_CIMA * sinal * delta_tempo;
    } else if (descer) {
        jog->velocidade.y -= FORÇA_MERGULHO * sinal * delta_tempo;
    }

    float amortecimento = limitar(1.0f - 3.6f * delta_tempo, 0.0f, 1.0f);
    jog->velocidade.x *= amortecimento;
    jog->velocidade.y *= amortecimento;
    jog->velocidade.z *= amortecimento;

    jog->velocidade.x = limitar(jog->velocidade.x, -VELOCIDADE_MÁX_ÁGUA, VELOCIDADE_MÁX_ÁGUA);
    jog->velocidade.y = limitar(jog->velocidade.y, -VELOCIDADE_MÁX_ÁGUA, VELOCIDADE_MÁX_ÁGUA * 1.25f);
    jog->velocidade.z = limitar(jog->velocidade.z, -VELOCIDADE_MÁX_ÁGUA, VELOCIDADE_MÁX_ÁGUA);

    bool cabeça_submersa = (jog->posição.y + jog->tamanho.y * 0.45f) < topo_água;
    if (cabeça_submersa) {
        jog->oxigénio = máximo(0.0f, jog->oxigénio - delta_tempo);
        jog->temporizador_bolhas += delta_tempo;
        if (jog->temporizador_bolhas >= 0.65f) {
            jog->temporizador_bolhas = 0.0f;
            Vetor3 boca = { jog->posição.x, jog->posição.y + jog->tamanho.y * 0.6f, jog->posição.z };
            emitir_partículas(jogo, boca, (Vetor3){ 0.0f, 2.8f, 0.0f }, 2, 0xCAF0F8FF);
            tocar_som(áudio, SOM_BOLHA_ÁGUA);
        }
        if (jog->oxigénio <= 0.0f) {
            jog->oxigénio = OXIGÉNIO_MÁXIMO * 0.5f;
            aplicar_dano_jogador(jogo, áudio, jog->posição, false);
        }
    } else {
        jog->oxigénio = mínimo(OXIGÉNIO_MÁXIMO, jog->oxigénio + 4.0f * delta_tempo);
    }
}

static float projetar_ponto_no_segmento(
    Vetor3 ponto,
    Vetor3 a,
    Vetor3 b,
    Vetor3* out_ponto_próximo
) {
    Vetor3 ab = vetor3_subtrair(b, a);
    float comp_quad = vetor3_produto_interno(ab, ab);
    if (comp_quad < 1e-6f) {
        *out_ponto_próximo = a;
        return 0.0f;
    }

    float t = limitar(vetor3_produto_interno(vetor3_subtrair(ponto, a), ab) / comp_quad, 0.0f, 1.0f);
    *out_ponto_próximo = vetor3_somar(a, vetor3_escalar(ab, t));
    return t;
}

static void atualizar_tirolesas(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    Entidade* jog = &jogo->jogador;

    if (jog->na_tirolesa) {
        const Tirolesa* tir = &jogo->tirolesas[jog->índice_tirolesa];
        Vetor3 delta = vetor3_subtrair(tir->ponto_final, tir->ponto_inicial);
        float comprimento = raiz_quadrada(vetor3_produto_interno(delta, delta));
        float vel = (tir->velocidade > 0.1f) ? tir->velocidade : 9.5f;

        if (comprimento > 0.01f) {
            jog->progresso_tirolesa += (vel / comprimento) * delta_tempo;
        } else {
            jog->progresso_tirolesa = 1.0f;
        }

        float t = limitar(jog->progresso_tirolesa, 0.0f, 1.0f);
        Vetor3 ponto_cabo = vetor3_somar(tir->ponto_inicial, vetor3_escalar(delta, t));
        Vetor3 dir = vetor3_normalizar(delta);

        jog->posição          = (Vetor3){ ponto_cabo.x, ponto_cabo.y - jog->tamanho.y - 0.12f, ponto_cabo.z };
        jog->velocidade       = vetor3_escalar(dir, vel);
        jog->guinada_visual   = matemática_arco_tangente2(dir.x, dir.z);
        jog->no_chão          = false;
        jog->na_parede        = false;
        jog->agarrado_borda   = false;
        jog->saltos_restantes = saltos_aéreos_máximos(jogo->powerup_ativo);

        if (jog->progresso_tirolesa >= 1.0f) {
            jog->na_tirolesa           = false;
            jog->tempo_largar_tirolesa = 0.35f;
            jog->velocidade.y          = máximo(jog->velocidade.y, 4.5f);
            tocar_som(áudio, SOM_SALTO);
        }
        return;
    }

    if (jog->tempo_largar_tirolesa > 0.0f || jog->no_chão) {
        return;
    }

    Vetor3 mãos = { jog->posição.x, jog->posição.y + jog->tamanho.y, jog->posição.z };

    for (size_t i = 0; i < jogo->total_tirolesas; i++) {
        const Tirolesa* tir = &jogo->tirolesas[i];
        Vetor3 próximo = {0};
        float t = projetar_ponto_no_segmento(mãos, tir->ponto_inicial, tir->ponto_final, &próximo);
        if (t > 0.92f) continue;

        Vetor3 diff = vetor3_subtrair(mãos, próximo);
        if (vetor3_produto_interno(diff, diff) <= 0.42f * 0.42f) {
            jog->na_tirolesa        = true;
            jog->índice_tirolesa    = (int)i;
            jog->progresso_tirolesa = t;
            jog->a_planar           = false;
            jog->agarrado_borda     = false;
            emitir_partículas(jogo, próximo, (Vetor3){ 0.0f, 1.5f, 0.0f }, 8, 0xFFD166FF);
            tocar_som(áudio, SOM_TIROLESA);
            break;
        }
    }
}

static void renderizar_tirolesas(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_tirolesas; i++) {
        const Tirolesa* tir = &jogo->tirolesas[i];
        uint32_t cor_cabo = (tir->cor != 0) ? tir->cor : 0xFFD166FF;

        Vetor3 ext[2] = { tir->ponto_inicial, tir->ponto_final };
        for (int k = 0; k < 2; k++) {
            Entidade poste = {
                .posição = { ext[k].x, ext[k].y - 1.1f, ext[k].z },
                .tamanho = { 0.14f, 1.2f, 0.14f },
                .cor     = 0x2B2D42FF
            };
            desenhar_caixa(tela, poste, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
        }

        Vetor3 delta = vetor3_subtrair(tir->ponto_final, tir->ponto_inicial);
        float comp = raiz_quadrada(vetor3_produto_interno(delta, delta));
        if (comp < 0.05f) continue;

        Vetor3 dir = vetor3_escalar(delta, 1.0f / comp);
        float guinada = matemática_arco_tangente2(dir.x, dir.z);
        float arfagem = -matemática_arco_tangente2(dir.y, raiz_quadrada(dir.x * dir.x + dir.z * dir.z));

        Entidade cabo = {
            .posição = vetor3_escalar(vetor3_somar(tir->ponto_inicial, tir->ponto_final), 0.5f),
            .tamanho = { 0.05f, 0.05f, comp * 0.5f },
            .rotação = { arfagem, guinada, 0.0f },
            .cor     = cor_cabo
        };
        desenhar_caixa(tela, cabo, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static float calcular_fator_borda_ecrã(float nx, float ny, float intensidade_vinheta) {
    float dist_quad = nx * nx + ny * ny;
    float vinheta = 1.0f - intensidade_vinheta * dist_quad * 0.42f;
    return limitar(vinheta, 0.35f, 1.0f);
}

static void aplicar_pós_processamento_linha(
    uint32_t* destino_linha,
    const uint32_t* origem_linha,
    int largura,
    float ny,
    int desvio_cromático,
    uint32_t cor_aura,
    float pulso_aura,
    float flash_dano
) {
    float inv_meia_larg = 2.0f / (float)largura;
    uint32_t ar = (cor_aura >> 24) & 0xFFu;
    uint32_t ag = (cor_aura >> 16) & 0xFFu;
    uint32_t ab = (cor_aura >>  8) & 0xFFu;

    for (int x = 0; x < largura; x++) {
        float nx = (float)x * inv_meia_larg - 1.0f;
        float dist_borda = limitar((nx * nx + ny * ny) * 0.55f, 0.0f, 1.0f);

        int xr = x + desvio_cromático;
        int xb = x - desvio_cromático;
        if (xr >= largura) xr = largura - 1;
        if (xb < 0)        xb = 0;

        uint32_t r = (origem_linha[xr] >> 24) & 0xFFu;
        uint32_t g = (origem_linha[x]  >> 16) & 0xFFu;
        uint32_t b = (origem_linha[xb] >>  8) & 0xFFu;

        float vinheta = calcular_fator_borda_ecrã(nx, ny, 0.65f);
        float rf = (float)r * vinheta;
        float gf = (float)g * vinheta;
        float bf = (float)b * vinheta;

        if (pulso_aura > 0.001f) {
            float m = pulso_aura * dist_borda;
            rf += ((float)ar - rf) * m;
            gf += ((float)ag - gf) * m;
            bf += ((float)ab - bf) * m;
        }

        if (flash_dano > 0.001f) {
            float m = flash_dano * (0.25f + 0.75f * dist_borda);
            rf += (230.0f - rf) * m;
            gf += (57.0f  - gf) * m;
            bf += (70.0f  - bf) * m;
        }

        uint32_t ro = (uint32_t)limitar(rf, 0.0f, 255.0f);
        uint32_t go = (uint32_t)limitar(gf, 0.0f, 255.0f);
        uint32_t bo = (uint32_t)limitar(bf, 0.0f, 255.0f);
        destino_linha[x] = (ro << 24) | (go << 16) | (bo << 8) | 0xFFu;
    }
}

static void aplicar_pós_processamento_ecrã(Tela* tela, const EstadoJogo* jogo) {
    if (!tela->linha_pós || tela->largura <= 0 || tela->altura <= 0) {
        return;
    }

    int desvio_cromático = 0;
    uint32_t cor_aura    = 0x00000000u;
    float pulso_aura     = 0.0f;

    if (jogo->powerup_ativo != POWERUP_NENHUM) {
        cor_aura = obter_cor_powerup(jogo->powerup_ativo);
        float onda = 0.5f + 0.5f * matemática_seno(jogo->tempo_decorrido * 10.0f);
        pulso_aura = 0.22f + 0.16f * onda;
        desvio_cromático = (jogo->powerup_ativo == POWERUP_VELOCIDADE) ? 3 : 2;
    }
    if (jogo->jogador.na_água) {
        cor_aura   = 0x00B4D8FF;
        pulso_aura = máximo(pulso_aura, 0.34f);
        if (desvio_cromático < 2) desvio_cromático = 2;
    }

    if (jogo->flash_dano > 0.05f) {
        int extra = (int)(jogo->flash_dano * 5.0f);
        if (extra > desvio_cromático) desvio_cromático = extra;
    }

    int tremor_x = 0;
    int tremor_y = 0;
    if (jogo->intensidade_tremor > 0.001f) {
        float amp = jogo->intensidade_tremor * 14.0f;
        tremor_x = (int)(matemática_seno(jogo->tempo_decorrido * 73.0f) * amp);
        tremor_y = (int)(matemática_cosseno(jogo->tempo_decorrido * 61.0f) * amp);
    }

    float inv_meia_alt = 2.0f / (float)tela->altura;
    int y_início = (tremor_y > 0) ? (tela->altura - 1) : 0;
    int y_fim    = (tremor_y > 0) ? -1 : tela->altura;
    int y_passo  = (tremor_y > 0) ? -1 : 1;

    for (int y = y_início; y != y_fim; y += y_passo) {
        int y_orig = y - tremor_y;
        if (y_orig < 0) y_orig = 0;
        if (y_orig >= tela->altura) y_orig = tela->altura - 1;

        const uint32_t* src = tela->píxeis + (size_t)y_orig * (size_t)tela->largura;
        for (int x = 0; x < tela->largura; x++) {
            int x_orig = x - tremor_x;
            if (x_orig < 0) x_orig = 0;
            if (x_orig >= tela->largura) x_orig = tela->largura - 1;
            tela->linha_pós[x] = src[x_orig];
        }

        float ny = (float)y * inv_meia_alt - 1.0f;
        uint32_t* dst = tela->píxeis + (size_t)y * (size_t)tela->largura;
        aplicar_pós_processamento_linha(
            dst, tela->linha_pós, tela->largura, ny,
            desvio_cromático, cor_aura, pulso_aura, jogo->flash_dano
        );
    }
}

static void atualizar_movimento_inimigo(const EstadoJogo* jogo, Inimigo* inimigo, float delta_tempo) {
    if (inimigo->temporizador_atordoamento > 0.0f) {
        inimigo->temporizador_atordoamento = máximo(0.0f, inimigo->temporizador_atordoamento - delta_tempo);
        return;
    }

    Vetor3 p_ini = transformar_ponto_plataforma(jogo, inimigo->índice_plataforma_pai, inimigo->ponto_inicial);
    Vetor3 p_fim = transformar_ponto_plataforma(jogo, inimigo->índice_plataforma_pai, inimigo->ponto_final);

    if (inimigo->tipo == INIMIGO_PERSEGUIDOR) {
        float raio = (inimigo->raio_deteção > 0.1f) ? inimigo->raio_deteção : 5.5f;
        Vetor3 para_jogador = {
            jogo->jogador.posição.x - inimigo->posição.x,
            0.0f,
            jogo->jogador.posição.z - inimigo->posição.z
        };
        float dist_quad = vetor3_produto_interno(para_jogador, para_jogador);

        Vetor3 alvo = p_ini;
        float mult_vel = 0.7f;
        if (dist_quad <= raio * raio && valor_absoluto(jogo->jogador.posição.y - inimigo->posição.y) < 3.0f) {
            alvo = (Vetor3){ jogo->jogador.posição.x, p_ini.y, jogo->jogador.posição.z };
            mult_vel = 1.0f;
        }

        inimigo->posição.y = p_ini.y;
        Vetor3 dir = { alvo.x - inimigo->posição.x, 0.0f, alvo.z - inimigo->posição.z };
        if (vetor3_produto_interno(dir, dir) > 0.01f) {
            Vetor3 passo = vetor3_escalar(vetor3_normalizar(dir), inimigo->velocidade * mult_vel * delta_tempo);
            inimigo->posição.x += passo.x;
            inimigo->posição.z += passo.z;
            inimigo->rotação.y = matemática_arco_tangente2(dir.x, dir.z);
        }
        return;
    }

    float mult_velocidade = (inimigo->tipo == INIMIGO_BLINDADO && !inimigo->blindagem_ativa) ? 1.45f : 1.0f;
    inimigo->progresso += (float)inimigo->direção * inimigo->velocidade * mult_velocidade * delta_tempo;
    if (inimigo->progresso >= 1.0f) {
        inimigo->progresso = 1.0f;
        inimigo->direção = -1;
    } else if (inimigo->progresso <= 0.0f) {
        inimigo->progresso = 0.0f;
        inimigo->direção = 1;
    }

    Vetor3 deslocamento = vetor3_subtrair(p_fim, p_ini);
    inimigo->posição = vetor3_somar(p_ini, vetor3_escalar(deslocamento, inimigo->progresso));

    if (inimigo->tipo == INIMIGO_ESCUDO) {
        Vetor3 sentido = vetor3_escalar(deslocamento, (float)inimigo->direção);
        inimigo->rotação.y = matemática_arco_tangente2(sentido.x, sentido.z);
    } else {
        inimigo->rotação.y = matemática_normalizar_ângulo(inimigo->rotação.y + 3.2f * (float)inimigo->direção * delta_tempo);
    }

    if (inimigo->tipo == INIMIGO_SALTADOR) {
        float alt = (inimigo->altura_salto > 0.1f) ? inimigo->altura_salto : 1.6f;
        inimigo->fase_salto = matemática_normalizar_ângulo(inimigo->fase_salto + 3.4f * delta_tempo);
        inimigo->posição.y = p_ini.y + valor_absoluto(matemática_seno(inimigo->fase_salto)) * alt;
    }
}

static bool tratar_contacto_escudo(EstadoJogo* jogo, const Inimigo* inimigo, SistemaÁudio* áudio) {
    if (inimigo->tipo != INIMIGO_ESCUDO) return false;

    Vetor3 frente_escudo = {
        matemática_seno(inimigo->rotação.y),
        0.0f,
        matemática_cosseno(inimigo->rotação.y)
    };
    Vetor3 para_jogador = {
        jogo->jogador.posição.x - inimigo->posição.x,
        0.0f,
        jogo->jogador.posição.z - inimigo->posição.z
    };
    para_jogador = vetor3_normalizar(para_jogador);

    if (vetor3_produto_interno(frente_escudo, para_jogador) <= 0.35f) {
        return false;
    }

    jogo->jogador.velocidade.x = frente_escudo.x * 9.5f;
    jogo->jogador.velocidade.y = 5.2f;
    jogo->jogador.velocidade.z = frente_escudo.z * 9.5f;
    jogo->jogador.no_chão      = false;
    jogo->jogador.a_planar     = false;

    Vetor3 ponto_impacto = vetor3_somar(inimigo->posição, vetor3_escalar(frente_escudo, inimigo->tamanho.z));
    emitir_partículas(jogo, ponto_impacto, vetor3_escalar(frente_escudo, 3.0f), 10, 0x4CC9F0FF);
    tocar_som(áudio, SOM_ESCUDO_RICOCHETE);
    return true;
}

static void atualizar_comportamento_torreta(
    EstadoJogo* jogo,
    Inimigo* inimigo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    float raio = (inimigo->raio_deteção > 0.1f) ? inimigo->raio_deteção : 11.0f;
    float intervalo = (inimigo->intervalo_disparo > 0.2f) ? inimigo->intervalo_disparo : 2.2f;

    Vetor3 para_jogador = vetor3_subtrair(jogo->jogador.posição, inimigo->posição);
    float dist_quad = vetor3_produto_interno(para_jogador, para_jogador);

    if (dist_quad > raio * raio) {
        inimigo->rotação.y = matemática_normalizar_ângulo(inimigo->rotação.y + 0.9f * delta_tempo);
        inimigo->temporizador_disparo = intervalo * 0.4f;
        return;
    }

    float alvo_guinada = matemática_arco_tangente2(para_jogador.x, para_jogador.z);
    float diff = matemática_normalizar_ângulo(alvo_guinada - inimigo->rotação.y);
    float passo_rot = limitar(3.2f * delta_tempo, 0.0f, 1.0f);
    inimigo->rotação.y = matemática_normalizar_ângulo(inimigo->rotação.y + diff * passo_rot);

    inimigo->temporizador_disparo -= delta_tempo;
    if (inimigo->temporizador_disparo <= 0.0f && valor_absoluto(diff) < 0.35f) {
        inimigo->temporizador_disparo = intervalo;
        Vetor3 dir = vetor3_normalizar(para_jogador);
        Vetor3 boca = vetor3_somar(inimigo->posição, vetor3_escalar(dir, inimigo->tamanho.z + 0.35f));

        for (size_t i = 0; i < MÁX_PROJÉTEIS; i++) {
            if (!jogo->projéteis[i].ativo) {
                jogo->projéteis[i] = (Projétil){
                    .posição        = boca,
                    .velocidade     = vetor3_escalar(dir, 7.2f),
                    .tempo_restante = 2.0f,
                    .ativo          = true
                };
                emitir_partículas(jogo, boca, vetor3_escalar(dir, 2.0f), 6, 0xFF9F1CFF);
                tocar_som(áudio, SOM_DISPARO_CANHÃO);
                break;
            }
        }
    }
}

static void detonar_inimigo_explosivo(EstadoJogo* jogo, Inimigo* inimigo, SistemaÁudio* áudio) {
    constexpr float RAIO_EXPLOSÃO = 2.7f;

    inimigo->derrotado = true;
    jogo->intensidade_tremor = máximo(jogo->intensidade_tremor, 0.75f);
    emitir_partículas(jogo, inimigo->posição, (Vetor3){ 0.0f, 3.8f, 0.0f }, 24, 0xFF5400FF);
    tocar_som(áudio, SOM_DERROTAR_INIMIGO);

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        Entidade* plat = &jogo->plataformas[i];
        if (plat->tipo == PLATAFORMA_FRÁGIL && !plat->destruída) {
            Vetor3 d = vetor3_subtrair(plat->posição, inimigo->posição);
            if (vetor3_produto_interno(d, d) <= (RAIO_EXPLOSÃO + 1.5f) * (RAIO_EXPLOSÃO + 1.5f)) {
                plat->pisada = true;
                plat->temporizador_estado = 0.75f;
            }
        }
    }

    Vetor3 para_jog = vetor3_subtrair(jogo->jogador.posição, inimigo->posição);
    if (vetor3_produto_interno(para_jog, para_jog) <= RAIO_EXPLOSÃO * RAIO_EXPLOSÃO) {
        if (jogo->powerup_ativo != POWERUP_INVENCIBILIDADE) {
            aplicar_dano_jogador(jogo, áudio, inimigo->posição, false);
        }
    }
}

static void atualizar_comportamento_bombardeiro(
    EstadoJogo* jogo,
    Inimigo* inimigo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    Vetor3 p_ini = transformar_ponto_plataforma(jogo, inimigo->índice_plataforma_pai, inimigo->ponto_inicial);
    Vetor3 p_fim = transformar_ponto_plataforma(jogo, inimigo->índice_plataforma_pai, inimigo->ponto_final);

    inimigo->progresso += (float)inimigo->direção * inimigo->velocidade * delta_tempo;
    if (inimigo->progresso >= 1.0f) {
        inimigo->progresso = 1.0f;
        inimigo->direção = -1;
    } else if (inimigo->progresso <= 0.0f) {
        inimigo->progresso = 0.0f;
        inimigo->direção = 1;
    }

    Vetor3 deslocamento = vetor3_subtrair(p_fim, p_ini);
    inimigo->posição = vetor3_somar(p_ini, vetor3_escalar(deslocamento, inimigo->progresso));
    inimigo->posição.y += 0.18f * matemática_seno(jogo->tempo_decorrido * 4.5f);
    inimigo->rotação.y = matemática_normalizar_ângulo(inimigo->rotação.y + 8.0f * delta_tempo);

    float raio = (inimigo->raio_deteção > 0.1f) ? inimigo->raio_deteção : 5.5f;
    float intervalo = (inimigo->intervalo_disparo > 0.2f) ? inimigo->intervalo_disparo : 1.7f;
    float dx = jogo->jogador.posição.x - inimigo->posição.x;
    float dz = jogo->jogador.posição.z - inimigo->posição.z;

    if (inimigo->temporizador_disparo > 0.0f) {
        inimigo->temporizador_disparo -= delta_tempo;
    }

    if ((dx * dx + dz * dz) <= raio * raio &&
        jogo->jogador.posição.y < inimigo->posição.y &&
        inimigo->temporizador_disparo <= 0.0f) {
        inimigo->temporizador_disparo = intervalo;
        Vetor3 boca = { inimigo->posição.x, inimigo->posição.y - inimigo->tamanho.y - 0.30f, inimigo->posição.z };

        for (size_t i = 0; i < MÁX_PROJÉTEIS; i++) {
            if (!jogo->projéteis[i].ativo) {
                jogo->projéteis[i] = (Projétil){
                    .posição        = boca,
                    .velocidade     = { 0.0f, -8.5f, 0.0f },
                    .tempo_restante = 2.5f,
                    .ativo          = true
                };
                emitir_partículas(jogo, boca, (Vetor3){ 0.0f, -1.5f, 0.0f }, 5, 0xFF9F1CFF);
                tocar_som(áudio, SOM_DISPARO_CANHÃO);
                break;
            }
        }
    }
}

static void atualizar_comportamento_explosivo(
    EstadoJogo* jogo,
    Inimigo* inimigo,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    Vetor3 p_ini = transformar_ponto_plataforma(jogo, inimigo->índice_plataforma_pai, inimigo->ponto_inicial);
    float raio = (inimigo->raio_deteção > 0.1f) ? inimigo->raio_deteção : 6.5f;

    Vetor3 para_jog = {
        jogo->jogador.posição.x - inimigo->posição.x,
        0.0f,
        jogo->jogador.posição.z - inimigo->posição.z
    };
    float dist_quad = vetor3_produto_interno(para_jog, para_jog);

    if (!inimigo->blindagem_ativa && dist_quad <= raio * raio &&
        valor_absoluto(jogo->jogador.posição.y - inimigo->posição.y) < 3.0f) {
        inimigo->blindagem_ativa = true;
        inimigo->temporizador_disparo = 1.8f;
        tocar_som(áudio, SOM_INTERRUPTOR);
    }

    inimigo->posição.y = p_ini.y;
    if (inimigo->blindagem_ativa) {
        inimigo->temporizador_disparo -= delta_tempo;
        if (dist_quad > 0.04f) {
            Vetor3 dir = vetor3_normalizar(para_jog);
            float vel = (inimigo->velocidade > 0.1f ? inimigo->velocidade : 2.8f) * 1.45f;
            inimigo->posição.x += dir.x * vel * delta_tempo;
            inimigo->posição.z += dir.z * vel * delta_tempo;
            inimigo->rotação.y = matemática_arco_tangente2(dir.x, dir.z);
        }
        if (inimigo->temporizador_disparo <= 0.0f) {
            detonar_inimigo_explosivo(jogo, inimigo, áudio);
        }
    }
}

static void atualizar_inimigos(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    constexpr float IMPULSO_PISAR = 13.5f;
    constexpr int PONTOS_INIMIGO  = 250;

    for (size_t i = 0; i < jogo->total_inimigos; i++) {
        Inimigo* inimigo = &jogo->inimigos[i];
        if (inimigo->derrotado) continue;

        if (inimigo->tipo == INIMIGO_TORRETA) {
            inimigo->posição = transformar_ponto_plataforma(jogo, inimigo->índice_plataforma_pai, inimigo->ponto_inicial);
            atualizar_comportamento_torreta(jogo, inimigo, áudio, delta_tempo);
        } else if (inimigo->tipo == INIMIGO_BOMBARDEIRO) {
            atualizar_comportamento_bombardeiro(jogo, inimigo, áudio, delta_tempo);
        } else if (inimigo->tipo == INIMIGO_EXPLOSIVO) {
            atualizar_comportamento_explosivo(jogo, inimigo, áudio, delta_tempo);
            if (inimigo->derrotado) continue;
        } else {
            atualizar_movimento_inimigo(jogo, inimigo, delta_tempo);
        }

        Entidade hitbox = { .posição = inimigo->posição, .tamanho = inimigo->tamanho, .rotação = inimigo->rotação };
        if (!testar_colisão_obb_jogador(jogo->jogador, hitbox).colidiu) continue;

        if (jogo->powerup_ativo == POWERUP_INVENCIBILIDADE) {
            inimigo->derrotado = true;
            jogo->pontuação += PONTOS_INIMIGO;
            emitir_partículas(jogo, inimigo->posição, (Vetor3){ 0.0f, 3.0f, 0.0f }, 16, 0xFFD166FF);
            tocar_som(áudio, SOM_DERROTAR_INIMIGO);
            continue;
        }

        float pés_jogador = jogo->jogador.posição.y - jogo->jogador.tamanho.y;
        bool pisou_por_cima = ((jogo->jogador.velocidade.y < 0.0f) &&
                               (pés_jogador >= inimigo->posição.y - 0.1f) &&
                               (inimigo->tipo != INIMIGO_ESPINHOS)) ||
                              (jogo->jogador.salto_bomba_ativo && (inimigo->tipo != INIMIGO_ESPINHOS));

        if (pisou_por_cima) {
            bool foi_salto_bomba           = jogo->jogador.salto_bomba_ativo;
            jogo->jogador.salto_bomba_ativo = false;
            jogo->jogador.velocidade.y     = foi_salto_bomba ? 15.0f : IMPULSO_PISAR;
            jogo->jogador.a_saltar         = true;
            jogo->jogador.a_planar         = false;
            jogo->jogador.saltos_restantes = saltos_aéreos_máximos(jogo->powerup_ativo);

            if (inimigo->tipo == INIMIGO_EXPLOSIVO) {
                detonar_inimigo_explosivo(jogo, inimigo, áudio);
            } else if (!foi_salto_bomba && inimigo->tipo == INIMIGO_BLINDADO && inimigo->blindagem_ativa) {
                inimigo->blindagem_ativa           = false;
                inimigo->temporizador_atordoamento = 0.55f;
                jogo->pontuação += 100;
                emitir_partículas(jogo, inimigo->posição, (Vetor3){ 0.0f, 3.5f, 0.0f }, 14, 0xADB5BDFF);
                tocar_som(áudio, SOM_ESCUDO_RICOCHETE);
            } else {
                inimigo->derrotado = true;
                jogo->pontuação += foi_salto_bomba ? (PONTOS_INIMIGO + 100) : PONTOS_INIMIGO;
                jogo->intensidade_tremor = máximo(jogo->intensidade_tremor, 0.45f);
                emitir_partículas(jogo, inimigo->posição, (Vetor3){ 0.0f, 3.5f, 0.0f }, 18, 0xFFD166FF);
                tocar_som(áudio, SOM_DERROTAR_INIMIGO);
            }
        } else if (!tratar_contacto_escudo(jogo, inimigo, áudio)) {
            aplicar_dano_jogador(jogo, áudio, inimigo->posição, false);
            return;
        }
    }
}

static void renderizar_detalhe_inimigo(
    Tela* tela,
    const Inimigo* inimigo,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    if (inimigo->tipo == INIMIGO_ESPINHOS) {
        Entidade espinho = {
            .posição = { inimigo->posição.x, inimigo->posição.y + inimigo->tamanho.y + 0.24f, inimigo->posição.z },
            .tamanho = { inimigo->tamanho.x * 0.72f, 0.26f, inimigo->tamanho.z * 0.72f },
            .rotação = inimigo->rotação,
            .cor     = 0xE0E1DDFF
        };
        desenhar_pirâmide(tela, espinho, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    } else if (inimigo->tipo == INIMIGO_BLINDADO && inimigo->blindagem_ativa) {
        Entidade capacete = {
            .posição = { inimigo->posição.x, inimigo->posição.y + inimigo->tamanho.y + 0.08f, inimigo->posição.z },
            .tamanho = { inimigo->tamanho.x * 1.12f, 0.11f, inimigo->tamanho.z * 1.12f },
            .rotação = inimigo->rotação,
            .cor     = 0xCED4DAFF
        };
        desenhar_caixa(tela, capacete, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    } else if (inimigo->tipo == INIMIGO_ESCUDO) {
        Matriz4 rot = obter_matriz_rotação(inimigo->rotação);
        Vetor3 deslocamento_escudo = { 0.0f, 0.02f, inimigo->tamanho.z + 0.10f };
        Entidade escudo = {
            .posição = vetor3_somar(inimigo->posição, rodar_local_para_mundo(deslocamento_escudo, rot)),
            .tamanho = { inimigo->tamanho.x * 1.05f, inimigo->tamanho.y * 0.92f, 0.08f },
            .rotação = inimigo->rotação,
            .cor     = 0x4CC9F0FF
        };
        desenhar_caixa(tela, escudo, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    } else if (inimigo->tipo == INIMIGO_BOMBARDEIRO) {
        Entidade hélice = {
            .posição = { inimigo->posição.x, inimigo->posição.y + inimigo->tamanho.y + 0.10f, inimigo->posição.z },
            .tamanho = { inimigo->tamanho.x * 1.65f, 0.05f, 0.14f },
            .rotação = { 0.0f, inimigo->rotação.y * 2.0f, 0.0f },
            .cor     = 0x8D99AEFF
        };
        desenhar_caixa(tela, hélice, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void renderizar_inimigos(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_inimigos; i++) {
        const Inimigo* inimigo = &jogo->inimigos[i];
        if (inimigo->derrotado) continue;

        if (inimigo->tipo == INIMIGO_TORRETA) {
            Entidade base = { .posição = inimigo->posição, .tamanho = inimigo->tamanho, .rotação = inimigo->rotação, .cor = 0x3D405BFF };
            desenhar_sombra_projetada(tela, base, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
            desenhar_prisma(tela, base, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

            Matriz4 rot = obter_matriz_rotação(inimigo->rotação);
            Vetor3 offset_cano = { 0.0f, 0.12f, inimigo->tamanho.z * 0.85f };
            Entidade cano = {
                .posição = vetor3_somar(inimigo->posição, rodar_local_para_mundo(offset_cano, rot)),
                .tamanho = { 0.16f, 0.34f, 0.16f },
                .rotação = { MEIO_PI, inimigo->rotação.y, 0.0f },
                .cor     = 0xE63946FF
            };
            desenhar_prisma(tela, cano, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
            continue;
        }

        uint32_t cor_corpo = 0x9B2226FF;
        if (inimigo->tipo == INIMIGO_SALTADOR)    cor_corpo = 0xF77F00FF;
        if (inimigo->tipo == INIMIGO_PERSEGUIDOR) cor_corpo = 0x7209B7FF;
        if (inimigo->tipo == INIMIGO_ESPINHOS)    cor_corpo = 0x3D405BFF;
        if (inimigo->tipo == INIMIGO_BLINDADO)    cor_corpo = inimigo->blindagem_ativa ? 0x4A5759FF : 0xD62828FF;
        if (inimigo->tipo == INIMIGO_ESCUDO)      cor_corpo = 0x1D3557FF;
        if (inimigo->tipo == INIMIGO_BOMBARDEIRO) cor_corpo = 0x2B2D42FF;
        if (inimigo->tipo == INIMIGO_EXPLOSIVO) {
            bool piscar = inimigo->blindagem_ativa && (matemática_seno(jogo->tempo_decorrido * 36.0f) > 0.0f);
            cor_corpo = piscar ? 0xFFFFFFFF : 0xFF5400FF;
        }

        Entidade cubo = { .posição = inimigo->posição, .tamanho = inimigo->tamanho, .rotação = inimigo->rotação, .cor = cor_corpo };
        desenhar_sombra_projetada(tela, cubo, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
        desenhar_caixa(tela, cubo, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
        renderizar_detalhe_inimigo(tela, inimigo, jogo, vista_projeção, direção_luz);
    }
}

static void atualizar_ventoinhas(EstadoJogo* jogo, float delta_tempo) {
    constexpr float VELOCIDADE_MÁX_SUBIDA = 11.5f;

    for (size_t i = 0; i < jogo->total_ventoinhas; i++) {
        Ventoinha* v = &jogo->ventoinhas[i];
        v->rotação_hélices = matemática_normalizar_ângulo(v->rotação_hélices + 14.0f * delta_tempo);
        v->temporizador_partículas += delta_tempo;

        if (v->temporizador_partículas >= 0.08f) {
            v->temporizador_partículas = 0.0f;
            float ox = (aleatório_simétrico(&jogo->semente_aleatória) * 2.0f - 1.0f) * (v->tamanho_base.x * 0.75f);
            float oz = (aleatório_simétrico(&jogo->semente_aleatória) * 2.0f - 1.0f) * (v->tamanho_base.z * 0.75f);
            Vetor3 origem = { v->posição.x + ox, v->posição.y + 0.3f, v->posição.z + oz };
            emitir_partículas(jogo, origem, (Vetor3){ 0.0f, v->altura_corrente * 0.85f, 0.0f }, 1, 0xF1FAEEFF);
        }

        Entidade zona_ar = {
            .posição = { v->posição.x, v->posição.y + v->altura_corrente * 0.5f, v->posição.z },
            .tamanho = { v->tamanho_base.x, v->altura_corrente * 0.5f, v->tamanho_base.z }
        };

        if (verificar_colisão_aabb(jogo->jogador, zona_ar)) {
            jogo->jogador.velocidade.y += v->força_ascendente * delta_tempo;
            if (jogo->jogador.velocidade.y > VELOCIDADE_MÁX_SUBIDA) {
                jogo->jogador.velocidade.y = VELOCIDADE_MÁX_SUBIDA;
            }
            jogo->jogador.no_chão = false;
            jogo->jogador.a_saltar = false;
        }
    }
}

static void renderizar_ventoinhas(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_ventoinhas; i++) {
        const Ventoinha* v = &jogo->ventoinhas[i];

        Entidade base = {
            .posição = v->posição,
            .tamanho = v->tamanho_base,
            .cor     = 0x2B2D42FF
        };
        desenhar_caixa(tela, base, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        for (int pá = 0; pá < 2; pá++) {
            float ângulo = matemática_normalizar_ângulo(v->rotação_hélices + (float)pá * (PI * 0.5f));
            Entidade hélice = {
                .posição = { v->posição.x, v->posição.y + v->tamanho_base.y + 0.08f, v->posição.z },
                .tamanho = { v->tamanho_base.x * 0.85f, 0.05f, 0.16f },
                .rotação = { 0.0f, ângulo, 0.0f },
                .cor     = 0x8D99AEFF
            };
            desenhar_caixa(tela, hélice, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
        }
    }
}

static void atualizar_interruptores(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    bool canais_ativos[MÁX_INTERRUPTORES + 1] = { false };
    float tempo_mín_canal[MÁX_INTERRUPTORES + 1] = { 0.0f };

    for (size_t i = 0; i < jogo->total_interruptores; i++) {
        Interruptor* sw = &jogo->interruptores[i];
        if (sw->tempo_restante > 0.0f) {
            sw->tempo_restante = máximo(0.0f, sw->tempo_restante - delta_tempo);
        }

        Entidade zona_botão = {
            .posição = { sw->posição.x, sw->posição.y + 0.25f, sw->posição.z },
            .tamanho = { sw->tamanho_base.x, 0.35f, sw->tamanho_base.z }
        };

        if (verificar_colisão_aabb(jogo->jogador, zona_botão)) {
            if (sw->tempo_restante <= 0.0f) {
                tocar_som(áudio, SOM_INTERRUPTOR);
                emitir_partículas(jogo, sw->posição, (Vetor3){ 0.0f, 2.0f, 0.0f }, 8, 0x00F5D4FF);
            }
            sw->tempo_restante = sw->duração_ativa;
        }

        if (sw->tempo_restante > 0.0f && sw->canal_alvo > 0 && sw->canal_alvo <= (int)MÁX_INTERRUPTORES) {
            canais_ativos[sw->canal_alvo] = true;
            if (sw->tempo_restante > tempo_mín_canal[sw->canal_alvo]) {
                tempo_mín_canal[sw->canal_alvo] = sw->tempo_restante;
            }
        }
    }

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        Entidade* plat = &jogo->plataformas[i];
        if (plat->tipo != PLATAFORMA_INTERRUPTOR || plat->canal_interruptor <= 0) continue;

        bool ativa = canais_ativos[plat->canal_interruptor];
        plat->destruída = !ativa;
        if (ativa) {
            float restante = tempo_mín_canal[plat->canal_interruptor];
            bool a_piscar = (restante < 1.5f) && (matemática_seno(jogo->tempo_decorrido * 32.0f) > 0.0f);
            plat->cor = a_piscar ? 0xFFFFFFFF : 0x00F5D4FF;
        }
    }
}

static void renderizar_interruptores(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_interruptores; i++) {
        const Interruptor* sw = &jogo->interruptores[i];
        bool ativo = sw->tempo_restante > 0.0f;

        Entidade base = {
            .posição = sw->posição,
            .tamanho = sw->tamanho_base,
            .cor     = 0x2B2D42FF
        };
        desenhar_caixa(tela, base, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        float altura_botão = ativo ? 0.04f : 0.14f;
        Entidade botão = {
            .posição = { sw->posição.x, sw->posição.y + sw->tamanho_base.y + altura_botão, sw->posição.z },
            .tamanho = { sw->tamanho_base.x * 0.65f, altura_botão, sw->tamanho_base.z * 0.65f },
            .cor     = ativo ? 0x00F5D4FF : 0xEF476FFF
        };
        desenhar_caixa(tela, botão, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static bool jogador_possui_chave(const EstadoJogo* jogo, int canal) {
    for (size_t i = 0; i < jogo->total_chaves; i++) {
        if (jogo->chaves[i].coletada && jogo->chaves[i].canal_fechadura == canal) {
            return true;
        }
    }
    return false;
}

static void atualizar_chaves_e_fechaduras(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    constexpr Vetor3 TAMANHO_CHAVE = { 0.32f, 0.32f, 0.32f };

    for (size_t i = 0; i < jogo->total_chaves; i++) {
        Chave* chave = &jogo->chaves[i];
        if (chave->coletada) continue;

        Vetor3 centro_atual = transformar_ponto_plataforma(jogo, chave->índice_plataforma_pai, chave->posição_base);
        chave->rotação.y = matemática_normalizar_ângulo(chave->rotação.y + 2.4f * delta_tempo);
        chave->posição   = centro_atual;
        chave->posição.y += 0.16f * matemática_seno(jogo->tempo_decorrido * 3.2f + (float)i);

        Entidade hitbox = { .posição = chave->posição, .tamanho = TAMANHO_CHAVE };
        if (verificar_colisão_aabb(jogo->jogador, hitbox)) {
            chave->coletada = true;
            emitir_partículas(jogo, chave->posição, (Vetor3){ 0.0f, 2.5f, 0.0f }, 12, chave->cor);
            tocar_som(áudio, SOM_CHAVE);
        }
    }

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        Entidade* plat = &jogo->plataformas[i];
        if (plat->tipo != PLATAFORMA_FECHADURA || jogo->fechaduras_abertas[i]) continue;

        if (!jogador_possui_chave(jogo, plat->canal_fechadura)) continue;

        Entidade zona_abertura = {
            .posição = plat->posição,
            .tamanho = { plat->tamanho.x + 0.65f, plat->tamanho.y + 0.65f, plat->tamanho.z + 0.65f }
        };

        if (verificar_colisão_aabb(jogo->jogador, zona_abertura)) {
            plat->destruída = true;
            jogo->fechaduras_abertas[i] = true;
            emitir_partículas(jogo, plat->posição, (Vetor3){ 0.0f, 3.0f, 0.0f }, 18, plat->cor);
            tocar_som(áudio, SOM_FECHADURA);
        }
    }
}

static void renderizar_chaves(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_chaves; i++) {
        const Chave* chave = &jogo->chaves[i];
        if (chave->coletada) continue;

        Entidade anel = {
            .posição = { chave->posição.x, chave->posição.y + 0.14f, chave->posição.z },
            .tamanho = { 0.18f, 0.18f, 0.07f },
            .rotação = chave->rotação,
            .cor     = chave->cor
        };
        desenhar_sombra_projetada(tela, anel, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
        desenhar_caixa(tela, anel, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        Entidade haste = {
            .posição = { chave->posição.x, chave->posição.y - 0.12f, chave->posição.z },
            .tamanho = { 0.06f, 0.16f, 0.06f },
            .rotação = chave->rotação,
            .cor     = chave->cor
        };
        desenhar_caixa(tela, haste, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void atualizar_pontos_controlo(EstadoJogo* jogo, SistemaÁudio* áudio) {
    constexpr Vetor3 TAMANHO_ZONA = { 0.85f, 1.3f, 0.85f };

    for (size_t i = 0; i < jogo->total_pontos_controlo; i++) {
        PontoControlo* pc = &jogo->pontos_controlo[i];
        if (pc->ativado) continue;

        Entidade hitbox = {
            .posição = { pc->posição.x, pc->posição.y + 0.8f, pc->posição.z },
            .tamanho = TAMANHO_ZONA
        };

        if (verificar_colisão_aabb(jogo->jogador, hitbox)) {
            pc->ativado = true;
            jogo->posição_inicial_jogador = pc->posição_renascimento;
            jogo->pontuação_guardada = jogo->pontuação;
            for (size_t c = 0; c < jogo->total_colecionáveis; c++) {
                jogo->colecionáveis_guardados[c] = jogo->colecionáveis[c].coletado;
            }
            for (size_t k = 0; k < jogo->total_chaves; k++) {
                jogo->chaves_guardadas[k] = jogo->chaves[k].coletada;
            }
            for (size_t p = 0; p < jogo->total_plataformas; p++) {
                jogo->fechaduras_guardadas[p] = jogo->fechaduras_abertas[p];
            }
            emitir_partículas(jogo, hitbox.posição, (Vetor3){ 0.0f, 2.5f, 0.0f }, 14, 0x06D6A0FF);
            tocar_som(áudio, SOM_PONTO_CONTROLO);
        }
    }
}

static void renderizar_pontos_controlo(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_pontos_controlo; i++) {
        const PontoControlo* pc = &jogo->pontos_controlo[i];

        Entidade base = {
            .posição = pc->posição,
            .tamanho = { 0.55f, 0.12f, 0.55f },
            .cor     = 0x2B2D42FF
        };
        desenhar_caixa(tela, base, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        Entidade mastro = {
            .posição = { pc->posição.x, pc->posição.y + 0.85f, pc->posição.z },
            .tamanho = { 0.08f, 0.75f, 0.08f },
            .cor     = 0x8D99AEFF
        };
        desenhar_caixa(tela, mastro, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        float ondulação = pc->ativado ? matemática_seno(jogo->tempo_decorrido * 5.0f) * 0.12f : 0.0f;
        Entidade bandeira = {
            .posição = { pc->posição.x + 0.32f, pc->posição.y + 1.32f, pc->posição.z },
            .tamanho = { 0.28f, 0.20f, 0.05f },
            .rotação = { 0.0f, ondulação, 0.0f },
            .cor     = pc->ativado ? 0x06D6A0FF : 0xEF476FFF
        };
        desenhar_caixa(tela, bandeira, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void disparar_projétil(EstadoJogo* jogo, const Canhão* canhão) {
    Vetor3 dir = vetor3_normalizar(canhão->direção_disparo);
    Vetor3 boca = vetor3_somar(canhão->posição, vetor3_escalar(dir, 0.7f));

    for (size_t i = 0; i < MÁX_PROJÉTEIS; i++) {
        if (!jogo->projéteis[i].ativo) {
            jogo->projéteis[i] = (Projétil){
                .posição        = boca,
                .velocidade     = vetor3_escalar(dir, canhão->velocidade_projétil),
                .tempo_restante = canhão->duração_projétil,
                .ativo          = true
            };
            emitir_partículas(jogo, boca, vetor3_escalar(dir, 2.0f), 6, 0xFF9F1CFF);
            return;
        }
    }
}

static void atualizar_canhões_e_projéteis(EstadoJogo* jogo, SistemaÁudio* áudio, float delta_tempo) {
    constexpr float ALCANCE_SOM_CANHÃO = 28.0f;

    for (size_t i = 0; i < jogo->total_canhões; i++) {
        Canhão* c = &jogo->canhões[i];
        c->temporizador -= delta_tempo;
        if (c->temporizador <= 0.0f) {
            c->temporizador += c->intervalo_disparo;
            disparar_projétil(jogo, c);
            tocar_som_posicional(áudio, SOM_DISPARO_CANHÃO, c->posição, jogo->jogador.posição, ALCANCE_SOM_CANHÃO);
        }
    }

    constexpr Vetor3 TAMANHO_PROJÉTIL = { 0.28f, 0.28f, 0.28f };
    float rot = matemática_normalizar_ângulo(jogo->tempo_decorrido * 6.0f);

    for (size_t i = 0; i < MÁX_PROJÉTEIS; i++) {
        Projétil* p = &jogo->projéteis[i];
        if (!p->ativo) continue;

        p->posição = vetor3_somar(p->posição, vetor3_escalar(p->velocidade, delta_tempo));
        p->tempo_restante -= delta_tempo;
        if (p->tempo_restante <= 0.0f) {
            p->ativo = false;
            continue;
        }

        Entidade hitbox = {
            .posição = p->posição,
            .tamanho = TAMANHO_PROJÉTIL,
            .rotação = { rot, rot, 0.0f }
        };

        for (size_t j = 0; j < jogo->total_plataformas; j++) {
            if (!jogo->plataformas[j].destruída && testar_colisão_obb_jogador(hitbox, jogo->plataformas[j]).colidiu) {
                p->ativo = false;
                emitir_partículas(jogo, p->posição, (Vetor3){ 0.0f, 1.0f, 0.0f }, 5, 0xFF595EFF);
                break;
            }
        }

        if (p->ativo && testar_colisão_obb_jogador(jogo->jogador, hitbox).colidiu) {
            p->ativo = false;
            if (jogo->powerup_ativo == POWERUP_INVENCIBILIDADE) {
                emitir_partículas(jogo, p->posição, (Vetor3){ 0.0f, 2.0f, 0.0f }, 8, 0xFFD166FF);
                tocar_som(áudio, SOM_ESCUDO_RICOCHETE);
            } else {
                aplicar_dano_jogador(jogo, áudio, p->posição, false);
                return;
            }
        }
    }
}

static void renderizar_canhões_e_projéteis(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    for (size_t i = 0; i < jogo->total_canhões; i++) {
        const Canhão* c = &jogo->canhões[i];
        Vetor3 dir = vetor3_normalizar(c->direção_disparo);
        float guinada = matemática_arco_tangente2(dir.x, dir.z);

        Entidade torre = {
            .posição = c->posição,
            .tamanho = { 0.58f, 0.55f, 0.58f },
            .cor     = 0x2B2D42FF
        };
        desenhar_prisma(tela, torre, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        Entidade cano = {
            .posição = vetor3_somar(c->posição, vetor3_escalar(dir, 0.45f)),
            .tamanho = { 0.25f, 0.45f, 0.25f },
            .rotação = { MEIO_PI, guinada, 0.0f },
            .cor     = 0x5C677DFF
        };
        desenhar_prisma(tela, cano, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }

    float rot = matemática_normalizar_ângulo(jogo->tempo_decorrido * 6.0f);
    for (size_t i = 0; i < MÁX_PROJÉTEIS; i++) {
        const Projétil* p = &jogo->projéteis[i];
        if (!p->ativo) continue;

        Entidade proj = {
            .posição = p->posição,
            .tamanho = { 0.30f, 0.30f, 0.30f },
            .rotação = { rot, rot, 0.0f },
            .cor     = 0xFF595EFF
        };
        desenhar_octaedro(tela, proj, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

void inicializar_nível(EstadoJogo* jogo, int largura_tela, int altura_tela) {
    jogo->semente_aleatória = 0x9E3779B9u;
    jogo->pontuação = 0;
    jogo->nível_selecionado_menu = 0;
    jogo->fase_atual = FASE_MENU;

    carregar_nível(jogo, 0);

    jogo->câmara = (Câmara){
        .posição          = { 0.0f, 5.0f, -8.0f },
        .guinada          = 0.0f,
        .arfagem          = -0.45f,
        .campo_visão      = PI / 3.0f,
        .campo_visão_base = PI / 3.0f,
        .plano_próximo    = 0.1f,
        .plano_distante   = 100.0f,
        .distância        = 8.5f
    };

    jogo->projeção = matriz4_projeção_perspetiva(
        jogo->câmara.campo_visão,
        (float)largura_tela / (float)altura_tela,
        jogo->câmara.plano_próximo,
        jogo->câmara.plano_distante
    );

    jogo->tempo_decorrido = 0.0f;
}

static void atualizar_cena_fundo(EstadoJogo* jogo, float delta_tempo) {
    jogo->tempo_decorrido += delta_tempo;
    if (jogo->fase_atual == FASE_MENU || jogo->fase_atual == FASE_VITÓRIA) {
        jogo->câmara.guinada = matemática_normalizar_ângulo(jogo->câmara.guinada + 0.35f * delta_tempo);
        atualizar_câmara(&jogo->câmara, jogo->jogador, POWERUP_NENHUM, delta_tempo);
    }
    jogo->objetivo.rotação.y = matemática_normalizar_ângulo(jogo->objetivo.rotação.y + 1.8f * delta_tempo);
    jogo->objetivo.rotação.x = matemática_normalizar_ângulo(jogo->objetivo.rotação.x + 0.9f * delta_tempo);
}

void carregar_nível(EstadoJogo* jogo, size_t índice_nível) {
    jogo->nível_atual = índice_nível % TOTAL_NÍVEIS;
    const DefiniçãoNível* def = TABELA_NÍVEIS[jogo->nível_atual];

    jogo->powerup_ativo          = POWERUP_NENHUM;
    jogo->tempo_powerup_restante = 0.0f;
    jogo->duração_powerup_total  = 0.0f;
    jogo->total_powerups         = def->total_powerups;
    for (size_t i = 0; i < def->total_powerups; i++) {
        jogo->powerups[i] = def->powerups[i];
        jogo->powerups[i].posição = def->powerups[i].posição_base;
        jogo->powerups[i].coletado = false;
    }

    jogo->posição_inicial_jogador = def->posição_inicial;
    jogo->cor_céu = def->cor_céu;
    jogo->pontuação_guardada = jogo->pontuação;
    jogo->vidas = VIDAS_INICIAIS;
    jogo->tempo_invulnerável = 0.0f;
    jogo->tempo_nível = 0.0f;

    for (size_t i = 0; i < MÁX_COLECIONÁVEIS; i++) {
        jogo->colecionáveis_guardados[i] = false;
    }
    for (size_t i = 0; i < MÁX_CHAVES; i++) {
        jogo->chaves_guardadas[i] = false;
    }
    for (size_t i = 0; i < MÁX_PLATAFORMAS; i++) {
        jogo->fechaduras_abertas[i] = false;
        jogo->fechaduras_guardadas[i] = false;
    }

    jogo->total_pontos_controlo = def->total_pontos_controlo;
    for (size_t i = 0; i < def->total_pontos_controlo; i++) {
        jogo->pontos_controlo[i] = def->pontos_controlo[i];
        jogo->pontos_controlo[i].ativado = false;
    }

    jogo->jogador = (Entidade){
        .posição          = def->posição_inicial,
        .tamanho          = { 0.5f, 0.5f, 0.5f },
        .cor              = 0xE63946FF,
        .saltos_restantes = 1,
        .escala_visual    = { 1.0f, 1.0f, 1.0f }
    };

    jogo->objetivo = (Entidade){
        .posição = def->posição_objetivo,
        .tamanho = { 0.6f, 0.6f, 0.6f },
        .cor     = 0xFFD166FF
    };

    jogo->total_plataformas = def->total_plataformas;
    for (size_t i = 0; i < def->total_plataformas; i++) {
        jogo->plataformas[i] = def->plataformas[i];
        if (jogo->plataformas[i].posição.x == 0.0f &&
            jogo->plataformas[i].posição.y == 0.0f &&
            jogo->plataformas[i].posição.z == 0.0f) {
            jogo->plataformas[i].posição = jogo->plataformas[i].posição_base;
        }
    }

    jogo->total_ventoinhas = def->total_ventoinhas;
    for (size_t i = 0; i < def->total_ventoinhas; i++) {
        jogo->ventoinhas[i] = def->ventoinhas[i];
    }

    jogo->total_tirolesas = def->total_tirolesas;
    for (size_t i = 0; i < def->total_tirolesas; i++) {
        jogo->tirolesas[i] = def->tirolesas[i];
    }

    jogo->total_ganchos = def->total_ganchos;
    for (size_t i = 0; i < def->total_ganchos; i++) {
        jogo->ganchos[i] = def->ganchos[i];
    }

    for (size_t i = 0; i < MÁX_PARTÍCULAS; i++) {
        jogo->partículas[i].ativa = false;
    }

    reiniciar_entidades_nível(jogo, true);
}

static void atualizar_animação_jogador(
    Entidade* jogador,
    bool estava_no_chão,
    int saltos_antes,
    float velocidade_y_antes,
    float delta_tempo
) {
    float vel_horiz_quad = jogador->velocidade.x * jogador->velocidade.x +
                           jogador->velocidade.z * jogador->velocidade.z;
    float vel_horiz = raiz_quadrada(vel_horiz_quad);

    if (vel_horiz > 0.25f) {
        float alvo_guinada = matemática_arco_tangente2(jogador->velocidade.x, jogador->velocidade.z);
        float diff = matemática_normalizar_ângulo(alvo_guinada - jogador->guinada_visual);
        float fator_rot = limitar(14.0f * delta_tempo, 0.0f, 1.0f);
        jogador->guinada_visual = matemática_normalizar_ângulo(jogador->guinada_visual + diff * fator_rot);
    }

    if (jogador->no_chão && vel_horiz > 0.35f) {
        jogador->fase_corrida += vel_horiz * 2.4f * delta_tempo;
    } else {
        jogador->fase_corrida = 0.0f;
    }

    bool saltou_agora = (estava_no_chão && !jogador->no_chão && jogador->velocidade.y > 2.0f) ||
                        (saltos_antes > 0 && jogador->saltos_restantes == 0 && !jogador->no_chão);
    bool aterrou_agora = (!estava_no_chão && jogador->no_chão && velocidade_y_antes < -2.5f);

    if (saltou_agora) {
        float esticar = (jogador->velocidade.y > 13.5f) ? 1.52f : 1.34f;
        float estreitar = (jogador->velocidade.y > 13.5f) ? 0.68f : 0.76f;
        jogador->escala_visual = (Vetor3){ estreitar, esticar, estreitar };
    } else if (aterrou_agora) {
        float impacto = limitar(valor_absoluto(velocidade_y_antes) / 22.0f, 0.15f, 1.25f);
        jogador->escala_visual = (Vetor3){
            1.0f + 0.36f * impacto,
            máximo(0.45f, 1.0f - 0.34f * impacto),
            1.0f + 0.36f * impacto
        };
    }

    float alvo_y = 1.0f;
    if (jogador->salto_bomba_ativo) {
        alvo_y = (jogador->tempo_preparação_salto_bomba > 0.0f) ? 1.22f : 1.42f;
    } else if (jogador->agachado) {
        alvo_y = 0.88f - 0.10f * limitar(jogador->tempo_agachado / 0.25f, 0.0f, 1.0f);
    } else if (jogador->a_planar) {
        alvo_y = 0.72f + 0.05f * matemática_seno(jogador->fase_corrida + 10.0f);
    } else if (!jogador->no_chão) {
        alvo_y = 1.0f + limitar(valor_absoluto(jogador->velocidade.y) * 0.016f, 0.0f, 0.24f);
    } else if (vel_horiz > 0.35f) {
        alvo_y = 1.0f + 0.07f * valor_absoluto(matemática_seno(jogador->fase_corrida));
    }

    float inv_raiz_y = inverso_raiz_quadrada(alvo_y);
    float suavização = limitar(15.0f * delta_tempo, 0.0f, 1.0f);

    jogador->escala_visual.x += (inv_raiz_y - jogador->escala_visual.x) * suavização;
    jogador->escala_visual.y += (alvo_y     - jogador->escala_visual.y) * suavização;
    jogador->escala_visual.z += (inv_raiz_y - jogador->escala_visual.z) * suavização;

    if (jogador->salto_bomba_ativo && jogador->tempo_preparação_salto_bomba > 0.0f) {
        jogador->rotação.x = matemática_normalizar_ângulo(jogador->rotação.x + 36.0f * delta_tempo);
        jogador->rotação.y = jogador->guinada_visual;
        jogador->rotação.z = 0.0f;
        return;
    }

    float inclinação_frente = limitar(vel_horiz * 0.028f, 0.0f, 0.22f);
    if (!jogador->no_chão) {
        inclinação_frente += limitar(jogador->velocidade.y * 0.012f, -0.18f, 0.18f);
    }
    float balanço_lateral = jogador->no_chão ? (matemática_seno(jogador->fase_corrida) * 0.08f) : 0.0f;

    jogador->rotação.x += (inclinação_frente - jogador->rotação.x) * suavização;
    jogador->rotação.y  = jogador->guinada_visual;
    jogador->rotação.z += (balanço_lateral   - jogador->rotação.z) * suavização;
}

static void renderizar_jogador(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    bool jogador_visível = (jogo->tempo_invulnerável <= 0.0f) ||
                           (matemática_seno(jogo->tempo_decorrido * 38.0f) > 0.0f);
    if (!jogador_visível) return;

    const Entidade* jog = &jogo->jogador;
    Vetor3 escala = (jog->escala_visual.y > 0.01f) ? jog->escala_visual : (Vetor3){ 1.0f, 1.0f, 1.0f };

    Vetor3 tamanho_visual = {
        jog->tamanho.x * escala.x,
        jog->tamanho.y * escala.y,
        jog->tamanho.z * escala.z
    };

    float sinal = jog->gravidade_invertida ? -1.0f : 1.0f;
    float ajuste_base_y = (tamanho_visual.y - jog->tamanho.y) * sinal;
    Entidade corpo_visual = *jog;
    corpo_visual.posição.y += ajuste_base_y;
    corpo_visual.tamanho    = tamanho_visual;
    if (jog->gravidade_invertida) {
        corpo_visual.rotação.z = matemática_normalizar_ângulo(corpo_visual.rotação.z + PI);
    }

    bool a_expirar = (jogo->powerup_ativo != POWERUP_NENHUM) &&
                     (jogo->tempo_powerup_restante < 2.0f) &&
                     (matemática_seno(jogo->tempo_decorrido * 30.0f) > 0.0f);

    if (jogo->powerup_ativo != POWERUP_NENHUM && !a_expirar) {
        corpo_visual.cor = obter_cor_powerup(jogo->powerup_ativo);
    }

    desenhar_caixa(tela, corpo_visual, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

    Matriz4 rot = obter_matriz_rotação(corpo_visual.rotação);
    Vetor3 offset_visor_local = {
        0.0f,
        tamanho_visual.y * 0.25f,
        tamanho_visual.z + 0.02f
    };
    Entidade visor = {
        .posição = vetor3_somar(corpo_visual.posição, rodar_local_para_mundo(offset_visor_local, rot)),
        .tamanho = { tamanho_visual.x * 0.62f, tamanho_visual.y * 0.22f, 0.06f },
        .rotação = corpo_visual.rotação,
        .cor     = 0xF1FAEEFF
    };
    desenhar_caixa(tela, visor, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
}

static void atualizar_parâmetros_música(const EstadoJogo* jogo, SistemaÁudio* áudio) {
    if (!áudio) return;

    áudio->tema_musical = jogo->nível_atual;
    áudio->multiplicador_andamento = 1.0f;

    float corte_alvo      = 0.85f;
    float percussão_alvo  = 0.80f;

    if (jogo->fase_atual != FASE_A_JOGAR) {
        corte_alvo     = 0.22f;
        percussão_alvo = 0.30f;
    } else if (jogo->jogador.na_água) {
        corte_alvo     = 0.08f;
        percussão_alvo = 0.35f;
    } else if (jogo->powerup_ativo != POWERUP_NENHUM) {
        corte_alvo     = 1.0f;
        percussão_alvo = 1.15f;
        áudio->multiplicador_andamento = (jogo->powerup_ativo == POWERUP_VELOCIDADE) ? 1.18f : 1.08f;
    }

    for (size_t i = 0; i < jogo->total_interruptores; i++) {
        float restante = jogo->interruptores[i].tempo_restante;
        if (restante > 0.0f) {
            float urgência = (restante < 2.0f) ? 1.32f : 1.15f;
            if (urgência > áudio->multiplicador_andamento) {
                áudio->multiplicador_andamento = urgência;
            }
            percussão_alvo = máximo(percussão_alvo, 1.10f);
        }
    }

    áudio->corte_filtro_música   += (corte_alvo     - áudio->corte_filtro_música)   * 0.08f;
    áudio->intensidade_percussão += (percussão_alvo - áudio->intensidade_percussão) * 0.08f;
}

static bool texto_igual(const char* a, const char* b) {
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

static bool ler_próximo_token(const char** cursor, char* saída, size_t capacidade) {
    const char* p = *cursor;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
        p++;
    }
    if (*p == '\0') {
        *cursor = p;
        return false;
    }

    size_t i = 0;
    while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
        if (i + 1 < capacidade) {
            saída[i++] = *p;
        }
        p++;
    }
    saída[i] = '\0';
    *cursor = p;
    return true;
}

static float ler_token_float(const char** cursor) {
    char tok[32];
    if (!ler_próximo_token(cursor, tok, sizeof(tok))) return 0.0f;

    size_t i = 0;
    float sinal = 1.0f;
    if (tok[i] == '-') { sinal = -1.0f; i++; }
    else if (tok[i] == '+') { i++; }

    float resultado = 0.0f;
    while (tok[i] >= '0' && tok[i] <= '9') {
        resultado = resultado * 10.0f + (float)(tok[i] - '0');
        i++;
    }

    if (tok[i] == '.') {
        i++;
        float divisor = 10.0f;
        while (tok[i] >= '0' && tok[i] <= '9') {
            resultado += (float)(tok[i] - '0') / divisor;
            divisor *= 10.0f;
            i++;
        }
    }
    return resultado * sinal;
}

static int ler_token_int(const char** cursor) {
    return (int)ler_token_float(cursor);
}

static uint32_t ler_token_hex(const char** cursor) {
    char tok[32];
    if (!ler_próximo_token(cursor, tok, sizeof(tok))) return 0xFFFFFFFFu;

    size_t i = 0;
    if (tok[0] == '0' && (tok[1] == 'x' || tok[1] == 'X')) i = 2;

    uint32_t valor = 0;
    while (tok[i] != '\0') {
        char c = tok[i++];
        uint32_t dígito = 0;
        if (c >= '0' && c <= '9') dígito = (uint32_t)(c - '0');
        else if (c >= 'A' && c <= 'F') dígito = (uint32_t)(c - 'A' + 10);
        else if (c >= 'a' && c <= 'f') dígito = (uint32_t)(c - 'a' + 10);
        else break;
        valor = (valor << 4) | dígito;
    }
    return valor;
}

static Vetor3 ler_token_vetor3(const char** cursor) {
    Vetor3 v = { 0 };
    v.x = ler_token_float(cursor);
    v.y = ler_token_float(cursor);
    v.z = ler_token_float(cursor);
    return v;
}

static void interpretar_token_nível(const char* tag, const char** cursor, DefiniçãoNível* def) {
    if (texto_igual(tag, "INI")) {
        def->posição_inicial = ler_token_vetor3(cursor);
    } else if (texto_igual(tag, "OBJ")) {
        def->posição_objetivo = ler_token_vetor3(cursor);
    } else if (texto_igual(tag, "CEU")) {
        def->cor_céu = ler_token_hex(cursor);
    } else if (texto_igual(tag, "PLT") && def->total_plataformas < MÁX_PLATAFORMAS) {
        Entidade p = { .tipo = (TipoPlataforma)ler_token_int(cursor) };
        p.posição = ler_token_vetor3(cursor);
        p.posição_base = p.posição;
        p.tamanho = ler_token_vetor3(cursor);
        p.rotação = ler_token_vetor3(cursor);
        p.cor = ler_token_hex(cursor);
        p.duração_visível = ler_token_float(cursor);
        p.duração_oculta = ler_token_float(cursor);
        p.canal_interruptor = ler_token_int(cursor);
        p.canal_fechadura = ler_token_int(cursor);
        p.destruída = (p.tipo == PLATAFORMA_INTERRUPTOR);
        def->plataformas[def->total_plataformas++] = p;
    } else if (texto_igual(tag, "COL") && def->total_colecionáveis < MÁX_COLECIONÁVEIS) {
        Colecionável c = { .posição_base = ler_token_vetor3(cursor) };
        c.valor_pontos = ler_token_int(cursor);
        def->colecionáveis[def->total_colecionáveis++] = c;
    } else if (texto_igual(tag, "INM") && def->total_inimigos < MÁX_INIMIGOS) {
        Inimigo in = { .tipo = (TipoInimigo)ler_token_int(cursor), .direção = 1 };
        in.ponto_inicial = ler_token_vetor3(cursor);
        in.ponto_final = ler_token_vetor3(cursor);
        in.tamanho = ler_token_vetor3(cursor);
        in.velocidade = ler_token_float(cursor);
        in.raio_deteção = ler_token_float(cursor);
        in.intervalo_disparo = ler_token_float(cursor);
        def->inimigos[def->total_inimigos++] = in;
    } else if (texto_igual(tag, "PWR") && def->total_powerups < MÁX_POWERUPS) {
        PowerUp pu = { .tipo = (TipoPowerUp)ler_token_int(cursor) };
        pu.posição_base = ler_token_vetor3(cursor);
        pu.duração_efeito = ler_token_float(cursor);
        def->powerups[def->total_powerups++] = pu;
    } else if (texto_igual(tag, "CHV") && def->total_chaves < MÁX_CHAVES) {
        Chave ch = { .posição_base = ler_token_vetor3(cursor) };
        ch.canal_fechadura = ler_token_int(cursor);
        ch.cor = ler_token_hex(cursor);
        def->chaves[def->total_chaves++] = ch;
    } else if (texto_igual(tag, "VNT") && def->total_ventoinhas < MÁX_VENTOINHAS) {
        Ventoinha v = { .posição = ler_token_vetor3(cursor) };
        v.tamanho_base = ler_token_vetor3(cursor);
        v.altura_corrente = ler_token_float(cursor);
        v.força_ascendente = ler_token_float(cursor);
        def->ventoinhas[def->total_ventoinhas++] = v;
    } else if (texto_igual(tag, "INT") && def->total_interruptores < MÁX_INTERRUPTORES) {
        Interruptor sw = { .posição = ler_token_vetor3(cursor) };
        sw.tamanho_base = ler_token_vetor3(cursor);
        sw.canal_alvo = ler_token_int(cursor);
        sw.duração_ativa = ler_token_float(cursor);
        def->interruptores[def->total_interruptores++] = sw;
    } else if (texto_igual(tag, "CNH") && def->total_canhões < MÁX_CANHÕES) {
        Canhão c = { .posição = ler_token_vetor3(cursor) };
        c.direção_disparo = ler_token_vetor3(cursor);
        c.intervalo_disparo = ler_token_float(cursor);
        c.velocidade_projétil = ler_token_float(cursor);
        c.duração_projétil = ler_token_float(cursor);
        def->canhões[def->total_canhões++] = c;
    } else if (texto_igual(tag, "PTC") && def->total_pontos_controlo < MÁX_PONTOS_CONTROLO) {
        PontoControlo pc = { .posição = ler_token_vetor3(cursor) };
        pc.posição_renascimento = ler_token_vetor3(cursor);
        def->pontos_controlo[def->total_pontos_controlo++] = pc;
    } else if (texto_igual(tag, "TRL") && def->total_tirolesas < MÁX_TIROLESAS) {
        Tirolesa tir = { .ponto_inicial = ler_token_vetor3(cursor) };
        tir.ponto_final = ler_token_vetor3(cursor);
        tir.velocidade = ler_token_float(cursor);
        tir.cor = ler_token_hex(cursor);
        def->tirolesas[def->total_tirolesas++] = tir;
    } else if (texto_igual(tag, "GNC") && def->total_ganchos < MÁX_GANCHOS) {
        Gancho g = { .posição = ler_token_vetor3(cursor) };
        g.alcance = ler_token_float(cursor);
        g.cor = ler_token_hex(cursor);
        def->ganchos[def->total_ganchos++] = g;
    }
}

static size_t escrever_texto_buffer(char* destino, size_t capacidade, size_t pos, const char* texto) {
    if (!destino || capacidade == 0 || !texto) {
        return pos;
    }

    size_t limite = capacidade - 1;
    if (pos >= limite) {
        destino[limite] = '\0';
        return limite;
    }

    for (size_t i = 0; texto[i] != '\0' && pos < limite; i++) {
        destino[pos++] = texto[i];
    }

    destino[pos] = '\0';
    return pos;
}

static size_t escrever_inteiro_buffer(char* destino, size_t capacidade, size_t pos, int valor) {
    char temp[16];
    size_t n = 0;
    unsigned int abs_val = (valor < 0) ? (unsigned int)(-(valor + 1)) + 1u : (unsigned int)valor;

    if (valor < 0) {
        pos = escrever_texto_buffer(destino, capacidade, pos, "-");
    }
    do {
        temp[n++] = (char)('0' + (abs_val % 10u));
        abs_val /= 10u;
    } while (abs_val > 0u && n < sizeof(temp));

    while (n > 0) {
        char ch[2] = { temp[--n], '\0' };
        pos = escrever_texto_buffer(destino, capacidade, pos, ch);
    }
    return pos;
}

static size_t escrever_float_buffer(char* destino, size_t capacidade, size_t pos, float valor) {
    if (valor < 0.0f) {
        pos = escrever_texto_buffer(destino, capacidade, pos, "-");
        valor = -valor;
    }
    int inteiro = (int)valor;
    int centésimas = (int)((valor - (float)inteiro) * 100.0f + 0.5f);
    if (centésimas >= 100) {
        inteiro++;
        centésimas -= 100;
    }

    pos = escrever_inteiro_buffer(destino, capacidade, pos, inteiro);
    pos = escrever_texto_buffer(destino, capacidade, pos, ".");
    if (centésimas < 10) {
        pos = escrever_texto_buffer(destino, capacidade, pos, "0");
    }
    pos = escrever_inteiro_buffer(destino, capacidade, pos, centésimas);
    return escrever_texto_buffer(destino, capacidade, pos, "f");
}

static size_t escrever_linha_vetor3_texto(char* buf, size_t cap, size_t pos, Vetor3 v) {
    pos = escrever_texto_buffer(buf, cap, pos, " ");
    pos = escrever_float_buffer(buf, cap, pos, v.x);
    if (pos > 0 && buf[pos - 1] == 'f') pos--;
    pos = escrever_texto_buffer(buf, cap, pos, " ");
    pos = escrever_float_buffer(buf, cap, pos, v.y);
    if (pos > 0 && buf[pos - 1] == 'f') pos--;
    pos = escrever_texto_buffer(buf, cap, pos, " ");
    pos = escrever_float_buffer(buf, cap, pos, v.z);
    if (pos > 0 && buf[pos - 1] == 'f') pos--;
    return pos;
}

static size_t escrever_float_limpo(char* buf, size_t cap, size_t pos, float v) {
    pos = escrever_texto_buffer(buf, cap, pos, " ");
    pos = escrever_float_buffer(buf, cap, pos, v);
    if (pos > 0 && buf[pos - 1] == 'f') {
        pos--;
        buf[pos] = '\0';
    }
    return pos;
}

static size_t escrever_cor_hex_buffer(char* destino, size_t capacidade, size_t pos, uint32_t cor) {
    static constexpr char HEX[] = "0123456789ABCDEF";
    char texto[11] = { '0', 'x', 0, 0, 0, 0, 0, 0, 0, 0, '\0' };

    for (int i = 0; i < 8; i++) {
        uint32_t nibble = (cor >> ((7 - i) * 4)) & 0xFu;
        texto[2 + i] = HEX[nibble];
    }
    return escrever_texto_buffer(destino, capacidade, pos, texto);
}

static size_t gravar_secção_plataformas_e_itens(char* buf, size_t cap, size_t pos, const EstadoJogo* jogo) {
    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        const Entidade* p = &jogo->plataformas[i];
        Vetor3 p_pos = (p->posição_base.x != 0.0f || p->posição_base.y != 0.0f || p->posição_base.z != 0.0f) ? p->posição_base : p->posição;
        pos = escrever_texto_buffer(buf, cap, pos, "PLT ");
        pos = escrever_inteiro_buffer(buf, cap, pos, (int)p->tipo);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, p_pos);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, p->tamanho);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, p->rotação);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, p->cor);
        pos = escrever_float_limpo(buf, cap, pos, p->duração_visível);
        pos = escrever_float_limpo(buf, cap, pos, p->duração_oculta);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_inteiro_buffer(buf, cap, pos, p->canal_interruptor);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_inteiro_buffer(buf, cap, pos, p->canal_fechadura);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_colecionáveis; i++) {
        pos = escrever_texto_buffer(buf, cap, pos, "COL");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, jogo->colecionáveis[i].posição_base);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_inteiro_buffer(buf, cap, pos, jogo->colecionáveis[i].valor_pontos);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_powerups; i++) {
        pos = escrever_texto_buffer(buf, cap, pos, "PWR ");
        pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->powerups[i].tipo);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, jogo->powerups[i].posição_base);
        pos = escrever_float_limpo(buf, cap, pos, jogo->powerups[i].duração_efeito);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    return pos;
}

static size_t gravar_secção_ameaças_e_mecanismos(char* buf, size_t cap, size_t pos, const EstadoJogo* jogo) {
    for (size_t i = 0; i < jogo->total_inimigos; i++) {
        const Inimigo* in = &jogo->inimigos[i];
        pos = escrever_texto_buffer(buf, cap, pos, "INM ");
        pos = escrever_inteiro_buffer(buf, cap, pos, (int)in->tipo);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, in->ponto_inicial);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, in->ponto_final);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, in->tamanho);
        pos = escrever_float_limpo(buf, cap, pos, in->velocidade);
        pos = escrever_float_limpo(buf, cap, pos, in->raio_deteção);
        pos = escrever_float_limpo(buf, cap, pos, in->intervalo_disparo);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_chaves; i++) {
        pos = escrever_texto_buffer(buf, cap, pos, "CHV");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, jogo->chaves[i].posição_base);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_inteiro_buffer(buf, cap, pos, jogo->chaves[i].canal_fechadura);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, jogo->chaves[i].cor);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_ventoinhas; i++) {
        const Ventoinha* v = &jogo->ventoinhas[i];
        pos = escrever_texto_buffer(buf, cap, pos, "VNT");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, v->posição);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, v->tamanho_base);
        pos = escrever_float_limpo(buf, cap, pos, v->altura_corrente);
        pos = escrever_float_limpo(buf, cap, pos, v->força_ascendente);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_interruptores; i++) {
        const Interruptor* sw = &jogo->interruptores[i];
        pos = escrever_texto_buffer(buf, cap, pos, "INT");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, sw->posição);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, sw->tamanho_base);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_inteiro_buffer(buf, cap, pos, sw->canal_alvo);
        pos = escrever_float_limpo(buf, cap, pos, sw->duração_ativa);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_canhões; i++) {
        const Canhão* c = &jogo->canhões[i];
        pos = escrever_texto_buffer(buf, cap, pos, "CNH");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, c->posição);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, c->direção_disparo);
        pos = escrever_float_limpo(buf, cap, pos, c->intervalo_disparo);
        pos = escrever_float_limpo(buf, cap, pos, c->velocidade_projétil);
        pos = escrever_float_limpo(buf, cap, pos, c->duração_projétil);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_pontos_controlo; i++) {
        const PontoControlo* pc = &jogo->pontos_controlo[i];
        pos = escrever_texto_buffer(buf, cap, pos, "PTC");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, pc->posição);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, pc->posição_renascimento);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_tirolesas; i++) {
        const Tirolesa* tir = &jogo->tirolesas[i];
        pos = escrever_texto_buffer(buf, cap, pos, "TRL");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, tir->ponto_inicial);
        pos = escrever_linha_vetor3_texto(buf, cap, pos, tir->ponto_final);
        pos = escrever_float_limpo(buf, cap, pos, tir->velocidade);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, tir->cor);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    for (size_t i = 0; i < jogo->total_ganchos; i++) {
        const Gancho* g = &jogo->ganchos[i];
        pos = escrever_texto_buffer(buf, cap, pos, "GNC");
        pos = escrever_linha_vetor3_texto(buf, cap, pos, g->posição);
        pos = escrever_float_limpo(buf, cap, pos, g->alcance);
        pos = escrever_texto_buffer(buf, cap, pos, " ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, g->cor);
        pos = escrever_texto_buffer(buf, cap, pos, "\n");
    }
    return pos;
}

static void guardar_nível_dinâmico(const EstadoJogo* jogo) {
    char buffer[16384];
    size_t cap = sizeof(buffer);
    size_t pos = 0;

    pos = escrever_texto_buffer(buffer, cap, pos, "INI");
    pos = escrever_linha_vetor3_texto(buffer, cap, pos, jogo->posição_inicial_jogador);
    pos = escrever_texto_buffer(buffer, cap, pos, "\nOBJ");
    pos = escrever_linha_vetor3_texto(buffer, cap, pos, jogo->objetivo.posição);
    pos = escrever_texto_buffer(buffer, cap, pos, "\nCEU ");
    pos = escrever_cor_hex_buffer(buffer, cap, pos, jogo->cor_céu);
    pos = escrever_texto_buffer(buffer, cap, pos, "\n");

    pos = gravar_secção_plataformas_e_itens(buffer, cap, pos, jogo);
    pos = gravar_secção_ameaças_e_mecanismos(buffer, cap, pos, jogo);

    SDL_IOStream* ficheiro = SDL_IOFromFile("nivel_personalizado.txt", "w");
    if (ficheiro) {
        SDL_WriteIO(ficheiro, buffer, pos < cap ? pos : cap - 1);
        SDL_CloseIO(ficheiro);
    }
}

static bool carregar_nível_dinâmico_ficheiro(EstadoJogo* jogo) {
    SDL_IOStream* ficheiro = SDL_IOFromFile("nivel_personalizado.txt", "r");
    if (!ficheiro) return false;

    char buffer[16384];
    size_t lidos = SDL_ReadIO(ficheiro, buffer, sizeof(buffer) - 1);
    SDL_CloseIO(ficheiro);
    if (lidos == 0) return false;
    buffer[lidos] = '\0';

    NÍVEL_DINÂMICO = (DefiniçãoNível){
        .posição_inicial = { 0.0f, 2.0f, 0.0f },
        .posição_objetivo = { 0.0f, 3.0f, 10.0f },
        .cor_céu = 0x1D3557FF
    };

    const char* cursor = buffer;
    char tag[16];
    while (ler_próximo_token(&cursor, tag, sizeof(tag))) {
        interpretar_token_nível(tag, &cursor, &NÍVEL_DINÂMICO);
    }

    if (NÍVEL_DINÂMICO.total_plataformas == 0) {
        NÍVEL_DINÂMICO.plataformas[0] = (Entidade){
            .posição = { 0.0f, 0.0f, 0.0f },
            .tamanho = { 3.5f, 0.5f, 3.5f },
            .cor = 0x3C096CFF
        };
        NÍVEL_DINÂMICO.total_plataformas = 1;
    }

    NÍVEL_DINÂMICO_CARREGADO = true;
    jogo->nível_selecionado_menu = TOTAL_NÍVEIS - 1;
    carregar_nível(jogo, TOTAL_NÍVEIS - 1);
    return true;
}

static size_t escrever_vetor3_buffer(char* destino, size_t capacidade, size_t pos, Vetor3 v) {
    pos = escrever_texto_buffer(destino, capacidade, pos, "{ ");
    pos = escrever_float_buffer(destino, capacidade, pos, v.x);
    pos = escrever_texto_buffer(destino, capacidade, pos, ", ");
    pos = escrever_float_buffer(destino, capacidade, pos, v.y);
    pos = escrever_texto_buffer(destino, capacidade, pos, ", ");
    pos = escrever_float_buffer(destino, capacidade, pos, v.z);
    return escrever_texto_buffer(destino, capacidade, pos, " }");
}

static size_t exportar_plataformas_buffer(char* buf, size_t cap, size_t pos, const EstadoJogo* jogo) {
    pos = escrever_texto_buffer(buf, cap, pos, "    .total_plataformas = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_plataformas);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .plataformas = {\n");

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        const Entidade* p = &jogo->plataformas[i];
        Vetor3 pos_exportar = (p->posição_base.x != 0.0f || p->posição_base.y != 0.0f || p->posição_base.z != 0.0f)
            ? p->posição_base : p->posição;

        pos = escrever_texto_buffer(buf, cap, pos, "        { .tipo = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, (int)p->tipo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .posição = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, pos_exportar);
        pos = escrever_texto_buffer(buf, cap, pos, ", .posição_base = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, pos_exportar);
        pos = escrever_texto_buffer(buf, cap, pos, ", .tamanho = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, p->tamanho);
        pos = escrever_texto_buffer(buf, cap, pos, ", .rotação = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, p->rotação);
        pos = escrever_texto_buffer(buf, cap, pos, ", .cor = ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, p->cor);
        pos = escrever_texto_buffer(buf, cap, pos, ", .duração_visível = ");
        pos = escrever_float_buffer(buf, cap, pos, p->duração_visível);
        pos = escrever_texto_buffer(buf, cap, pos, ", .duração_oculta = ");
        pos = escrever_float_buffer(buf, cap, pos, p->duração_oculta);
        pos = escrever_texto_buffer(buf, cap, pos, ", .canal_interruptor = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, p->canal_interruptor);
        pos = escrever_texto_buffer(buf, cap, pos, ", .canal_fechadura = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, p->canal_fechadura);
        if (p->tipo == PLATAFORMA_INTERRUPTOR) {
            pos = escrever_texto_buffer(buf, cap, pos, ", .destruída = true");
        }
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    return escrever_texto_buffer(buf, cap, pos, "    },\n");
}

static size_t exportar_itens_buffer(char* buf, size_t cap, size_t pos, const EstadoJogo* jogo) {
    pos = escrever_texto_buffer(buf, cap, pos, "    .total_colecionáveis = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_colecionáveis);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .colecionáveis = {\n");
    for (size_t i = 0; i < jogo->total_colecionáveis; i++) {
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição_base = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, jogo->colecionáveis[i].posição_base);
        pos = escrever_texto_buffer(buf, cap, pos, ", .valor_pontos = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, jogo->colecionáveis[i].valor_pontos);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_chaves = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_chaves);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .chaves = {\n");
    for (size_t i = 0; i < jogo->total_chaves; i++) {
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição_base = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, jogo->chaves[i].posição_base);
        pos = escrever_texto_buffer(buf, cap, pos, ", .canal_fechadura = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, jogo->chaves[i].canal_fechadura);
        pos = escrever_texto_buffer(buf, cap, pos, ", .cor = ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, jogo->chaves[i].cor);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_powerups = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_powerups);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .powerups = {\n");
    for (size_t i = 0; i < jogo->total_powerups; i++) {
        pos = escrever_texto_buffer(buf, cap, pos, "        { .tipo = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->powerups[i].tipo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .posição_base = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, jogo->powerups[i].posição_base);
        pos = escrever_texto_buffer(buf, cap, pos, ", .duração_efeito = ");
        pos = escrever_float_buffer(buf, cap, pos, jogo->powerups[i].duração_efeito);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    return escrever_texto_buffer(buf, cap, pos, "    },\n");
}

static size_t exportar_ameaças_buffer(char* buf, size_t cap, size_t pos, const EstadoJogo* jogo) {
    pos = escrever_texto_buffer(buf, cap, pos, "    .total_inimigos = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_inimigos);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .inimigos = {\n");
    for (size_t i = 0; i < jogo->total_inimigos; i++) {
        const Inimigo* in = &jogo->inimigos[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .tipo = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, (int)in->tipo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .ponto_inicial = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, in->ponto_inicial);
        pos = escrever_texto_buffer(buf, cap, pos, ", .ponto_final = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, in->ponto_final);
        pos = escrever_texto_buffer(buf, cap, pos, ", .tamanho = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, in->tamanho);
        pos = escrever_texto_buffer(buf, cap, pos, ", .velocidade = ");
        pos = escrever_float_buffer(buf, cap, pos, in->velocidade);
        pos = escrever_texto_buffer(buf, cap, pos, ", .raio_deteção = ");
        pos = escrever_float_buffer(buf, cap, pos, in->raio_deteção);
        pos = escrever_texto_buffer(buf, cap, pos, ", .intervalo_disparo = ");
        pos = escrever_float_buffer(buf, cap, pos, in->intervalo_disparo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .direção = 1 },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_canhões = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_canhões);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .canhões = {\n");
    for (size_t i = 0; i < jogo->total_canhões; i++) {
        const Canhão* c = &jogo->canhões[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, c->posição);
        pos = escrever_texto_buffer(buf, cap, pos, ", .direção_disparo = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, c->direção_disparo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .intervalo_disparo = ");
        pos = escrever_float_buffer(buf, cap, pos, c->intervalo_disparo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .velocidade_projétil = ");
        pos = escrever_float_buffer(buf, cap, pos, c->velocidade_projétil);
        pos = escrever_texto_buffer(buf, cap, pos, ", .duração_projétil = ");
        pos = escrever_float_buffer(buf, cap, pos, c->duração_projétil);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    return escrever_texto_buffer(buf, cap, pos, "    },\n");
}

static size_t exportar_mecanismos_buffer(char* buf, size_t cap, size_t pos, const EstadoJogo* jogo) {
    pos = escrever_texto_buffer(buf, cap, pos, "    .total_ventoinhas = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_ventoinhas);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .ventoinhas = {\n");
    for (size_t i = 0; i < jogo->total_ventoinhas; i++) {
        const Ventoinha* v = &jogo->ventoinhas[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, v->posição);
        pos = escrever_texto_buffer(buf, cap, pos, ", .tamanho_base = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, v->tamanho_base);
        pos = escrever_texto_buffer(buf, cap, pos, ", .altura_corrente = ");
        pos = escrever_float_buffer(buf, cap, pos, v->altura_corrente);
        pos = escrever_texto_buffer(buf, cap, pos, ", .força_ascendente = ");
        pos = escrever_float_buffer(buf, cap, pos, v->força_ascendente);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_interruptores = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_interruptores);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .interruptores = {\n");
    for (size_t i = 0; i < jogo->total_interruptores; i++) {
        const Interruptor* sw = &jogo->interruptores[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, sw->posição);
        pos = escrever_texto_buffer(buf, cap, pos, ", .tamanho_base = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, sw->tamanho_base);
        pos = escrever_texto_buffer(buf, cap, pos, ", .canal_alvo = ");
        pos = escrever_inteiro_buffer(buf, cap, pos, sw->canal_alvo);
        pos = escrever_texto_buffer(buf, cap, pos, ", .duração_ativa = ");
        pos = escrever_float_buffer(buf, cap, pos, sw->duração_ativa);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_pontos_controlo = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_pontos_controlo);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .pontos_controlo = {\n");
    for (size_t i = 0; i < jogo->total_pontos_controlo; i++) {
        const PontoControlo* pc = &jogo->pontos_controlo[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, pc->posição);
        pos = escrever_texto_buffer(buf, cap, pos, ", .posição_renascimento = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, pc->posição_renascimento);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_tirolesas = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_tirolesas);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .tirolesas = {\n");
    for (size_t i = 0; i < jogo->total_tirolesas; i++) {
        const Tirolesa* tir = &jogo->tirolesas[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .ponto_inicial = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, tir->ponto_inicial);
        pos = escrever_texto_buffer(buf, cap, pos, ", .ponto_final = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, tir->ponto_final);
        pos = escrever_texto_buffer(buf, cap, pos, ", .velocidade = ");
        pos = escrever_float_buffer(buf, cap, pos, tir->velocidade);
        pos = escrever_texto_buffer(buf, cap, pos, ", .cor = ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, tir->cor);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    pos = escrever_texto_buffer(buf, cap, pos, "    },\n");

    pos = escrever_texto_buffer(buf, cap, pos, "    .total_ganchos = ");
    pos = escrever_inteiro_buffer(buf, cap, pos, (int)jogo->total_ganchos);
    pos = escrever_texto_buffer(buf, cap, pos, ",\n    .ganchos = {\n");
    for (size_t i = 0; i < jogo->total_ganchos; i++) {
        const Gancho* g = &jogo->ganchos[i];
        pos = escrever_texto_buffer(buf, cap, pos, "        { .posição = ");
        pos = escrever_vetor3_buffer(buf, cap, pos, g->posição);
        pos = escrever_texto_buffer(buf, cap, pos, ", .alcance = ");
        pos = escrever_float_buffer(buf, cap, pos, g->alcance);
        pos = escrever_texto_buffer(buf, cap, pos, ", .cor = ");
        pos = escrever_cor_hex_buffer(buf, cap, pos, g->cor);
        pos = escrever_texto_buffer(buf, cap, pos, " },\n");
    }
    return escrever_texto_buffer(buf, cap, pos, "    },\n");
}

static void exportar_nível_para_ficheiro(const EstadoJogo* jogo) {
    char buffer[32768];
    size_t pos = 0;
    size_t cap = sizeof(buffer);

    pos = escrever_texto_buffer(buffer, cap, pos, "static constexpr DefiniçãoNível NÍVEL_PERSONALIZADO = {\n");
    pos = escrever_texto_buffer(buffer, cap, pos, "    .posição_inicial  = ");
    pos = escrever_vetor3_buffer(buffer, cap, pos, jogo->posição_inicial_jogador);
    pos = escrever_texto_buffer(buffer, cap, pos, ",\n    .posição_objetivo = ");
    pos = escrever_vetor3_buffer(buffer, cap, pos, jogo->objetivo.posição);
    pos = escrever_texto_buffer(buffer, cap, pos, ",\n    .cor_céu          = ");
    pos = escrever_cor_hex_buffer(buffer, cap, pos, jogo->cor_céu);
    pos = escrever_texto_buffer(buffer, cap, pos, ",\n");

    pos = exportar_plataformas_buffer(buffer, cap, pos, jogo);
    pos = exportar_itens_buffer(buffer, cap, pos, jogo);
    pos = exportar_ameaças_buffer(buffer, cap, pos, jogo);
    pos = exportar_mecanismos_buffer(buffer, cap, pos, jogo);

    pos = escrever_texto_buffer(buffer, cap, pos, "};\n");

    SDL_IOStream* ficheiro = SDL_IOFromFile("nivel_exportado.c", "w");
    if (ficheiro) {
        size_t tamanho_final = pos < cap ? pos : cap - 1;
        SDL_WriteIO(ficheiro, buffer, tamanho_final);
        SDL_CloseIO(ficheiro);
    }
}

static uint32_t obter_cor_plataforma_editor(TipoPlataforma tipo) {
    switch (tipo) {
        case PLATAFORMA_ELÁSTICA:    return 0xF77F00FF;
        case PLATAFORMA_FRÁGIL:      return 0xBC6C25FF;
        case PLATAFORMA_GELO:        return 0xA8DADCFF;
        case PLATAFORMA_CÍCLICA:     return 0x9B5DE5FF;
        case PLATAFORMA_INTERRUPTOR: return 0x00F5D4FF;
        case PLATAFORMA_FECHADURA:   return 0xFFD166FF;
        case PLATAFORMA_ESTEIRA:     return 0x4CC9F0FF;
        case PLATAFORMA_IMPULSO:     return 0xFF006EFF;
        case PLATAFORMA_PORTAL:      return 0x7209B7FF;
        case PLATAFORMA_GRAVIDADE:   return 0x3A86FFFF;
        case PLATAFORMA_ÁGUA:        return 0x00B4D878;
        default:                     return 0x5A189AFF;
    }
}

static void editor_capturar_instância(const EstadoJogo* jogo, InstânciaNívelEditor* dst) {
    dst->posição_inicial  = jogo->posição_inicial_jogador;
    dst->posição_objetivo = jogo->objetivo.posição;

    dst->total_plataformas = jogo->total_plataformas;
    for (size_t i = 0; i < jogo->total_plataformas; i++) dst->plataformas[i] = jogo->plataformas[i];

    dst->total_colecionáveis = jogo->total_colecionáveis;
    for (size_t i = 0; i < jogo->total_colecionáveis; i++) dst->colecionáveis[i] = jogo->colecionáveis[i];

    dst->total_inimigos = jogo->total_inimigos;
    for (size_t i = 0; i < jogo->total_inimigos; i++) dst->inimigos[i] = jogo->inimigos[i];

    dst->total_ventoinhas = jogo->total_ventoinhas;
    for (size_t i = 0; i < jogo->total_ventoinhas; i++) dst->ventoinhas[i] = jogo->ventoinhas[i];

    dst->total_canhões = jogo->total_canhões;
    for (size_t i = 0; i < jogo->total_canhões; i++) dst->canhões[i] = jogo->canhões[i];

    dst->total_chaves = jogo->total_chaves;
    for (size_t i = 0; i < jogo->total_chaves; i++) dst->chaves[i] = jogo->chaves[i];

    dst->total_powerups = jogo->total_powerups;
    for (size_t i = 0; i < jogo->total_powerups; i++) dst->powerups[i] = jogo->powerups[i];

    dst->total_pontos_controlo = jogo->total_pontos_controlo;
    for (size_t i = 0; i < jogo->total_pontos_controlo; i++) dst->pontos_controlo[i] = jogo->pontos_controlo[i];

    dst->total_tirolesas = jogo->total_tirolesas;
    for (size_t i = 0; i < jogo->total_tirolesas; i++) dst->tirolesas[i] = jogo->tirolesas[i];

    dst->total_ganchos = jogo->total_ganchos;
    for (size_t i = 0; i < jogo->total_ganchos; i++) dst->ganchos[i] = jogo->ganchos[i];

    dst->total_interruptores = jogo->total_interruptores;
    for (size_t i = 0; i < jogo->total_interruptores; i++) dst->interruptores[i] = jogo->interruptores[i];
}

static void editor_restaurar_instância(EstadoJogo* jogo, const InstânciaNívelEditor* src) {
    jogo->posição_inicial_jogador = src->posição_inicial;
    jogo->objetivo.posição        = src->posição_objetivo;

    jogo->total_plataformas = src->total_plataformas;
    for (size_t i = 0; i < src->total_plataformas; i++) jogo->plataformas[i] = src->plataformas[i];

    jogo->total_colecionáveis = src->total_colecionáveis;
    for (size_t i = 0; i < src->total_colecionáveis; i++) jogo->colecionáveis[i] = src->colecionáveis[i];

    jogo->total_inimigos = src->total_inimigos;
    for (size_t i = 0; i < src->total_inimigos; i++) jogo->inimigos[i] = src->inimigos[i];

    jogo->total_ventoinhas = src->total_ventoinhas;
    for (size_t i = 0; i < src->total_ventoinhas; i++) jogo->ventoinhas[i] = src->ventoinhas[i];

    jogo->total_canhões = src->total_canhões;
    for (size_t i = 0; i < src->total_canhões; i++) jogo->canhões[i] = src->canhões[i];

    jogo->total_chaves = src->total_chaves;
    for (size_t i = 0; i < src->total_chaves; i++) jogo->chaves[i] = src->chaves[i];

    jogo->total_powerups = src->total_powerups;
    for (size_t i = 0; i < src->total_powerups; i++) jogo->powerups[i] = src->powerups[i];

    jogo->total_pontos_controlo = src->total_pontos_controlo;
    for (size_t i = 0; i < src->total_pontos_controlo; i++) jogo->pontos_controlo[i] = src->pontos_controlo[i];

    jogo->total_tirolesas = src->total_tirolesas;
    for (size_t i = 0; i < src->total_tirolesas; i++) jogo->tirolesas[i] = src->tirolesas[i];

    jogo->total_ganchos = src->total_ganchos;
    for (size_t i = 0; i < src->total_ganchos; i++) jogo->ganchos[i] = src->ganchos[i];

    jogo->total_interruptores = src->total_interruptores;
    for (size_t i = 0; i < src->total_interruptores; i++) jogo->interruptores[i] = src->interruptores[i];

    jogo->editor.índice_selecionado = -1;
}

static void editor_registar_histórico(EstadoJogo* jogo) {
    EstadoEditor* ed = &jogo->editor;
    if (!ed->histórico_inicializado) {
        editor_capturar_instância(jogo, &ed->histórico[0]);
        ed->total_histórico        = 1;
        ed->índice_histórico       = 0;
        ed->histórico_inicializado = true;
        return;
    }

    size_t próximo = ed->índice_histórico + 1;
    if (próximo >= MÁX_HISTÓRICO_EDITOR) {
        for (size_t i = 1; i < MÁX_HISTÓRICO_EDITOR; i++) {
            ed->histórico[i - 1] = ed->histórico[i];
        }
        próximo = MÁX_HISTÓRICO_EDITOR - 1;
    }

    editor_capturar_instância(jogo, &ed->histórico[próximo]);
    ed->índice_histórico = próximo;
    ed->total_histórico  = próximo + 1;
}

static void editor_desfazer_ou_refazer(EstadoJogo* jogo, SistemaÁudio* áudio, bool refazer) {
    EstadoEditor* ed = &jogo->editor;
    if (!ed->histórico_inicializado || ed->total_histórico == 0) return;

    if (!refazer && ed->índice_histórico > 0) {
        ed->índice_histórico--;
        editor_restaurar_instância(jogo, &ed->histórico[ed->índice_histórico]);
        tocar_som(áudio, SOM_PLATAFORMA_FRÁGIL);
    } else if (refazer && ed->índice_histórico + 1 < ed->total_histórico) {
        ed->índice_histórico++;
        editor_restaurar_instância(jogo, &ed->histórico[ed->índice_histórico]);
        tocar_som(áudio, SOM_COLECIONÁVEL);
    }
}

static bool intersetar_raio_obb(
    Vetor3 origem_raio,
    Vetor3 direção_raio,
    Vetor3 centro_caixa,
    Vetor3 meia_dimensão,
    Vetor3 rotação,
    float* out_distância
) {
    Matriz4 rot = obter_matriz_rotação(rotação);
    Vetor3 orig_local = rodar_mundo_para_local(vetor3_subtrair(origem_raio, centro_caixa), rot);
    Vetor3 dir_local  = rodar_mundo_para_local(direção_raio, rot);

    float o[3] = { orig_local.x, orig_local.y, orig_local.z };
    float d[3] = { dir_local.x,  dir_local.y,  dir_local.z  };
    float b[3] = { meia_dimensão.x, meia_dimensão.y, meia_dimensão.z };

    float t_mín = 0.0f;
    float t_máx = 120.0f;

    for (int i = 0; i < 3; i++) {
        if (valor_absoluto(d[i]) < 1e-6f) {
            if (o[i] < -b[i] || o[i] > b[i]) return false;
        } else {
            float inv_d = 1.0f / d[i];
            float t1 = (-b[i] - o[i]) * inv_d;
            float t2 = ( b[i] - o[i]) * inv_d;
            if (t1 > t2) { float tmp = t1; t1 = t2; t2 = tmp; }
            if (t1 > t_mín) t_mín = t1;
            if (t2 < t_máx) t_máx = t2;
            if (t_mín > t_máx) return false;
        }
    }

    *out_distância = t_mín;
    return true;
}

static bool editor_obter_caixa_elemento(
    const EstadoJogo* jogo,
    CategoriaElementoEditor cat,
    int índice,
    Vetor3* out_pos,
    Vetor3* out_tam,
    Vetor3* out_rot
) {
    *out_rot = (Vetor3){ 0.0f, 0.0f, 0.0f };
    if (cat == ELEMENTO_PLATAFORMA && índice >= 0 && (size_t)índice < jogo->total_plataformas) {
        *out_pos = jogo->plataformas[índice].posição;
        *out_tam = jogo->plataformas[índice].tamanho;
        *out_rot = jogo->plataformas[índice].rotação;
        return true;
    }
    if (cat == ELEMENTO_COLECIONÁVEL && índice >= 0 && (size_t)índice < jogo->total_colecionáveis) {
        *out_pos = jogo->colecionáveis[índice].posição_base;
        *out_tam = (Vetor3){ 0.35f, 0.42f, 0.35f };
        return true;
    }
    if (cat == ELEMENTO_INIMIGO && índice >= 0 && (size_t)índice < jogo->total_inimigos) {
        *out_pos = jogo->inimigos[índice].posição;
        *out_tam = jogo->inimigos[índice].tamanho;
        *out_rot = jogo->inimigos[índice].rotação;
        return true;
    }
    if (cat == ELEMENTO_VENTOINHA && índice >= 0 && (size_t)índice < jogo->total_ventoinhas) {
        *out_pos = jogo->ventoinhas[índice].posição;
        *out_tam = jogo->ventoinhas[índice].tamanho_base;
        return true;
    }
    if (cat == ELEMENTO_CANHÃO && índice >= 0 && (size_t)índice < jogo->total_canhões) {
        *out_pos = jogo->canhões[índice].posição;
        *out_tam = (Vetor3){ 0.65f, 0.65f, 0.65f };
        return true;
    }
    if (cat == ELEMENTO_CHAVE && índice >= 0 && (size_t)índice < jogo->total_chaves) {
        *out_pos = jogo->chaves[índice].posição_base;
        *out_tam = (Vetor3){ 0.35f, 0.40f, 0.35f };
        return true;
    }
    if (cat == ELEMENTO_POWERUP && índice >= 0 && (size_t)índice < jogo->total_powerups) {
        *out_pos = jogo->powerups[índice].posição_base;
        *out_tam = (Vetor3){ 0.42f, 0.42f, 0.42f };
        return true;
    }
    if (cat == ELEMENTO_PONTO_CONTROLO && índice >= 0 && (size_t)índice < jogo->total_pontos_controlo) {
        *out_pos = (Vetor3){ jogo->pontos_controlo[índice].posição.x, jogo->pontos_controlo[índice].posição.y + 0.7f, jogo->pontos_controlo[índice].posição.z };
        *out_tam = (Vetor3){ 0.55f, 0.85f, 0.55f };
        return true;
    }
    if (cat == ELEMENTO_OBJETIVO && índice == 0) {
        *out_pos = jogo->objetivo.posição;
        *out_tam = jogo->objetivo.tamanho;
        return true;
    }
    if (cat == ELEMENTO_TIROLESA && índice >= 0 && (size_t)índice < jogo->total_tirolesas) {
        const Tirolesa* tir = &jogo->tirolesas[índice];
        Vetor3 delta = vetor3_subtrair(tir->ponto_final, tir->ponto_inicial);
        float comp = raiz_quadrada(vetor3_produto_interno(delta, delta));
        *out_pos = vetor3_escalar(vetor3_somar(tir->ponto_inicial, tir->ponto_final), 0.5f);
        *out_tam = (Vetor3){ 0.30f, 0.30f, comp > 0.1f ? (comp * 0.5f) : 0.30f };
        if (comp > 0.05f) {
            Vetor3 dir = vetor3_escalar(delta, 1.0f / comp);
            out_rot->y = matemática_arco_tangente2(dir.x, dir.z);
            out_rot->x = -matemática_arco_tangente2(dir.y, raiz_quadrada(dir.x * dir.x + dir.z * dir.z));
        }
        return true;
    }
    if (cat == ELEMENTO_GANCHO && índice >= 0 && (size_t)índice < jogo->total_ganchos) {
        *out_pos = jogo->ganchos[índice].posição;
        *out_tam = (Vetor3){ 0.45f, 0.45f, 0.45f };
        return true;
    }
    if (cat == ELEMENTO_INTERRUPTOR && índice >= 0 && (size_t)índice < jogo->total_interruptores) {
        *out_pos = jogo->interruptores[índice].posição;
        *out_tam = (Vetor3){ jogo->interruptores[índice].tamanho_base.x, 0.30f, jogo->interruptores[índice].tamanho_base.z };
        return true;
    }
    return false;
}

static void editor_calcular_raio_ecrã(
    const EstadoJogo* jogo,
    int largura_tela,
    int altura_tela,
    Vetor3* out_origem,
    Vetor3* out_direção
) {
    *out_origem = jogo->câmara.posição;

    float cos_arf = matemática_cosseno(jogo->câmara.arfagem);
    Vetor3 frente = vetor3_normalizar((Vetor3){
        matemática_seno(jogo->câmara.guinada) * cos_arf,
        matemática_seno(jogo->câmara.arfagem),
        matemática_cosseno(jogo->câmara.guinada) * cos_arf
    });
    Vetor3 direita = vetor3_normalizar(vetor3_produto_externo((Vetor3){ 0.0f, 1.0f, 0.0f }, frente));
    Vetor3 cima    = vetor3_produto_externo(frente, direita);

    float ndc_x = (largura_tela > 0) ? ((2.0f * jogo->editor.rato_x / (float)largura_tela) - 1.0f) : 0.0f;
    float ndc_y = (altura_tela > 0)  ? (1.0f - (2.0f * jogo->editor.rato_y / (float)altura_tela)) : 0.0f;

    float aspeto   = (altura_tela > 0) ? ((float)largura_tela / (float)altura_tela) : 1.0f;
    float escala_y = matemática_tangente(jogo->câmara.campo_visão * 0.5f);
    float escala_x = escala_y * aspeto;

    Vetor3 dir = vetor3_somar(
        frente,
        vetor3_somar(
            vetor3_escalar(direita, ndc_x * escala_x),
            vetor3_escalar(cima, ndc_y * escala_y)
        )
    );
    *out_direção = vetor3_normalizar(dir);
}

static float editor_alinhar_grelha(const EstadoEditor* ed, float valor) {
    if (!ed->grelha_ativa || ed->passo_grelha <= 0.05f) return valor;
    float p = ed->passo_grelha;
    return (float)((int)(valor / p + (valor >= 0.0f ? 0.5f : -0.5f))) * p;
}

static Vetor3 editor_projetar_raio_no_plano_y(
    Vetor3 origem_raio,
    Vetor3 dir_raio,
    float altura_y,
    Vetor3 reserva
) {
    if (valor_absoluto(dir_raio.y) <= 1e-4f) return reserva;
    float t = (altura_y - origem_raio.y) / dir_raio.y;
    if (t <= 0.1f || t >= 150.0f) return reserva;
    return vetor3_somar(origem_raio, vetor3_escalar(dir_raio, t));
}

static void editor_aplicar_posição_elemento(
    EstadoJogo* jogo,
    CategoriaElementoEditor cat,
    int idx,
    Vetor3 nova_pos
) {
    if (cat == ELEMENTO_PLATAFORMA && (size_t)idx < jogo->total_plataformas) {
        jogo->plataformas[idx].posição = nova_pos;
        jogo->plataformas[idx].posição_base = nova_pos;
    } else if (cat == ELEMENTO_COLECIONÁVEL && (size_t)idx < jogo->total_colecionáveis) {
        jogo->colecionáveis[idx].posição = nova_pos;
        jogo->colecionáveis[idx].posição_base = nova_pos;
    } else if (cat == ELEMENTO_INIMIGO && (size_t)idx < jogo->total_inimigos) {
        Vetor3 delta = vetor3_subtrair(nova_pos, jogo->inimigos[idx].posição);
        jogo->inimigos[idx].posição = nova_pos;
        jogo->inimigos[idx].ponto_inicial = vetor3_somar(jogo->inimigos[idx].ponto_inicial, delta);
        jogo->inimigos[idx].ponto_final = vetor3_somar(jogo->inimigos[idx].ponto_final, delta);
    } else if (cat == ELEMENTO_VENTOINHA && (size_t)idx < jogo->total_ventoinhas) {
        jogo->ventoinhas[idx].posição = nova_pos;
    } else if (cat == ELEMENTO_CANHÃO && (size_t)idx < jogo->total_canhões) {
        jogo->canhões[idx].posição = nova_pos;
    } else if (cat == ELEMENTO_CHAVE && (size_t)idx < jogo->total_chaves) {
        jogo->chaves[idx].posição = nova_pos;
        jogo->chaves[idx].posição_base = nova_pos;
    } else if (cat == ELEMENTO_POWERUP && (size_t)idx < jogo->total_powerups) {
        jogo->powerups[idx].posição = nova_pos;
        jogo->powerups[idx].posição_base = nova_pos;
    } else if (cat == ELEMENTO_PONTO_CONTROLO && (size_t)idx < jogo->total_pontos_controlo) {
        jogo->pontos_controlo[idx].posição = nova_pos;
        jogo->pontos_controlo[idx].posição_renascimento = (Vetor3){ nova_pos.x, nova_pos.y + 1.4f, nova_pos.z };
    } else if (cat == ELEMENTO_OBJETIVO) {
        jogo->objetivo.posição = nova_pos;
    } else if (cat == ELEMENTO_TIROLESA && (size_t)idx < jogo->total_tirolesas) {
        Vetor3 centro_atual = vetor3_escalar(vetor3_somar(jogo->tirolesas[idx].ponto_inicial, jogo->tirolesas[idx].ponto_final), 0.5f);
        Vetor3 delta = vetor3_subtrair(nova_pos, centro_atual);
        jogo->tirolesas[idx].ponto_inicial = vetor3_somar(jogo->tirolesas[idx].ponto_inicial, delta);
        jogo->tirolesas[idx].ponto_final   = vetor3_somar(jogo->tirolesas[idx].ponto_final, delta);
    } else if (cat == ELEMENTO_GANCHO && (size_t)idx < jogo->total_ganchos) {
        jogo->ganchos[idx].posição = nova_pos;
    } else if (cat == ELEMENTO_INTERRUPTOR && (size_t)idx < jogo->total_interruptores) {
        jogo->interruptores[idx].posição = nova_pos;
    }
}

static bool editor_obter_pontos_secundários(
    const EstadoJogo* jogo,
    CategoriaElementoEditor cat,
    int índice,
    Vetor3* out_inicial,
    Vetor3* out_final
) {
    if (índice < 0) return false;
    if (cat == ELEMENTO_TIROLESA && (size_t)índice < jogo->total_tirolesas) {
        *out_inicial = jogo->tirolesas[índice].ponto_inicial;
        *out_final   = jogo->tirolesas[índice].ponto_final;
        return true;
    }
    if (cat == ELEMENTO_INIMIGO && (size_t)índice < jogo->total_inimigos) {
        TipoInimigo t = jogo->inimigos[índice].tipo;
        if (t == INIMIGO_PATRULHA || t == INIMIGO_SALTADOR || t == INIMIGO_ESCUDO ||
            t == INIMIGO_BLINDADO || t == INIMIGO_BOMBARDEIRO) {
            *out_inicial = jogo->inimigos[índice].ponto_inicial;
            *out_final   = jogo->inimigos[índice].ponto_final;
            return true;
        }
    }
    if (cat == ELEMENTO_PONTO_CONTROLO && (size_t)índice < jogo->total_pontos_controlo) {
        *out_inicial = jogo->pontos_controlo[índice].posição;
        *out_final   = jogo->pontos_controlo[índice].posição_renascimento;
        return true;
    }
    return false;
}

static void editor_aplicar_ponto_secundário(
    EstadoJogo* jogo,
    CategoriaElementoEditor cat,
    int idx,
    ModoArrastoEditor modo,
    Vetor3 nova_pos
) {
    if (cat == ELEMENTO_TIROLESA && (size_t)idx < jogo->total_tirolesas) {
        if (modo == ARRASTO_PONTO_INICIAL) jogo->tirolesas[idx].ponto_inicial = nova_pos;
        else if (modo == ARRASTO_PONTO_FINAL) jogo->tirolesas[idx].ponto_final = nova_pos;
    } else if (cat == ELEMENTO_INIMIGO && (size_t)idx < jogo->total_inimigos) {
        if (modo == ARRASTO_PONTO_INICIAL) {
            jogo->inimigos[idx].ponto_inicial = nova_pos;
            jogo->inimigos[idx].posição = nova_pos;
        } else if (modo == ARRASTO_PONTO_FINAL) {
            jogo->inimigos[idx].ponto_final = nova_pos;
        }
    } else if (cat == ELEMENTO_PONTO_CONTROLO && (size_t)idx < jogo->total_pontos_controlo) {
        if (modo == ARRASTO_PONTO_FINAL) {
            jogo->pontos_controlo[idx].posição_renascimento = nova_pos;
        }
    }
}

static void editor_processar_arrasto_ativo(EstadoJogo* jogo, Vetor3 origem_raio, Vetor3 dir_raio) {
    EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    if (ed->modo_arrasto == ARRASTO_NENHUM || idx < 0) return;

    Vetor3 atual = editor_projetar_raio_no_plano_y(
        origem_raio, dir_raio, ed->ponto_início_arrasto.y, ed->ponto_início_arrasto
    );
    Vetor3 delta = vetor3_subtrair(atual, ed->ponto_início_arrasto);

    Vetor3 nova_pos = {
        editor_alinhar_grelha(ed, ed->pos_início_arrasto.x + delta.x),
        ed->pos_início_arrasto.y,
        editor_alinhar_grelha(ed, ed->pos_início_arrasto.z + delta.z)
    };

    if (ed->modo_arrasto == ARRASTO_PLANO_XZ) {
        editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, nova_pos);
    } else {
        editor_aplicar_ponto_secundário(jogo, ed->categoria_selecionada, idx, ed->modo_arrasto, nova_pos);
    }
    ed->houve_alteração_arrasto = true;
}

static void editor_iniciar_arrasto(
    EstadoJogo* jogo,
    ModoArrastoEditor modo,
    int largura_tela,
    int altura_tela
) {
    EstadoEditor* ed = &jogo->editor;
    Vetor3 pos = { 0 }, tam = { 0 }, rot = { 0 };

    if (modo == ARRASTO_PONTO_INICIAL || modo == ARRASTO_PONTO_FINAL) {
        Vetor3 p_ini, p_fim;
        if (!editor_obter_pontos_secundários(jogo, ed->categoria_selecionada, ed->índice_selecionado, &p_ini, &p_fim)) {
            return;
        }
        pos = (modo == ARRASTO_PONTO_INICIAL) ? p_ini : p_fim;
    } else if (!editor_obter_caixa_elemento(jogo, ed->categoria_selecionada, ed->índice_selecionado, &pos, &tam, &rot)) {
        return;
    }

    Vetor3 origem, dir;
    editor_calcular_raio_ecrã(jogo, largura_tela, altura_tela, &origem, &dir);

    ed->modo_arrasto            = modo;
    ed->pos_início_arrasto      = pos;
    ed->tam_início_arrasto      = tam;
    ed->rot_início_arrasto      = rot;
    ed->houve_alteração_arrasto = false;
    ed->ponto_início_arrasto    = editor_projetar_raio_no_plano_y(origem, dir, pos.y, pos);
}

static bool editor_testar_pegas_secundárias(
    const EstadoJogo* jogo,
    Vetor3 origem,
    Vetor3 dir,
    ModoArrastoEditor* out_pega,
    float* out_dist
) {
    const EstadoEditor* ed = &jogo->editor;
    Vetor3 p_ini, p_fim;
    if (!editor_obter_pontos_secundários(jogo, ed->categoria_selecionada, ed->índice_selecionado, &p_ini, &p_fim)) {
        return false;
    }

    Vetor3 tam_pega = { 0.34f, 0.34f, 0.34f };
    Vetor3 rot_nula = { 0.0f, 0.0f, 0.0f };
    float d_ini = 120.0f, d_fim = 120.0f;
    bool hit_ini = (ed->categoria_selecionada != ELEMENTO_PONTO_CONTROLO) &&
                   intersetar_raio_obb(origem, dir, p_ini, tam_pega, rot_nula, &d_ini);
    bool hit_fim = intersetar_raio_obb(origem, dir, p_fim, tam_pega, rot_nula, &d_fim);

    if (hit_ini && (!hit_fim || d_ini <= d_fim)) {
        *out_pega = ARRASTO_PONTO_INICIAL;
        *out_dist = d_ini;
        return true;
    }
    if (hit_fim) {
        *out_pega = ARRASTO_PONTO_FINAL;
        *out_dist = d_fim;
        return true;
    }
    return false;
}

static void editor_atualizar_alvo_raio(EstadoJogo* jogo, int largura_tela, int altura_tela) {
    EstadoEditor* ed = &jogo->editor;
    ed->índice_alvo_raio      = -1;
    ed->pega_sob_rato         = ARRASTO_NENHUM;
    ed->ponto_secundário_alvo = ARRASTO_NENHUM;

    Vetor3 origem, dir;
    editor_calcular_raio_ecrã(jogo, largura_tela, altura_tela, &origem, &dir);

    if (ed->modo_arrasto != ARRASTO_NENHUM) {
        editor_processar_arrasto_ativo(jogo, origem, dir);
        return;
    }

    float dist_pega = 120.0f;
    ModoArrastoEditor pega = ARRASTO_NENHUM;
    if (editor_testar_pegas_secundárias(jogo, origem, dir, &pega, &dist_pega)) {
        ed->ponto_secundário_alvo = pega;
        ed->pega_sob_rato         = pega;
        ed->cursor                = vetor3_somar(origem, vetor3_escalar(dir, dist_pega));
        return;
    }

    size_t totais[TOTAL_CATEGORIAS_EDITOR] = {
        jogo->total_plataformas, jogo->total_colecionáveis, jogo->total_inimigos,
        jogo->total_ventoinhas, jogo->total_canhões, jogo->total_chaves,
        jogo->total_powerups, jogo->total_pontos_controlo, 1,
        jogo->total_tirolesas, jogo->total_ganchos, jogo->total_interruptores
    };

    float melhor_dist = 120.0f;
    for (int c = 0; c < (int)TOTAL_CATEGORIAS_EDITOR; c++) {
        for (size_t i = 0; i < totais[c]; i++) {
            Vetor3 pos, tam, rot;
            if (!editor_obter_caixa_elemento(jogo, (CategoriaElementoEditor)c, (int)i, &pos, &tam, &rot)) continue;

            float dist = 0.0f;
            if (intersetar_raio_obb(origem, dir, pos, tam, rot, &dist) && dist < melhor_dist) {
                melhor_dist             = dist;
                ed->índice_alvo_raio    = (int)i;
                ed->categoria_alvo_raio = (CategoriaElementoEditor)c;
            }
        }
    }

    Vetor3 ponto_cursor = ed->cursor;
    if (ed->índice_alvo_raio >= 0) {
        ponto_cursor = vetor3_somar(origem, vetor3_escalar(dir, melhor_dist));
    } else if (valor_absoluto(dir.y) > 1e-4f) {
        float t = (ed->altura_plano_construção - origem.y) / dir.y;
        if (t > 0.5f && t < 120.0f) {
            ponto_cursor = vetor3_somar(origem, vetor3_escalar(dir, t));
        }
    }

    ponto_cursor.x = editor_alinhar_grelha(ed, ponto_cursor.x);
    ponto_cursor.y = editor_alinhar_grelha(ed, ponto_cursor.y);
    ponto_cursor.z = editor_alinhar_grelha(ed, ponto_cursor.z);
    ed->cursor = ponto_cursor;
}

static void renderizar_pegas_secundárias_editor(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    const EstadoEditor* ed = &jogo->editor;
    Vetor3 p_ini, p_fim;
    if (!editor_obter_pontos_secundários(jogo, ed->categoria_selecionada, ed->índice_selecionado, &p_ini, &p_fim)) {
        return;
    }

    float rot = matemática_normalizar_ângulo(jogo->tempo_decorrido * 3.0f);

    if (ed->categoria_selecionada != ELEMENTO_PONTO_CONTROLO) {
        bool hover_ini = (ed->ponto_secundário_alvo == ARRASTO_PONTO_INICIAL || ed->modo_arrasto == ARRASTO_PONTO_INICIAL);
        Entidade pega_ini = {
            .posição = p_ini,
            .tamanho = hover_ini ? (Vetor3){ 0.34f, 0.34f, 0.34f } : (Vetor3){ 0.26f, 0.26f, 0.26f },
            .rotação = { 0.0f, rot, 0.0f },
            .cor     = hover_ini ? 0xFFFFFFFF : 0x06D6A0FF
        };
        desenhar_octaedro(tela, pega_ini, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }

    bool hover_fim = (ed->ponto_secundário_alvo == ARRASTO_PONTO_FINAL || ed->modo_arrasto == ARRASTO_PONTO_FINAL);
    Entidade pega_fim = {
        .posição = p_fim,
        .tamanho = hover_fim ? (Vetor3){ 0.34f, 0.34f, 0.34f } : (Vetor3){ 0.26f, 0.26f, 0.26f },
        .rotação = { 0.0f, -rot, 0.0f },
        .cor     = hover_fim ? 0xFFFFFFFF : 0xFF006EFF
    };
    desenhar_octaedro(tela, pega_fim, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

    Vetor3 delta = vetor3_subtrair(p_fim, p_ini);
    float comp = raiz_quadrada(vetor3_produto_interno(delta, delta));
    if (comp > 0.08f) {
        Vetor3 dir = vetor3_escalar(delta, 1.0f / comp);
        float guinada = matemática_arco_tangente2(dir.x, dir.z);
        float arfagem = -matemática_arco_tangente2(dir.y, raiz_quadrada(dir.x * dir.x + dir.z * dir.z));
        Entidade guia = {
            .posição = vetor3_escalar(vetor3_somar(p_ini, p_fim), 0.5f),
            .tamanho = { 0.035f, 0.035f, comp * 0.5f },
            .rotação = { arfagem, guinada, 0.0f },
            .cor     = 0xFFD166FF
        };
        desenhar_caixa(tela, guia, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void editor_mover_selecionado_para_cursor(EstadoJogo* jogo, SistemaÁudio* áudio) {
    EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    if (idx < 0) return;

    editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, ed->cursor);
    editor_registar_histórico(jogo);
    tocar_som(áudio, SOM_ATERRAGEM);
}

static void editor_duplicar_selecionado(EstadoJogo* jogo, SistemaÁudio* áudio) {
    EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    if (idx < 0) return;

    CategoriaElementoEditor cat = ed->categoria_selecionada;
    Vetor3 pos = ed->cursor;

    if (cat == ELEMENTO_PLATAFORMA && (size_t)idx < jogo->total_plataformas && jogo->total_plataformas < MÁX_PLATAFORMAS) {
        Entidade cópia = jogo->plataformas[idx];
        cópia.posição = pos;
        cópia.posição_base = pos;
        ed->índice_selecionado = (int)jogo->total_plataformas;
        jogo->plataformas[jogo->total_plataformas++] = cópia;
    } else if (cat == ELEMENTO_COLECIONÁVEL && (size_t)idx < jogo->total_colecionáveis && jogo->total_colecionáveis < MÁX_COLECIONÁVEIS) {
        Colecionável cópia = jogo->colecionáveis[idx];
        cópia.posição = pos;
        cópia.posição_base = pos;
        ed->índice_selecionado = (int)jogo->total_colecionáveis;
        jogo->colecionáveis[jogo->total_colecionáveis++] = cópia;
    } else if (cat == ELEMENTO_INIMIGO && (size_t)idx < jogo->total_inimigos && jogo->total_inimigos < MÁX_INIMIGOS) {
        Inimigo cópia = jogo->inimigos[idx];
        Vetor3 delta = vetor3_subtrair(pos, cópia.posição);
        cópia.posição = pos;
        cópia.ponto_inicial = vetor3_somar(cópia.ponto_inicial, delta);
        cópia.ponto_final = vetor3_somar(cópia.ponto_final, delta);
        ed->índice_selecionado = (int)jogo->total_inimigos;
        jogo->inimigos[jogo->total_inimigos++] = cópia;
    } else if (cat == ELEMENTO_VENTOINHA && (size_t)idx < jogo->total_ventoinhas && jogo->total_ventoinhas < MÁX_VENTOINHAS) {
        Ventoinha cópia = jogo->ventoinhas[idx];
        cópia.posição = pos;
        ed->índice_selecionado = (int)jogo->total_ventoinhas;
        jogo->ventoinhas[jogo->total_ventoinhas++] = cópia;
    } else if (cat == ELEMENTO_CANHÃO && (size_t)idx < jogo->total_canhões && jogo->total_canhões < MÁX_CANHÕES) {
        Canhão cópia = jogo->canhões[idx];
        cópia.posição = pos;
        ed->índice_selecionado = (int)jogo->total_canhões;
        jogo->canhões[jogo->total_canhões++] = cópia;
    } else if (cat == ELEMENTO_CHAVE && (size_t)idx < jogo->total_chaves && jogo->total_chaves < MÁX_CHAVES) {
        Chave cópia = jogo->chaves[idx];
        cópia.posição = pos;
        cópia.posição_base = pos;
        ed->índice_selecionado = (int)jogo->total_chaves;
        jogo->chaves[jogo->total_chaves++] = cópia;
    } else if (cat == ELEMENTO_POWERUP && (size_t)idx < jogo->total_powerups && jogo->total_powerups < MÁX_POWERUPS) {
        PowerUp cópia = jogo->powerups[idx];
        cópia.posição = pos;
        cópia.posição_base = pos;
        ed->índice_selecionado = (int)jogo->total_powerups;
        jogo->powerups[jogo->total_powerups++] = cópia;
    } else if (cat == ELEMENTO_PONTO_CONTROLO && (size_t)idx < jogo->total_pontos_controlo && jogo->total_pontos_controlo < MÁX_PONTOS_CONTROLO) {
        PontoControlo cópia = jogo->pontos_controlo[idx];
        cópia.posição = pos;
        cópia.posição_renascimento = (Vetor3){ pos.x, pos.y + 1.4f, pos.z };
        ed->índice_selecionado = (int)jogo->total_pontos_controlo;
        jogo->pontos_controlo[jogo->total_pontos_controlo++] = cópia;
    } else if (cat == ELEMENTO_TIROLESA && (size_t)idx < jogo->total_tirolesas && jogo->total_tirolesas < MÁX_TIROLESAS) {
        Tirolesa cópia = jogo->tirolesas[idx];
        Vetor3 centro = vetor3_escalar(vetor3_somar(cópia.ponto_inicial, cópia.ponto_final), 0.5f);
        Vetor3 delta = vetor3_subtrair(pos, centro);
        cópia.ponto_inicial = vetor3_somar(cópia.ponto_inicial, delta);
        cópia.ponto_final = vetor3_somar(cópia.ponto_final, delta);
        ed->índice_selecionado = (int)jogo->total_tirolesas;
        jogo->tirolesas[jogo->total_tirolesas++] = cópia;
    } else if (cat == ELEMENTO_GANCHO && (size_t)idx < jogo->total_ganchos && jogo->total_ganchos < MÁX_GANCHOS) {
        Gancho cópia = jogo->ganchos[idx];
        cópia.posição = pos;
        ed->índice_selecionado = (int)jogo->total_ganchos;
        jogo->ganchos[jogo->total_ganchos++] = cópia;
    } else if (cat == ELEMENTO_INTERRUPTOR && (size_t)idx < jogo->total_interruptores && jogo->total_interruptores < MÁX_INTERRUPTORES) {
        Interruptor cópia = jogo->interruptores[idx];
        cópia.posição = pos;
        ed->índice_selecionado = (int)jogo->total_interruptores;
        jogo->interruptores[jogo->total_interruptores++] = cópia;
    } else {
        return;
    }

    editor_registar_histórico(jogo);
    tocar_som(áudio, SOM_PONTO_CONTROLO);
}

static void editor_remover_selecionado(EstadoJogo* jogo, SistemaÁudio* áudio) {
    EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    if (idx < 0) return;

    CategoriaElementoEditor cat = ed->categoria_selecionada;
    if (cat == ELEMENTO_PLATAFORMA && jogo->total_plataformas > 1 && (size_t)idx < jogo->total_plataformas) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_plataformas; i++) jogo->plataformas[i - 1] = jogo->plataformas[i];
        jogo->total_plataformas--;
    } else if (cat == ELEMENTO_COLECIONÁVEL && (size_t)idx < jogo->total_colecionáveis) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_colecionáveis; i++) jogo->colecionáveis[i - 1] = jogo->colecionáveis[i];
        jogo->total_colecionáveis--;
    } else if (cat == ELEMENTO_INIMIGO && (size_t)idx < jogo->total_inimigos) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_inimigos; i++) jogo->inimigos[i - 1] = jogo->inimigos[i];
        jogo->total_inimigos--;
    } else if (cat == ELEMENTO_VENTOINHA && (size_t)idx < jogo->total_ventoinhas) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_ventoinhas; i++) jogo->ventoinhas[i - 1] = jogo->ventoinhas[i];
        jogo->total_ventoinhas--;
    } else if (cat == ELEMENTO_CANHÃO && (size_t)idx < jogo->total_canhões) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_canhões; i++) jogo->canhões[i - 1] = jogo->canhões[i];
        jogo->total_canhões--;
    } else if (cat == ELEMENTO_CHAVE && (size_t)idx < jogo->total_chaves) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_chaves; i++) jogo->chaves[i - 1] = jogo->chaves[i];
        jogo->total_chaves--;
    } else if (cat == ELEMENTO_POWERUP && (size_t)idx < jogo->total_powerups) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_powerups; i++) jogo->powerups[i - 1] = jogo->powerups[i];
        jogo->total_powerups--;
    } else if (cat == ELEMENTO_PONTO_CONTROLO && (size_t)idx < jogo->total_pontos_controlo) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_pontos_controlo; i++) jogo->pontos_controlo[i - 1] = jogo->pontos_controlo[i];
        jogo->total_pontos_controlo--;
    } else if (cat == ELEMENTO_TIROLESA && (size_t)idx < jogo->total_tirolesas) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_tirolesas; i++) jogo->tirolesas[i - 1] = jogo->tirolesas[i];
        jogo->total_tirolesas--;
    } else if (cat == ELEMENTO_GANCHO && (size_t)idx < jogo->total_ganchos) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_ganchos; i++) jogo->ganchos[i - 1] = jogo->ganchos[i];
        jogo->total_ganchos--;
    } else if (cat == ELEMENTO_INTERRUPTOR && (size_t)idx < jogo->total_interruptores) {
        for (size_t i = (size_t)idx + 1; i < jogo->total_interruptores; i++) jogo->interruptores[i - 1] = jogo->interruptores[i];
        jogo->total_interruptores--;
    } else {
        return;
    }

    ed->índice_selecionado = -1;
    editor_registar_histórico(jogo);
    tocar_som(áudio, SOM_PLATAFORMA_FRÁGIL);
}

static void editor_inserir_elemento(EstadoJogo* jogo, SistemaÁudio* áudio) {
    EstadoEditor* ed = &jogo->editor;
    Vetor3 pos = ed->cursor;
    bool inseriu = false;

    if (ed->categoria == ELEMENTO_PLATAFORMA && jogo->total_plataformas < MÁX_PLATAFORMAS) {
        TipoPlataforma tipo = (TipoPlataforma)(ed->subtipo % TOTAL_TIPOS_PLATAFORMA);
        ed->índice_selecionado    = (int)jogo->total_plataformas;
        ed->categoria_selecionada = ELEMENTO_PLATAFORMA;
        jogo->plataformas[jogo->total_plataformas++] = (Entidade){
            .tipo = tipo, .posição = pos, .posição_base = pos, .tamanho = { 2.0f, 0.45f, 2.0f },
            .cor = obter_cor_plataforma_editor(tipo), .duração_visível = 2.0f, .duração_oculta = 1.4f,
            .canal_fechadura = 1, .canal_interruptor = 1, .canal_portal = 1,
            .velocidade_esteira = { 0.0f, 0.0f, 4.5f }
        };
        inseriu = true;
        tocar_som(áudio, SOM_PONTO_CONTROLO);
    } else if (ed->categoria == ELEMENTO_COLECIONÁVEL && jogo->total_colecionáveis < MÁX_COLECIONÁVEIS) {
        ed->índice_selecionado    = (int)jogo->total_colecionáveis;
        ed->categoria_selecionada = ELEMENTO_COLECIONÁVEL;
        jogo->colecionáveis[jogo->total_colecionáveis++] = (Colecionável){ .posição = pos, .posição_base = pos, .valor_pontos = 250 };
        inseriu = true;
        tocar_som(áudio, SOM_COLECIONÁVEL);
    } else if (ed->categoria == ELEMENTO_INIMIGO && jogo->total_inimigos < MÁX_INIMIGOS) {
        TipoInimigo tipo = (TipoInimigo)(ed->subtipo % TOTAL_TIPOS_INIMIGO);
        ed->índice_selecionado    = (int)jogo->total_inimigos;
        ed->categoria_selecionada = ELEMENTO_INIMIGO;
        jogo->inimigos[jogo->total_inimigos++] = (Inimigo){
            .tipo = tipo, .posição = pos, .ponto_inicial = { pos.x - 2.0f, pos.y, pos.z }, .ponto_final = { pos.x + 2.0f, pos.y, pos.z },
            .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 1.6f, .direção = 1, .raio_deteção = 8.0f,
            .intervalo_disparo = 2.0f, .blindagem_ativa = (tipo == INIMIGO_BLINDADO)
        };
        inseriu = true;
        tocar_som(áudio, SOM_DANO);
    } else if (ed->categoria == ELEMENTO_VENTOINHA && jogo->total_ventoinhas < MÁX_VENTOINHAS) {
        ed->índice_selecionado    = (int)jogo->total_ventoinhas;
        ed->categoria_selecionada = ELEMENTO_VENTOINHA;
        jogo->ventoinhas[jogo->total_ventoinhas++] = (Ventoinha){ .posição = pos, .tamanho_base = { 1.5f, 0.25f, 1.5f }, .altura_corrente = 6.5f, .força_ascendente = 48.0f };
        inseriu = true;
        tocar_som(áudio, SOM_INTERRUPTOR);
    } else if (ed->categoria == ELEMENTO_CANHÃO && jogo->total_canhões < MÁX_CANHÕES) {
        ed->índice_selecionado    = (int)jogo->total_canhões;
        ed->categoria_selecionada = ELEMENTO_CANHÃO;
        jogo->canhões[jogo->total_canhões++] = (Canhão){ .posição = pos, .direção_disparo = { 1.0f, 0.0f, 0.0f }, .intervalo_disparo = 2.0f, .velocidade_projétil = 8.0f, .duração_projétil = 1.5f };
        inseriu = true;
        tocar_som(áudio, SOM_DISPARO_CANHÃO);
    } else if (ed->categoria == ELEMENTO_CHAVE && jogo->total_chaves < MÁX_CHAVES) {
        ed->índice_selecionado    = (int)jogo->total_chaves;
        ed->categoria_selecionada = ELEMENTO_CHAVE;
        jogo->chaves[jogo->total_chaves++] = (Chave){ .posição = pos, .posição_base = pos, .canal_fechadura = 1, .cor = 0xFFD166FF };
        inseriu = true;
        tocar_som(áudio, SOM_CHAVE);
    } else if (ed->categoria == ELEMENTO_POWERUP && jogo->total_powerups < MÁX_POWERUPS) {
        TipoPowerUp tipo = (TipoPowerUp)((ed->subtipo % (TOTAL_TIPOS_POWERUP - 1)) + 1);
        ed->índice_selecionado    = (int)jogo->total_powerups;
        ed->categoria_selecionada = ELEMENTO_POWERUP;
        jogo->powerups[jogo->total_powerups++] = (PowerUp){ .tipo = tipo, .posição = pos, .posição_base = pos, .duração_efeito = 9.0f };
        inseriu = true;
        tocar_som(áudio, SOM_POWERUP);
    } else if (ed->categoria == ELEMENTO_PONTO_CONTROLO && jogo->total_pontos_controlo < MÁX_PONTOS_CONTROLO) {
        ed->índice_selecionado    = (int)jogo->total_pontos_controlo;
        ed->categoria_selecionada = ELEMENTO_PONTO_CONTROLO;
        jogo->pontos_controlo[jogo->total_pontos_controlo++] = (PontoControlo){ .posição = pos, .posição_renascimento = { pos.x, pos.y + 1.4f, pos.z } };
        inseriu = true;
        tocar_som(áudio, SOM_PONTO_CONTROLO);
    } else if (ed->categoria == ELEMENTO_OBJETIVO) {
        ed->índice_selecionado    = 0;
        ed->categoria_selecionada = ELEMENTO_OBJETIVO;
        jogo->objetivo.posição    = pos;
        inseriu = true;
        tocar_som(áudio, SOM_OBJETIVO);
    } else if (ed->categoria == ELEMENTO_TIROLESA && jogo->total_tirolesas < MÁX_TIROLESAS) {
        ed->índice_selecionado    = (int)jogo->total_tirolesas;
        ed->categoria_selecionada = ELEMENTO_TIROLESA;
        jogo->tirolesas[jogo->total_tirolesas++] = (Tirolesa){
            .ponto_inicial = { pos.x - 3.5f, pos.y + 2.0f, pos.z },
            .ponto_final   = { pos.x + 3.5f, pos.y + 1.2f, pos.z },
            .velocidade    = 10.0f,
            .cor           = 0xFFD166FF
        };
        inseriu = true;
        tocar_som(áudio, SOM_TIROLESA);
    } else if (ed->categoria == ELEMENTO_GANCHO && jogo->total_ganchos < MÁX_GANCHOS) {
        ed->índice_selecionado    = (int)jogo->total_ganchos;
        ed->categoria_selecionada = ELEMENTO_GANCHO;
        jogo->ganchos[jogo->total_ganchos++] = (Gancho){
            .posição = { pos.x, pos.y + 3.5f, pos.z },
            .alcance = 11.5f,
            .cor     = 0x00F5D4FF
        };
        inseriu = true;
        tocar_som(áudio, SOM_GANCHO);
    } else if (ed->categoria == ELEMENTO_INTERRUPTOR && jogo->total_interruptores < MÁX_INTERRUPTORES) {
        int canal = (ed->subtipo % (int)MÁX_INTERRUPTORES) + 1;
        ed->índice_selecionado    = (int)jogo->total_interruptores;
        ed->categoria_selecionada = ELEMENTO_INTERRUPTOR;
        jogo->interruptores[jogo->total_interruptores++] = (Interruptor){
            .posição       = pos,
            .tamanho_base  = { 0.85f, 0.15f, 0.85f },
            .canal_alvo    = canal,
            .duração_ativa = 8.0f
        };
        inseriu = true;
        tocar_som(áudio, SOM_INTERRUPTOR);
    }

    if (inseriu) {
        editor_registar_histórico(jogo);
    }
}

static void editor_remover_último_elemento(EstadoJogo* jogo, SistemaÁudio* áudio) {
    CategoriaElementoEditor cat = jogo->editor.categoria;
    bool removeu = false;

    if (cat == ELEMENTO_PLATAFORMA && jogo->total_plataformas > 1) {
        jogo->total_plataformas--;
        removeu = true;
    } else if (cat == ELEMENTO_COLECIONÁVEL && jogo->total_colecionáveis > 0) {
        jogo->total_colecionáveis--;
        removeu = true;
    } else if (cat == ELEMENTO_INIMIGO && jogo->total_inimigos > 0) {
        jogo->total_inimigos--;
        removeu = true;
    } else if (cat == ELEMENTO_VENTOINHA && jogo->total_ventoinhas > 0) {
        jogo->total_ventoinhas--;
        removeu = true;
    } else if (cat == ELEMENTO_CANHÃO && jogo->total_canhões > 0) {
        jogo->total_canhões--;
        removeu = true;
    } else if (cat == ELEMENTO_CHAVE && jogo->total_chaves > 0) {
        jogo->total_chaves--;
        removeu = true;
    } else if (cat == ELEMENTO_POWERUP && jogo->total_powerups > 0) {
        jogo->total_powerups--;
        removeu = true;
    } else if (cat == ELEMENTO_PONTO_CONTROLO && jogo->total_pontos_controlo > 0) {
        jogo->total_pontos_controlo--;
        removeu = true;
    } else if (cat == ELEMENTO_TIROLESA && jogo->total_tirolesas > 0) {
        jogo->total_tirolesas--;
        removeu = true;
    } else if (cat == ELEMENTO_GANCHO && jogo->total_ganchos > 0) {
        jogo->total_ganchos--;
        removeu = true;
    } else if (cat == ELEMENTO_INTERRUPTOR && jogo->total_interruptores > 0) {
        jogo->total_interruptores--;
        removeu = true;
    }

    if (removeu) {
        jogo->editor.índice_selecionado = -1;
        editor_registar_histórico(jogo);
        tocar_som(áudio, SOM_PLATAFORMA_FRÁGIL);
    }
}

static void editor_ajustar_plataforma_selecionada(EstadoJogo* jogo, Vetor3 delta_tamanho, float delta_rot_y) {
    EstadoEditor* ed = &jogo->editor;
    if (ed->categoria_selecionada != ELEMENTO_PLATAFORMA) return;
    int idx = ed->índice_selecionado;
    if (idx < 0 || (size_t)idx >= jogo->total_plataformas) return;

    Entidade* plat = &jogo->plataformas[idx];
    plat->tamanho.x = máximo(0.35f, plat->tamanho.x + delta_tamanho.x);
    plat->tamanho.y = máximo(0.20f, plat->tamanho.y + delta_tamanho.y);
    plat->tamanho.z = máximo(0.35f, plat->tamanho.z + delta_tamanho.z);
    plat->rotação.y = matemática_normalizar_ângulo(plat->rotação.y + delta_rot_y);
    editor_registar_histórico(jogo);
}

static void editor_atualizar_borda_câmara(
    EstadoJogo* jogo,
    int largura_tela,
    int altura_tela,
    float delta_tempo
) {
    EstadoEditor* ed = &jogo->editor;
    if (ed->a_rodar_câmara || ed->modo_arrasto != ARRASTO_NENHUM || largura_tela <= 0 || altura_tela <= 0) return;

    constexpr float MARGEM_BORDA = 40.0f;
    constexpr float VELOCIDADE_DESLOCAMENTO = 10.0f;

    float mov_x = 0.0f;
    float mov_z = 0.0f;

    if (ed->rato_x >= 0.0f && ed->rato_x < MARGEM_BORDA) {
        mov_x = -((MARGEM_BORDA - ed->rato_x) / MARGEM_BORDA);
    } else if (ed->rato_x > (float)largura_tela - MARGEM_BORDA && ed->rato_x <= (float)largura_tela) {
        mov_x = (ed->rato_x - ((float)largura_tela - MARGEM_BORDA)) / MARGEM_BORDA;
    }

    bool na_barra_hud = (ed->rato_x < 550.0f && ed->rato_y < 100.0f);
    if (!na_barra_hud) {
        if (ed->rato_y >= 0.0f && ed->rato_y < MARGEM_BORDA) {
            mov_z = ((MARGEM_BORDA - ed->rato_y) / MARGEM_BORDA);
        } else if (ed->rato_y > (float)altura_tela - MARGEM_BORDA && ed->rato_y <= (float)altura_tela) {
            mov_z = -((ed->rato_y - ((float)altura_tela - MARGEM_BORDA)) / MARGEM_BORDA);
        }
    }

    if (valor_absoluto(mov_x) > 0.0f || valor_absoluto(mov_z) > 0.0f) {
        float seno_g = matemática_seno(jogo->câmara.guinada);
        float coss_g = matemática_cosseno(jogo->câmara.guinada);

        Vetor3 frente_horiz  = { seno_g, 0.0f, coss_g };
        Vetor3 direita_horiz = { coss_g, 0.0f, -seno_g };

        Vetor3 deslocamento = vetor3_somar(
            vetor3_escalar(direita_horiz, mov_x * VELOCIDADE_DESLOCAMENTO * delta_tempo),
            vetor3_escalar(frente_horiz, mov_z * VELOCIDADE_DESLOCAMENTO * delta_tempo)
        );
        ed->alvo_câmara = vetor3_somar(ed->alvo_câmara, deslocamento);
    }
}

static void atualizar_editor(EstadoJogo* jogo, float delta_tempo) {
    EstadoEditor* ed = &jogo->editor;

    jogo->tempo_decorrido += delta_tempo;
    if (ed->temporizador_guardado > 0.0f) {
        ed->temporizador_guardado = máximo(0.0f, ed->temporizador_guardado - delta_tempo);
    }

    Entidade foco_câmara = {
        .posição = { ed->alvo_câmara.x, ed->altura_plano_construção, ed->alvo_câmara.z }
    };
    atualizar_câmara(&jogo->câmara, foco_câmara, POWERUP_NENHUM, delta_tempo);
}

static void processar_tecla_editor(
    SDL_Scancode tecla,
    const bool* estado_teclado,
    EstadoJogo* jogo,
    SistemaÁudio* áudio
) {
    EstadoEditor* ed = &jogo->editor;
    bool ctrl  = estado_teclado[SDL_SCANCODE_LCTRL] || estado_teclado[SDL_SCANCODE_RCTRL];
    bool shift = estado_teclado[SDL_SCANCODE_LSHIFT] || estado_teclado[SDL_SCANCODE_RSHIFT];

    if (ctrl && tecla == SDL_SCANCODE_Z) {
        editor_desfazer_ou_refazer(jogo, áudio, shift);
        return;
    }
    if (ctrl && tecla == SDL_SCANCODE_Y) {
        editor_desfazer_ou_refazer(jogo, áudio, true);
        return;
    }

    if (tecla == SDL_SCANCODE_TAB) {
        ed->categoria = (CategoriaElementoEditor)((ed->categoria + 1) % TOTAL_CATEGORIAS_EDITOR);
        ed->subtipo = 0;
        tocar_som(áudio, SOM_COLECIONÁVEL);
    } else if (tecla >= SDL_SCANCODE_1 && tecla <= SDL_SCANCODE_9) {
        ed->categoria = (CategoriaElementoEditor)(tecla - SDL_SCANCODE_1);
        ed->subtipo = 0;
        tocar_som(áudio, SOM_COLECIONÁVEL);
    } else if (tecla == SDL_SCANCODE_R) {
        ed->subtipo++;
        tocar_som(áudio, SOM_INTERRUPTOR);
    } else if (tecla == SDL_SCANCODE_F) {
        if (ed->índice_alvo_raio >= 0) {
            ed->índice_selecionado    = ed->índice_alvo_raio;
            ed->categoria_selecionada = ed->categoria_alvo_raio;
            ed->categoria             = ed->categoria_alvo_raio;
            tocar_som(áudio, SOM_CHAVE);
        }
    } else if (tecla == SDL_SCANCODE_C) {
        editor_duplicar_selecionado(jogo, áudio);
    } else if (tecla == SDL_SCANCODE_DELETE) {
        editor_remover_selecionado(jogo, áudio);
    } else if (tecla == SDL_SCANCODE_G) {
        ed->grelha_ativa = !ed->grelha_ativa;
        if (ed->grelha_ativa && ed->passo_grelha > 0.05f) {
            float p = ed->passo_grelha;
            ed->cursor.x = (float)((int)(ed->cursor.x / p + (ed->cursor.x >= 0 ? 0.5f : -0.5f))) * p;
            ed->cursor.y = (float)((int)(ed->cursor.y / p + (ed->cursor.y >= 0 ? 0.5f : -0.5f))) * p;
            ed->cursor.z = (float)((int)(ed->cursor.z / p + (ed->cursor.z >= 0 ? 0.5f : -0.5f))) * p;
        }
        tocar_som(áudio, SOM_ATERRAGEM);
    } else if (tecla == SDL_SCANCODE_RETURN || tecla == SDL_SCANCODE_E) {
        if (ed->grelha_ativa && ed->passo_grelha > 0.05f) {
            float p = ed->passo_grelha;
            ed->cursor.x = (float)((int)(ed->cursor.x / p + (ed->cursor.x >= 0 ? 0.5f : -0.5f))) * p;
            ed->cursor.y = (float)((int)(ed->cursor.y / p + (ed->cursor.y >= 0 ? 0.5f : -0.5f))) * p;
            ed->cursor.z = (float)((int)(ed->cursor.z / p + (ed->cursor.z >= 0 ? 0.5f : -0.5f))) * p;
        }
        editor_inserir_elemento(jogo, áudio);
    } else if (tecla == SDL_SCANCODE_BACKSPACE || tecla == SDL_SCANCODE_X) {
        if (ed->índice_selecionado >= 0 && shift) editor_remover_selecionado(jogo, áudio);
        else editor_remover_último_elemento(jogo, áudio);
    } else if (tecla == SDL_SCANCODE_LEFTBRACKET && jogo->total_plataformas > 0) {
        ed->categoria_selecionada = ELEMENTO_PLATAFORMA;
        ed->índice_selecionado = (ed->índice_selecionado <= 0) ? ((int)jogo->total_plataformas - 1) : (ed->índice_selecionado - 1);
    } else if (tecla == SDL_SCANCODE_RIGHTBRACKET && jogo->total_plataformas > 0) {
        ed->categoria_selecionada = ELEMENTO_PLATAFORMA;
        ed->índice_selecionado = (ed->índice_selecionado + 1) % (int)jogo->total_plataformas;
    } else if (tecla == SDL_SCANCODE_RIGHT) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.25f, 0.0f, 0.0f }, 0.0f);
    } else if (tecla == SDL_SCANCODE_LEFT) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ -0.25f, 0.0f, 0.0f }, 0.0f);
    } else if (tecla == SDL_SCANCODE_UP) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f, 0.25f }, 0.0f);
    } else if (tecla == SDL_SCANCODE_DOWN) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f, -0.25f }, 0.0f);
    } else if (tecla == SDL_SCANCODE_PAGEUP) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.15f, 0.0f }, 0.0f);
    } else if (tecla == SDL_SCANCODE_PAGEDOWN) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, -0.15f, 0.0f }, 0.0f);
    } else if (tecla == SDL_SCANCODE_T) {
        editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f, 0.0f }, PI * 0.125f);
    } else if (tecla == SDL_SCANCODE_P) {
        editor_mover_selecionado_para_cursor(jogo, áudio);
    } else if (tecla == SDL_SCANCODE_F5) {
        exportar_nível_para_ficheiro(jogo);
        ed->temporizador_guardado = 2.0f;
        tocar_som(áudio, SOM_OBJETIVO);
    } else if (tecla == SDL_SCANCODE_F6) {
        guardar_nível_dinâmico(jogo);
        ed->temporizador_guardado = 2.0f;
        tocar_som(áudio, SOM_PONTO_CONTROLO);
    } else if (tecla == SDL_SCANCODE_F7) {
        if (carregar_nível_dinâmico_ficheiro(jogo)) {
            ed->histórico_inicializado = false;
            editor_registar_histórico(jogo);
            tocar_som(áudio, SOM_OBJETIVO);
        }
    }
}

static void renderizar_grelha_plano_editor(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    const EstadoEditor* ed = &jogo->editor;
    float passo = (ed->passo_grelha > 0.05f) ? ed->passo_grelha : 0.5f;
    float y_plano = ed->altura_plano_construção;

    int cx = (int)(ed->cursor.x / passo + (ed->cursor.x >= 0.0f ? 0.5f : -0.5f));
    int cz = (int)(ed->cursor.z / passo + (ed->cursor.z >= 0.0f ? 0.5f : -0.5f));
    float centro_x = (float)cx * passo;
    float centro_z = (float)cz * passo;

    constexpr int RAIO_CÉLULAS = 8;
    float meio_comprimento = (float)RAIO_CÉLULAS * passo;
    uint32_t cor_base = ed->grelha_ativa ? 0x00F5D430u : 0x8D99AE22u;

    for (int i = -RAIO_CÉLULAS; i <= RAIO_CÉLULAS; i++) {
        bool linha_central = (i == 0);
        float espessura = linha_central ? 0.024f : 0.012f;
        uint32_t cor_linha = linha_central ? 0xFFD16655u : cor_base;

        float pos_z = centro_z + (float)i * passo;
        Entidade linha_x = {
            .posição = { centro_x, y_plano, pos_z },
            .tamanho = { meio_comprimento, 0.008f, espessura },
            .cor     = cor_linha
        };
        desenhar_caixa(tela, linha_x, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);

        float pos_x = centro_x + (float)i * passo;
        Entidade linha_z = {
            .posição = { pos_x, y_plano, centro_z },
            .tamanho = { espessura, 0.008f, meio_comprimento },
            .cor     = cor_linha
        };
        desenhar_caixa(tela, linha_z, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }
}

static void renderizar_editor_3d(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    if (jogo->fase_atual != FASE_EDITOR) return;

    renderizar_grelha_plano_editor(tela, jogo, vista_projeção, direção_luz);

    const EstadoEditor* ed = &jogo->editor;
    float pulso = 0.85f + 0.15f * matemática_seno(jogo->tempo_decorrido * 8.0f);

    if (ed->modo_arrasto == ARRASTO_NENHUM && ed->ponto_secundário_alvo == ARRASTO_NENHUM) {
        Entidade cursor_cubo = {
            .posição = ed->cursor,
            .tamanho = { 0.35f * pulso, 0.35f * pulso, 0.35f * pulso },
            .rotação = { 0.0f, jogo->tempo_decorrido * 2.0f, 0.0f },
            .cor     = 0x00F5D488u
        };
        desenhar_sombra_projetada(tela, cursor_cubo, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
        desenhar_caixa(tela, cursor_cubo, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }

    Vetor3 pos_alvo, tam_alvo, rot_alvo;
    if (ed->índice_alvo_raio >= 0 &&
        editor_obter_caixa_elemento(jogo, ed->categoria_alvo_raio, ed->índice_alvo_raio, &pos_alvo, &tam_alvo, &rot_alvo)) {
        Entidade mira = {
            .posição = pos_alvo,
            .tamanho = { tam_alvo.x + 0.06f, tam_alvo.y + 0.06f, tam_alvo.z + 0.06f },
            .rotação = rot_alvo,
            .cor     = 0x00F5D444u
        };
        desenhar_caixa(tela, mira, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    }

    Vetor3 pos_sel, tam_sel, rot_sel;
    if (ed->índice_selecionado >= 0 &&
        editor_obter_caixa_elemento(jogo, ed->categoria_selecionada, ed->índice_selecionado, &pos_sel, &tam_sel, &rot_sel)) {
        Entidade destaque = {
            .posição = pos_sel,
            .tamanho = { tam_sel.x + 0.10f, tam_sel.y + 0.10f, tam_sel.z + 0.10f },
            .rotação = rot_sel,
            .cor     = 0xFFD16666u
        };
        desenhar_caixa(tela, destaque, vista_projeção, jogo->câmara.posição, direção_luz, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
        renderizar_pegas_secundárias_editor(tela, jogo, vista_projeção, direção_luz);
    }
}

static bool editor_obter_retângulo_botão_propriedade(
    AçãoBotãoEditor ação,
    int largura_tela,
    int* out_x,
    int* out_y,
    int* out_largura,
    int* out_altura
) {
    int x_painel = largura_tela - 228;
    if (x_painel < 550) x_painel = 550;

    if (ação == BOTÃO_PROP_DESSELECIONAR) {
        *out_x = x_painel + 182;
        *out_y = 100;
        *out_largura = 24;
        *out_altura  = 20;
        return true;
    }

    if (ação >= BOTÃO_PROP_POS_X_MENOS && ação <= BOTÃO_PROP_EXTRA_MAIS) {
        int idx_prop = (int)ação - (int)BOTÃO_PROP_POS_X_MENOS;
        int linha    = idx_prop / 2;
        bool é_mais  = (idx_prop % 2) != 0;

        *out_x = é_mais ? (x_painel + 182) : (x_painel + 66);
        *out_y = 128 + linha * 28;
        *out_largura = 24;
        *out_altura  = 22;
        return true;
    }

    return false;
}

static bool editor_obter_retângulo_botão(
    AçãoBotãoEditor ação,
    int largura_tela,
    int* out_x,
    int* out_y,
    int* out_largura,
    int* out_altura
) {
    if (ação >= BOTÃO_EDITOR_CATEGORIA_BASE && ação < BOTÃO_EDITOR_CATEGORIA_BASE + (int)TOTAL_CATEGORIAS_EDITOR) {
        int índice = (int)ação - (int)BOTÃO_EDITOR_CATEGORIA_BASE;
        *out_x = 26 + índice * 30;
        *out_y = 26;
        *out_largura = 24;
        *out_altura  = 18;
        return true;
    }

    if (editor_obter_retângulo_botão_propriedade(ação, largura_tela, out_x, out_y, out_largura, out_altura)) {
        return true;
    }

    typedef struct {
        AçãoBotãoEditor id;
        int x, y, l, a;
    } GeometriaBotão;

    static constexpr GeometriaBotão BOTÕES[] = {
        { BOTÃO_EDITOR_SUBTIPO_MENOS,   26, 54, 22, 22 },
        { BOTÃO_EDITOR_SUBTIPO_MAIS,    86, 54, 22, 22 },
        { BOTÃO_EDITOR_PLANO_DESCER,   122, 54, 22, 22 },
        { BOTÃO_EDITOR_PLANO_SUBIR,    148, 54, 22, 22 },
        { BOTÃO_EDITOR_ZOOM_APROXIMAR, 184, 54, 22, 22 },
        { BOTÃO_EDITOR_ZOOM_AFASTAR,   210, 54, 22, 22 },
        { BOTÃO_EDITOR_GRELHA,         246, 54, 24, 22 },
        { BOTÃO_EDITOR_DESFAZER,       402, 26, 26, 22 },
        { BOTÃO_EDITOR_REFAZER,        432, 26, 26, 22 },
        { BOTÃO_EDITOR_DUPLICAR,       466, 26, 26, 22 },
        { BOTÃO_EDITOR_APAGAR,         496, 26, 26, 22 },
        { BOTÃO_EDITOR_GUARDAR,        402, 54, 36, 22 },
        { BOTÃO_EDITOR_CARREGAR,       442, 54, 36, 22 },
        { BOTÃO_EDITOR_TESTAR,         486, 54, 36, 22 },
    };

    for (size_t i = 0; i < sizeof(BOTÕES) / sizeof(BOTÕES[0]); i++) {
        if (BOTÕES[i].id == ação) {
            *out_x = BOTÕES[i].x;
            *out_y = BOTÕES[i].y;
            *out_largura = BOTÕES[i].l;
            *out_altura  = BOTÕES[i].a;
            return true;
        }
    }
    return false;
}

static AçãoBotãoEditor editor_obter_botão_sob_rato(
    const EstadoJogo* jogo,
    int largura_tela,
    float rato_x,
    float rato_y
) {
    int mx = (int)rato_x;
    int my = (int)rato_y;

    for (int i = 0; i < (int)TOTAL_CATEGORIAS_EDITOR; i++) {
        AçãoBotãoEditor ação = (AçãoBotãoEditor)((int)BOTÃO_EDITOR_CATEGORIA_BASE + i);
        int bx, by, bl, ba;
        if (editor_obter_retângulo_botão(ação, largura_tela, &bx, &by, &bl, &ba) &&
            mx >= bx && mx < bx + bl && my >= by && my < by + ba) {
            return ação;
        }
    }

    static constexpr AçãoBotãoEditor AÇÕES[] = {
        BOTÃO_EDITOR_SUBTIPO_MENOS, BOTÃO_EDITOR_SUBTIPO_MAIS,
        BOTÃO_EDITOR_PLANO_DESCER, BOTÃO_EDITOR_PLANO_SUBIR,
        BOTÃO_EDITOR_ZOOM_APROXIMAR, BOTÃO_EDITOR_ZOOM_AFASTAR,
        BOTÃO_EDITOR_GRELHA, BOTÃO_EDITOR_DESFAZER, BOTÃO_EDITOR_REFAZER,
        BOTÃO_EDITOR_DUPLICAR, BOTÃO_EDITOR_APAGAR,
        BOTÃO_EDITOR_GUARDAR, BOTÃO_EDITOR_CARREGAR, BOTÃO_EDITOR_TESTAR
    };

    for (size_t i = 0; i < sizeof(AÇÕES) / sizeof(AÇÕES[0]); i++) {
        int bx, by, bl, ba;
        if (editor_obter_retângulo_botão(AÇÕES[i], largura_tela, &bx, &by, &bl, &ba) &&
            mx >= bx && mx < bx + bl && my >= by && my < by + ba) {
            return AÇÕES[i];
        }
    }

    if (jogo->editor.índice_selecionado >= 0) {
        bool é_plataforma = (jogo->editor.categoria_selecionada == ELEMENTO_PLATAFORMA);
        for (int p = (int)BOTÃO_PROP_POS_X_MENOS; p <= (int)BOTÃO_PROP_DESSELECIONAR; p++) {
            AçãoBotãoEditor ação = (AçãoBotãoEditor)p;
            int bx, by, bl, ba;
            if (!editor_obter_retângulo_botão(ação, largura_tela, &bx, &by, &bl, &ba)) continue;

            if (!é_plataforma && ação >= BOTÃO_PROP_TAM_X_MENOS && ação <= BOTÃO_PROP_ROT_Y_MAIS) {
                continue;
            }
            if (!é_plataforma && (ação == BOTÃO_PROP_EXTRA_MENOS || ação == BOTÃO_PROP_EXTRA_MAIS)) {
                by = 128 + 3 * 28;
            }

            if (mx >= bx && mx < bx + bl && my >= by && my < by + ba) {
                return ação;
            }
        }
    }

    return BOTÃO_EDITOR_NENHUM;
}

static void editor_ajustar_extra_selecionado(EstadoJogo* jogo, int sinal) {
    EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    CategoriaElementoEditor cat = ed->categoria_selecionada;

    if (cat == ELEMENTO_PLATAFORMA && (size_t)idx < jogo->total_plataformas) {
        Entidade* p = &jogo->plataformas[idx];
        if (p->tipo == PLATAFORMA_FECHADURA) {
            p->canal_fechadura = (p->canal_fechadura + sinal < 1) ? 1 : (p->canal_fechadura + sinal);
        } else if (p->tipo == PLATAFORMA_INTERRUPTOR) {
            p->canal_interruptor = (p->canal_interruptor + sinal < 1) ? 1 : (p->canal_interruptor + sinal);
        } else if (p->tipo == PLATAFORMA_PORTAL) {
            p->canal_portal = (p->canal_portal + sinal < 1) ? 1 : (p->canal_portal + sinal);
        } else {
            p->tipo = (TipoPlataforma)(((int)p->tipo + sinal + (int)TOTAL_TIPOS_PLATAFORMA) % (int)TOTAL_TIPOS_PLATAFORMA);
            p->cor  = obter_cor_plataforma_editor(p->tipo);
            p->destruída = (p->tipo == PLATAFORMA_INTERRUPTOR);
        }
    } else if (cat == ELEMENTO_COLECIONÁVEL && (size_t)idx < jogo->total_colecionáveis) {
        int val = jogo->colecionáveis[idx].valor_pontos + sinal * 50;
        jogo->colecionáveis[idx].valor_pontos = val < 50 ? 50 : val;
    } else if (cat == ELEMENTO_CHAVE && (size_t)idx < jogo->total_chaves) {
        int c = jogo->chaves[idx].canal_fechadura + sinal;
        jogo->chaves[idx].canal_fechadura = c < 1 ? 1 : c;
    } else if (cat == ELEMENTO_VENTOINHA && (size_t)idx < jogo->total_ventoinhas) {
        jogo->ventoinhas[idx].altura_corrente = máximo(2.0f, jogo->ventoinhas[idx].altura_corrente + (float)sinal * 0.5f);
    } else if (cat == ELEMENTO_INIMIGO && (size_t)idx < jogo->total_inimigos) {
        jogo->inimigos[idx].velocidade = máximo(0.5f, jogo->inimigos[idx].velocidade + (float)sinal * 0.25f);
    } else if (cat == ELEMENTO_CANHÃO && (size_t)idx < jogo->total_canhões) {
        jogo->canhões[idx].intervalo_disparo = máximo(0.5f, jogo->canhões[idx].intervalo_disparo + (float)sinal * 0.25f);
    } else if (cat == ELEMENTO_TIROLESA && (size_t)idx < jogo->total_tirolesas) {
        jogo->tirolesas[idx].velocidade = máximo(2.0f, jogo->tirolesas[idx].velocidade + (float)sinal * 1.0f);
    } else if (cat == ELEMENTO_GANCHO && (size_t)idx < jogo->total_ganchos) {
        jogo->ganchos[idx].alcance = máximo(3.0f, jogo->ganchos[idx].alcance + (float)sinal * 1.0f);
    } else if (cat == ELEMENTO_INTERRUPTOR && (size_t)idx < jogo->total_interruptores) {
        int c = jogo->interruptores[idx].canal_alvo + sinal;
        jogo->interruptores[idx].canal_alvo = c < 1 ? 1 : (c > (int)MÁX_INTERRUPTORES ? (int)MÁX_INTERRUPTORES : c);
    }
}

static void editor_executar_ação_propriedade(
    AçãoBotãoEditor ação,
    EstadoJogo* jogo,
    SistemaÁudio* áudio
) {
    EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    if (idx < 0) return;

    if (ação == BOTÃO_PROP_DESSELECIONAR) {
        ed->índice_selecionado = -1;
        tocar_som(áudio, SOM_ATERRAGEM);
        return;
    }

    Vetor3 pos, tam, rot;
    if (!editor_obter_caixa_elemento(jogo, ed->categoria_selecionada, idx, &pos, &tam, &rot)) return;

    float passo_pos = ed->grelha_ativa ? ed->passo_grelha : 0.25f;
    float passo_tam = ed->grelha_ativa ? ed->passo_grelha : 0.25f;
    float passo_rot = PI * 0.125f;

    switch (ação) {
        case BOTÃO_PROP_POS_X_MENOS: pos.x -= passo_pos; editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, pos); break;
        case BOTÃO_PROP_POS_X_MAIS:  pos.x += passo_pos; editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, pos); break;
        case BOTÃO_PROP_POS_Y_MENOS: pos.y -= passo_pos; editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, pos); break;
        case BOTÃO_PROP_POS_Y_MAIS:  pos.y += passo_pos; editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, pos); break;
        case BOTÃO_PROP_POS_Z_MENOS: pos.z -= passo_pos; editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, pos); break;
        case BOTÃO_PROP_POS_Z_MAIS:  pos.z += passo_pos; editor_aplicar_posição_elemento(jogo, ed->categoria_selecionada, idx, pos); break;
        case BOTÃO_PROP_TAM_X_MENOS: editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ -passo_tam, 0.0f, 0.0f }, 0.0f); break;
        case BOTÃO_PROP_TAM_X_MAIS:  editor_ajustar_plataforma_selecionada(jogo, (Vetor3){  passo_tam, 0.0f, 0.0f }, 0.0f); break;
        case BOTÃO_PROP_TAM_Y_MENOS: editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, -passo_tam, 0.0f }, 0.0f); break;
        case BOTÃO_PROP_TAM_Y_MAIS:  editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f,  passo_tam, 0.0f }, 0.0f); break;
        case BOTÃO_PROP_TAM_Z_MENOS: editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f, -passo_tam }, 0.0f); break;
        case BOTÃO_PROP_TAM_Z_MAIS:  editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f,  passo_tam }, 0.0f); break;
        case BOTÃO_PROP_ROT_Y_MENOS: editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f, 0.0f }, -passo_rot); break;
        case BOTÃO_PROP_ROT_Y_MAIS:  editor_ajustar_plataforma_selecionada(jogo, (Vetor3){ 0.0f, 0.0f, 0.0f },  passo_rot); break;
        case BOTÃO_PROP_EXTRA_MENOS: editor_ajustar_extra_selecionado(jogo, -1); editor_registar_histórico(jogo); break;
        case BOTÃO_PROP_EXTRA_MAIS:  editor_ajustar_extra_selecionado(jogo,  1); editor_registar_histórico(jogo); break;
        default: return;
    }

    if (ação >= BOTÃO_PROP_POS_X_MENOS && ação <= BOTÃO_PROP_POS_Z_MAIS) {
        editor_registar_histórico(jogo);
    }
    tocar_som(áudio, SOM_INTERRUPTOR);
}

static void editor_executar_ação_botão(
    AçãoBotãoEditor ação,
    EstadoJogo* jogo,
    SistemaÁudio* áudio,
    SDL_Window* janela
) {
    if (ação >= BOTÃO_PROP_POS_X_MENOS && ação <= BOTÃO_PROP_DESSELECIONAR) {
        editor_executar_ação_propriedade(ação, jogo, áudio);
        return;
    }

    EstadoEditor* ed = &jogo->editor;

    if (ação >= BOTÃO_EDITOR_CATEGORIA_BASE &&
        ação < BOTÃO_EDITOR_CATEGORIA_BASE + (int)TOTAL_CATEGORIAS_EDITOR) {
        ed->categoria = (CategoriaElementoEditor)((int)ação - (int)BOTÃO_EDITOR_CATEGORIA_BASE);
        ed->subtipo = 0;
        tocar_som(áudio, SOM_COLECIONÁVEL);
        return;
    }

    switch (ação) {
        case BOTÃO_EDITOR_SUBTIPO_MENOS:
            ed->subtipo = (ed->subtipo > 0) ? (ed->subtipo - 1) : 8;
            tocar_som(áudio, SOM_INTERRUPTOR);
            break;
        case BOTÃO_EDITOR_SUBTIPO_MAIS:
            ed->subtipo++;
            tocar_som(áudio, SOM_INTERRUPTOR);
            break;
        case BOTÃO_EDITOR_PLANO_DESCER:
            ed->altura_plano_construção -= 0.5f;
            tocar_som(áudio, SOM_ATERRAGEM);
            break;
        case BOTÃO_EDITOR_PLANO_SUBIR:
            ed->altura_plano_construção += 0.5f;
            tocar_som(áudio, SOM_ATERRAGEM);
            break;
        case BOTÃO_EDITOR_ZOOM_APROXIMAR:
            jogo->câmara.distância = limitar(jogo->câmara.distância - 1.5f, 3.0f, 30.0f);
            tocar_som(áudio, SOM_ATERRAGEM);
            break;
        case BOTÃO_EDITOR_ZOOM_AFASTAR:
            jogo->câmara.distância = limitar(jogo->câmara.distância + 1.5f, 3.0f, 30.0f);
            tocar_som(áudio, SOM_ATERRAGEM);
            break;
        case BOTÃO_EDITOR_GRELHA:
            ed->grelha_ativa = !ed->grelha_ativa;
            tocar_som(áudio, SOM_ATERRAGEM);
            break;
        case BOTÃO_EDITOR_DESFAZER:
            editor_desfazer_ou_refazer(jogo, áudio, false);
            break;
        case BOTÃO_EDITOR_REFAZER:
            editor_desfazer_ou_refazer(jogo, áudio, true);
            break;
        case BOTÃO_EDITOR_DUPLICAR:
            editor_duplicar_selecionado(jogo, áudio);
            break;
        case BOTÃO_EDITOR_APAGAR:
            if (ed->índice_selecionado >= 0) editor_remover_selecionado(jogo, áudio);
            else editor_remover_último_elemento(jogo, áudio);
            break;
        case BOTÃO_EDITOR_GUARDAR:
            guardar_nível_dinâmico(jogo);
            ed->temporizador_guardado = 2.0f;
            tocar_som(áudio, SOM_PONTO_CONTROLO);
            break;
        case BOTÃO_EDITOR_CARREGAR:
            if (carregar_nível_dinâmico_ficheiro(jogo)) {
                ed->histórico_inicializado = false;
                editor_registar_histórico(jogo);
                tocar_som(áudio, SOM_OBJETIVO);
            }
            break;
        case BOTÃO_EDITOR_TESTAR:
            jogo->jogador.posição = ed->cursor;
            jogo->jogador.velocidade = (Vetor3){ 0.0f, 0.0f, 0.0f };
            jogo->câmara.distância = (ed->distância_câmara_anterior > 0.1f) ? ed->distância_câmara_anterior : 8.5f;
            jogo->fase_atual = FASE_A_JOGAR;
            SDL_SetWindowRelativeMouseMode(janela, true);
            tocar_som(áudio, SOM_PONTO_CONTROLO);
            break;
        default:
            break;
    }
}

static void desenhar_float_2d(Tela* tela, float valor, int x, int y, int escala, uint32_t cor) {
    int cursor_x = x;
    if (valor < 0.0f) {
        desenhar_retângulo_2d(tela, cursor_x, y + 2 * escala, 3 * escala, escala, cor);
        cursor_x += 4 * escala;
        valor = -valor;
    }

    int centésimas_totais = (int)(valor * 100.0f + 0.5f);
    int inteiro    = centésimas_totais / 100;
    int centésimas = centésimas_totais % 100;

    int dígitos[6];
    int total = 0;
    do {
        dígitos[total++] = inteiro % 10;
        inteiro /= 10;
    } while (inteiro > 0 && total < 6);

    for (int i = total - 1; i >= 0; i--) {
        desenhar_dígito_2d(tela, dígitos[i], cursor_x, y, escala, cor);
        cursor_x += 4 * escala;
    }

    desenhar_retângulo_2d(tela, cursor_x, y + 4 * escala, escala, escala, cor);
    cursor_x += 2 * escala;
    desenhar_dois_dígitos_2d(tela, centésimas, cursor_x, y, escala, cor);
}

static int obter_valor_extra_selecionado(const EstadoJogo* jogo, float* out_valor_float, bool* out_usa_float) {
    const EstadoEditor* ed = &jogo->editor;
    int idx = ed->índice_selecionado;
    CategoriaElementoEditor cat = ed->categoria_selecionada;
    *out_usa_float = false;

    if (cat == ELEMENTO_PLATAFORMA && (size_t)idx < jogo->total_plataformas) {
        const Entidade* p = &jogo->plataformas[idx];
        if (p->tipo == PLATAFORMA_FECHADURA) return p->canal_fechadura;
        if (p->tipo == PLATAFORMA_INTERRUPTOR) return p->canal_interruptor;
        if (p->tipo == PLATAFORMA_PORTAL) return p->canal_portal;
        return (int)p->tipo + 1;
    }
    if (cat == ELEMENTO_COLECIONÁVEL && (size_t)idx < jogo->total_colecionáveis) {
        return jogo->colecionáveis[idx].valor_pontos;
    }
    if (cat == ELEMENTO_CHAVE && (size_t)idx < jogo->total_chaves) {
        return jogo->chaves[idx].canal_fechadura;
    }
    if (cat == ELEMENTO_INTERRUPTOR && (size_t)idx < jogo->total_interruptores) {
        return jogo->interruptores[idx].canal_alvo;
    }
    if (cat == ELEMENTO_VENTOINHA && (size_t)idx < jogo->total_ventoinhas) {
        *out_usa_float = true;
        *out_valor_float = jogo->ventoinhas[idx].altura_corrente;
    } else if (cat == ELEMENTO_INIMIGO && (size_t)idx < jogo->total_inimigos) {
        *out_usa_float = true;
        *out_valor_float = jogo->inimigos[idx].velocidade;
    } else if (cat == ELEMENTO_CANHÃO && (size_t)idx < jogo->total_canhões) {
        *out_usa_float = true;
        *out_valor_float = jogo->canhões[idx].intervalo_disparo;
    } else if (cat == ELEMENTO_TIROLESA && (size_t)idx < jogo->total_tirolesas) {
        *out_usa_float = true;
        *out_valor_float = jogo->tirolesas[idx].velocidade;
    } else if (cat == ELEMENTO_GANCHO && (size_t)idx < jogo->total_ganchos) {
        *out_usa_float = true;
        *out_valor_float = jogo->ganchos[idx].alcance;
    }
    return 0;
}

static void desenhar_botão_play_2d(Tela* tela, int cx, int cy, int raio, uint32_t cor) {
    for (int dy = -raio; dy <= raio; dy++) {
        int largura_linha = raio - (dy < 0 ? -dy : dy);
        desenhar_retângulo_2d(tela, cx - raio / 2, cy + dy, largura_linha * 2, 1, cor);
    }
}

static void desenhar_símbolo_botão_editor(
    Tela* tela,
    AçãoBotãoEditor ação,
    int x, int y, int l, int a,
    uint32_t cor
) {
    int cx = x + l / 2;
    int cy = y + a / 2;

    if (ação == BOTÃO_EDITOR_SUBTIPO_MENOS || ação == BOTÃO_EDITOR_ZOOM_AFASTAR) {
        desenhar_retângulo_2d(tela, cx - 5, cy - 1, 10, 3, cor);
    } else if (ação == BOTÃO_EDITOR_SUBTIPO_MAIS || ação == BOTÃO_EDITOR_ZOOM_APROXIMAR) {
        desenhar_retângulo_2d(tela, cx - 5, cy - 1, 10, 3, cor);
        desenhar_retângulo_2d(tela, cx - 1, cy - 5, 3, 10, cor);
    } else if (ação == BOTÃO_EDITOR_PLANO_SUBIR) {
        for (int i = 0; i < 5; i++) {
            desenhar_retângulo_2d(tela, cx - i, cy - 3 + i, i * 2 + 1, 1, cor);
        }
    } else if (ação == BOTÃO_EDITOR_PLANO_DESCER) {
        for (int i = 0; i < 5; i++) {
            desenhar_retângulo_2d(tela, cx - i, cy + 3 - i, i * 2 + 1, 1, cor);
        }
    } else if (ação == BOTÃO_EDITOR_DESFAZER) {
        desenhar_retângulo_2d(tela, cx - 5, cy - 1, 10, 3, cor);
        desenhar_retângulo_2d(tela, cx - 5, cy - 4, 3, 9, cor);
    } else if (ação == BOTÃO_EDITOR_REFAZER) {
        desenhar_retângulo_2d(tela, cx - 5, cy - 1, 10, 3, cor);
        desenhar_retângulo_2d(tela, cx + 3, cy - 4, 3, 9, cor);
    } else if (ação == BOTÃO_EDITOR_DUPLICAR) {
        desenhar_retângulo_2d(tela, cx - 5, cy - 5, 7, 7, cor);
        desenhar_retângulo_2d(tela, cx - 1, cy - 1, 7, 7, cor);
    } else if (ação == BOTÃO_EDITOR_APAGAR) {
        for (int d = -4; d <= 4; d++) {
            desenhar_retângulo_2d(tela, cx + d - 1, cy + d - 1, 3, 3, cor);
            desenhar_retângulo_2d(tela, cx + d - 1, cy - d - 1, 3, 3, cor);
        }
    } else if (ação == BOTÃO_EDITOR_GUARDAR) {
        desenhar_retângulo_2d(tela, cx - 7, cy - 6, 14, 12, cor);
        desenhar_retângulo_2d(tela, cx - 4, cy - 6, 8, 4, 0x0B132BFF);
    } else if (ação == BOTÃO_EDITOR_CARREGAR) {
        desenhar_retângulo_2d(tela, cx - 7, cy - 3, 14, 9, cor);
        desenhar_retângulo_2d(tela, cx - 7, cy - 6, 7, 3, cor);
    } else if (ação == BOTÃO_EDITOR_TESTAR) {
        desenhar_botão_play_2d(tela, cx, cy, 6, cor);
    }
}

static void renderizar_painel_propriedades_editor(
    Tela* tela,
    const EstadoJogo* jogo,
    AçãoBotãoEditor hover
) {
    const EstadoEditor* ed = &jogo->editor;
    if (ed->índice_selecionado < 0) return;

    Vetor3 pos, tam, rot;
    if (!editor_obter_caixa_elemento(jogo, ed->categoria_selecionada, ed->índice_selecionado, &pos, &tam, &rot)) {
        return;
    }

    int x_painel = tela->largura - 228;
    if (x_painel < 550) x_painel = 550;

    bool é_plataforma = (ed->categoria_selecionada == ELEMENTO_PLATAFORMA);
    int linhas_visíveis = é_plataforma ? 8 : 4;
    int altura_painel   = 36 + linhas_visíveis * 28;

    desenhar_retângulo_2d(tela, x_painel, 96, 212, altura_painel, 0xFFD166FF);
    desenhar_retângulo_2d(tela, x_painel + 2, 98, 208, altura_painel - 4, 0x0B132BFF);

    desenhar_número_2d(tela, (int)ed->categoria_selecionada + 1, x_painel + 12, 104, 2, 0xFFD166FF);
    desenhar_número_2d(tela, ed->índice_selecionado + 1, x_painel + 38, 104, 2, 0x00F5D4FF);

    int bx, by, bl, ba;
    editor_obter_retângulo_botão(BOTÃO_PROP_DESSELECIONAR, tela->largura, &bx, &by, &bl, &ba);
    desenhar_retângulo_2d(tela, bx, by, bl, ba, (hover == BOTÃO_PROP_DESSELECIONAR) ? 0xE63946FF : 0x3A506BFF);
    desenhar_símbolo_botão_editor(tela, BOTÃO_EDITOR_APAGAR, bx, by, bl, ba, 0xF1FAEEFF);

    static constexpr uint32_t CORES_LINHA[8] = {
        0xE63946FF, 0x06D6A0FF, 0x4CC9F0FF,
        0xF77F00FF, 0x9B5DE5FF, 0x00F5D4FF,
        0xFFD166FF, 0xF1FAEEFF
    };

    float valores[8] = {
        pos.x, pos.y, pos.z,
        tam.x * 2.0f, tam.y * 2.0f, tam.z * 2.0f,
        rot.y * (180.0f / PI), 0.0f
    };

    float extra_f = 0.0f;
    bool extra_usa_f = false;
    int extra_i = obter_valor_extra_selecionado(jogo, &extra_f, &extra_usa_f);

    for (int l = 0; l < 8; l++) {
        if (!é_plataforma && l >= 3 && l <= 6) continue;

        int slot_visual = (!é_plataforma && l == 7) ? 3 : l;
        int y_linha = 128 + slot_visual * 28;

        desenhar_retângulo_2d(tela, x_painel + 12, y_linha + 4, 14, 14, CORES_LINHA[l]);
        desenhar_dígito_2d(tela, (l % 3) + 1, x_painel + 32, y_linha + 6, 2, CORES_LINHA[l]);

        AçãoBotãoEditor id_menos = (AçãoBotãoEditor)((int)BOTÃO_PROP_POS_X_MENOS + l * 2);
        AçãoBotãoEditor id_mais  = (AçãoBotãoEditor)((int)BOTÃO_PROP_POS_X_MENOS + l * 2 + 1);

        desenhar_retângulo_2d(tela, x_painel + 66, y_linha, 24, 22, (hover == id_menos) ? 0x2A9D8FFF : 0x1D3557FF);
        desenhar_símbolo_botão_editor(tela, BOTÃO_EDITOR_SUBTIPO_MENOS, x_painel + 66, y_linha, 24, 22, 0xF1FAEEFF);

        desenhar_retângulo_2d(tela, x_painel + 182, y_linha, 24, 22, (hover == id_mais) ? 0x2A9D8FFF : 0x1D3557FF);
        desenhar_símbolo_botão_editor(tela, BOTÃO_EDITOR_SUBTIPO_MAIS, x_painel + 182, y_linha, 24, 22, 0xF1FAEEFF);

        if (l == 7 && !extra_usa_f) {
            desenhar_número_2d(tela, extra_i, x_painel + 102, y_linha + 6, 2, 0xF1FAEEFF);
        } else {
            float v = (l == 7) ? extra_f : valores[l];
            desenhar_float_2d(tela, v, x_painel + 96, y_linha + 6, 2, 0xF1FAEEFF);
        }
    }
}

static void renderizar_hud_editor(Tela* tela, const EstadoJogo* jogo) {
    if (jogo->fase_atual != FASE_EDITOR) return;

    const EstadoEditor* ed = &jogo->editor;
    AçãoBotãoEditor hover = editor_obter_botão_sob_rato(jogo, tela->largura, ed->rato_x, ed->rato_y);

    desenhar_retângulo_2d(tela, 16, 16, 518, 70, 0x00F5D4FF);
    desenhar_retângulo_2d(tela, 18, 18, 514, 66, 0x0B132BFF);
    desenhar_retângulo_2d(tela, 392, 22, 2, 58, 0x1D3557FF);

    for (int i = 0; i < (int)TOTAL_CATEGORIAS_EDITOR; i++) {
        AçãoBotãoEditor id = (AçãoBotãoEditor)((int)BOTÃO_EDITOR_CATEGORIA_BASE + i);
        int bx, by, bl, ba;
        editor_obter_retângulo_botão(id, tela->largura, &bx, &by, &bl, &ba);

        uint32_t cor = (i == (int)ed->categoria) ? 0xFFD166FF : ((hover == id) ? 0x4CC9F0FF : 0x3A506BFF);
        desenhar_retângulo_2d(tela, bx, by, bl, ba, cor);
        if (i + 1 < 10) {
            desenhar_dígito_2d(tela, i + 1, bx + 7, by + 4, 2, 0x0B132BFF);
        } else {
            desenhar_dois_dígitos_2d(tela, i + 1, bx + 3, by + 4, 2, 0x0B132BFF);
        }
    }

    desenhar_número_2d(tela, ed->subtipo + 1, 56, 58, 3, 0x00F5D4FF);

    static constexpr AçãoBotãoEditor CONTROLES[] = {
        BOTÃO_EDITOR_SUBTIPO_MENOS, BOTÃO_EDITOR_SUBTIPO_MAIS,
        BOTÃO_EDITOR_PLANO_DESCER, BOTÃO_EDITOR_PLANO_SUBIR,
        BOTÃO_EDITOR_ZOOM_APROXIMAR, BOTÃO_EDITOR_ZOOM_AFASTAR,
        BOTÃO_EDITOR_GRELHA, BOTÃO_EDITOR_DESFAZER, BOTÃO_EDITOR_REFAZER,
        BOTÃO_EDITOR_DUPLICAR, BOTÃO_EDITOR_APAGAR,
        BOTÃO_EDITOR_GUARDAR, BOTÃO_EDITOR_CARREGAR, BOTÃO_EDITOR_TESTAR
    };

    for (size_t i = 0; i < sizeof(CONTROLES) / sizeof(CONTROLES[0]); i++) {
        AçãoBotãoEditor id = CONTROLES[i];
        int bx, by, bl, ba;
        editor_obter_retângulo_botão(id, tela->largura, &bx, &by, &bl, &ba);

        uint32_t fundo = (hover == id) ? 0x2A9D8FFF : 0x1D3557FF;
        if (id == BOTÃO_EDITOR_GRELHA) {
            fundo = ed->grelha_ativa ? 0x06D6A0FF : 0xE63946FF;
        } else if (id == BOTÃO_EDITOR_GUARDAR && ed->temporizador_guardado > 0.0f) {
            fundo = 0x06D6A0FF;
        } else if (id == BOTÃO_EDITOR_TESTAR) {
            fundo = (hover == id) ? 0xFFD166FF : 0x06D6A0FF;
        }

        desenhar_retângulo_2d(tela, bx, by, bl, ba, fundo);
        desenhar_símbolo_botão_editor(tela, id, bx, by, bl, ba, 0xF1FAEEFF);
    }

    renderizar_painel_propriedades_editor(tela, jogo, hover);

    int cx = (int)ed->rato_x;
    int cy = (int)ed->rato_y;
    bool alvo_ativo = (hover != BOTÃO_EDITOR_NENHUM) || (ed->índice_alvo_raio >= 0) ||
                      (ed->modo_arrasto != ARRASTO_NENHUM);
    uint32_t cor_mira = alvo_ativo ? 0xFFD166FF : 0x00F5D4FF;
    desenhar_retângulo_2d(tela, cx - 8, cy - 1, 16, 2, cor_mira);
    desenhar_retângulo_2d(tela, cx - 1, cy - 8, 2, 16, cor_mira);
}

void atualizar_jogo(
    EstadoJogo* jogo,
    const bool* estado_teclado,
    SistemaÁudio* áudio,
    float delta_tempo
) {
    atualizar_parâmetros_música(jogo, áudio);

    if (jogo->intensidade_tremor > 0.0f) jogo->intensidade_tremor = máximo(0.0f, jogo->intensidade_tremor - 2.8f * delta_tempo);
    if (jogo->flash_dano > 0.0f) jogo->flash_dano = máximo(0.0f, jogo->flash_dano - 2.4f * delta_tempo);

    if (jogo->fase_atual == FASE_EDITOR) {
        atualizar_editor(jogo, delta_tempo);
        return;
    }
    if (jogo->fase_atual != FASE_A_JOGAR) {
        atualizar_cena_fundo(jogo, delta_tempo);
        return;
    }

    jogo->tempo_decorrido += delta_tempo;
    jogo->tempo_nível     += delta_tempo;
    if (jogo->tempo_invulnerável > 0.0f) jogo->tempo_invulnerável = máximo(0.0f, jogo->tempo_invulnerável - delta_tempo);

    bool tempo_congelado = (jogo->powerup_ativo == POWERUP_CONGELAR_TEMPO);
    float dt_mundo = tempo_congelado ? 0.0f : delta_tempo;

    bool estava_no_chão       = jogo->jogador.no_chão;
    bool estava_na_parede     = jogo->jogador.na_parede;
    bool estava_salto_bomba   = jogo->jogador.salto_bomba_ativo;
    int saltos_antes          = jogo->jogador.saltos_restantes;
    float velocidade_y_antes  = jogo->jogador.velocidade.y;
    float sinal_gravidade     = jogo->jogador.gravidade_invertida ? -1.0f : 1.0f;

    atualizar_interruptores(jogo, áudio, dt_mundo);
    atualizar_plataformas(jogo->plataformas, jogo->total_plataformas, tempo_congelado ? 0.0f : jogo->tempo_decorrido, dt_mundo);
    atualizar_física(&jogo->jogador, estado_teclado, jogo->plataformas, jogo->total_plataformas, jogo->câmara.guinada, jogo->powerup_ativo, áudio, delta_tempo);
    atualizar_ganchos(jogo, estado_teclado, áudio, delta_tempo);
    atualizar_tirolesas(jogo, áudio, delta_tempo);
    atualizar_ventoinhas(jogo, delta_tempo);
    atualizar_natação_jogador(jogo, estado_teclado, áudio, delta_tempo);
    atualizar_powerups(jogo, áudio, delta_tempo);
    if (!jogo->jogador.na_tirolesa) {
        resolver_colisões_jogador(&jogo->jogador, jogo->plataformas, jogo->total_plataformas, jogo->powerup_ativo, áudio, delta_tempo);
    }
    if (jogo->jogador.no_chão || jogo->jogador.na_tirolesa || jogo->jogador.no_gancho) {
        jogo->jogador.salto_bomba_ativo = false;
    }
    atualizar_animação_jogador(&jogo->jogador, estava_no_chão, saltos_antes, velocidade_y_antes * sinal_gravidade, delta_tempo);

    if (jogo->jogador.salto_bomba_ativo && jogo->jogador.tempo_preparação_salto_bomba <= 0.0f) {
        emitir_partículas(jogo, jogo->jogador.posição, (Vetor3){ 0.0f, 1.5f * sinal_gravidade, 0.0f }, 1, 0xFFD166FF);
    }
    if (saltos_antes > jogo->jogador.saltos_restantes && !jogo->jogador.no_chão) {
        Vetor3 pés = { jogo->jogador.posição.x, jogo->jogador.posição.y - jogo->jogador.tamanho.y * sinal_gravidade, jogo->jogador.posição.z };
        emitir_partículas(jogo, pés, (Vetor3){ 0.0f, -1.5f * sinal_gravidade, 0.0f }, 8, 0x00F5D4FF);
    }
    if (jogo->jogador.a_planar) {
        Vetor3 pés = { jogo->jogador.posição.x, jogo->jogador.posição.y - jogo->jogador.tamanho.y * sinal_gravidade, jogo->jogador.posição.z };
        emitir_partículas(jogo, pés, (Vetor3){ 0.0f, -0.5f * sinal_gravidade, 0.0f }, 1, 0xF1FAEEFF);
    }
    if (estava_salto_bomba && !jogo->jogador.salto_bomba_ativo) {
        Vetor3 pés = { jogo->jogador.posição.x, jogo->jogador.posição.y - jogo->jogador.tamanho.y * sinal_gravidade, jogo->jogador.posição.z };
        emitir_partículas(jogo, pés, (Vetor3){ 0.0f, 2.2f * sinal_gravidade, 0.0f }, 22, 0xFFD166FF);
        jogo->intensidade_tremor = máximo(jogo->intensidade_tremor, 0.65f);
        if (jogo->jogador.no_chão) {
            tocar_som(áudio, SOM_DERROTAR_INIMIGO);
        }
    } else if (!estava_no_chão && jogo->jogador.no_chão && (velocidade_y_antes * sinal_gravidade) < -3.5f) {
        Vetor3 pés = { jogo->jogador.posição.x, jogo->jogador.posição.y - jogo->jogador.tamanho.y * sinal_gravidade, jogo->jogador.posição.z };
        emitir_partículas(jogo, pés, (Vetor3){ 0.0f, 0.5f * sinal_gravidade, 0.0f }, 8, 0xF1FAEEFF);
        tocar_som(áudio, SOM_ATERRAGEM);
        if ((velocidade_y_antes * sinal_gravidade) < -13.0f) jogo->intensidade_tremor = máximo(jogo->intensidade_tremor, 0.35f);
    }
    if (estava_na_parede && !jogo->jogador.na_parede && jogo->jogador.tempo_salto_parede > 0.15f) {
        emitir_partículas(jogo, jogo->jogador.posição, vetor3_escalar(jogo->jogador.normal_parede, 2.0f), 6, 0xA8DADCFF);
    }

    atualizar_pontos_controlo(jogo, áudio);
    atualizar_chaves_e_fechaduras(jogo, áudio, delta_tempo);
    atualizar_colecionáveis(jogo, áudio, delta_tempo);
    if (!tempo_congelado) {
        atualizar_inimigos(jogo, áudio, delta_tempo);
        atualizar_canhões_e_projéteis(jogo, áudio, delta_tempo);
    }
    atualizar_partículas(jogo->partículas, MÁX_PARTÍCULAS, delta_tempo);
    atualizar_câmara(&jogo->câmara, jogo->jogador, jogo->powerup_ativo, delta_tempo);

    jogo->objetivo.rotação.y = matemática_normalizar_ângulo(jogo->objetivo.rotação.y + 1.8f * delta_tempo);
    jogo->objetivo.rotação.x = matemática_normalizar_ângulo(jogo->objetivo.rotação.x + 0.9f * delta_tempo);

    if (verificar_colisão_aabb(jogo->jogador, jogo->objetivo)) {
        int bónus_tempo = (jogo->tempo_nível < 60.0f) ? (int)((60.0f - jogo->tempo_nível) * 10.0f) : 0;
        jogo->pontuação += 500 + bónus_tempo;
        tocar_som(áudio, SOM_OBJETIVO);
        if (jogo->nível_atual + 1 >= TOTAL_NÍVEIS) {
            jogo->fase_atual = FASE_VITÓRIA;
            emitir_partículas(jogo, jogo->jogador.posição, (Vetor3){ 0.0f, 4.0f, 0.0f }, 28, 0xFFD166FF);
        } else {
            carregar_nível(jogo, jogo->nível_atual + 1);
            emitir_partículas(jogo, jogo->jogador.posição, (Vetor3){ 0.0f, 3.0f, 0.0f }, 20, 0xFFD166FF);
        }
    } else if (jogo->jogador.posição.y < -15.0f || jogo->jogador.posição.y > 65.0f) {
        aplicar_dano_jogador(jogo, áudio, jogo->jogador.posição, true);
    }
}

static TipoTextura obter_textura_plataforma(TipoPlataforma tipo) {
    switch (tipo) {
        case PLATAFORMA_ELÁSTICA:  return TEXTURA_ALVO;
        case PLATAFORMA_IMPULSO:   return TEXTURA_ALVO;
        case PLATAFORMA_FRÁGIL:    return TEXTURA_FISSURAS;
        case PLATAFORMA_GELO:      return TEXTURA_GELO;
        case PLATAFORMA_CÍCLICA:   return TEXTURA_CÍCLICA;
        case PLATAFORMA_ESTEIRA:   return TEXTURA_ESTEIRA;
        case PLATAFORMA_PORTAL:    return TEXTURA_PORTAL;
        case PLATAFORMA_GRAVIDADE: return TEXTURA_PORTAL;
        case PLATAFORMA_ÁGUA:      return TEXTURA_CÍCLICA;
        default:                   return TEXTURA_XADREZ;
    }
}

static void escurecer_ecrã_2d(Tela* tela) {
    size_t total_píxeis = (size_t)tela->largura * (size_t)tela->altura;
    for (size_t i = 0; i < total_píxeis; i++) {
        uint32_t c = tela->píxeis[i];
        uint32_t r = ((c >> 24) & 0xFFu) >> 1;
        uint32_t g = ((c >> 16) & 0xFFu) >> 1;
        uint32_t b = ((c >>  8) & 0xFFu) >> 1;
        tela->píxeis[i] = (r << 24) | (g << 16) | (b << 8) | 0xFFu;
    }
}

static void desenhar_ícone_pausa_2d(Tela* tela, int cx, int cy, uint32_t cor) {
    desenhar_retângulo_2d(tela, cx - 18, cy - 22, 12, 44, cor);
    desenhar_retângulo_2d(tela, cx + 6,  cy - 22, 12, 44, cor);
}

static void desenhar_ícone_troféu_2d(Tela* tela, int cx, int cy, uint32_t cor) {
    desenhar_retângulo_2d(tela, cx - 20, cy - 22, 40, 22, cor);
    desenhar_retângulo_2d(tela, cx - 12, cy,      24, 10, cor);
    desenhar_retângulo_2d(tela, cx - 5,  cy + 10, 10, 12, cor);
    desenhar_retângulo_2d(tela, cx - 18, cy + 22, 36, 6,  cor);
}

static void desenhar_ícone_cruz_2d(Tela* tela, int cx, int cy, uint32_t cor) {
    for (int d = -18; d <= 18; d++) {
        desenhar_retângulo_2d(tela, cx + d - 3, cy + d - 3, 7, 7, cor);
        desenhar_retângulo_2d(tela, cx + d - 3, cy - d - 3, 7, 7, cor);
    }
}

static void renderizar_sobreposição_estado(Tela* tela, const EstadoJogo* jogo) {
    if (jogo->fase_atual == FASE_A_JOGAR || jogo->fase_atual == FASE_EDITOR) return;

    escurecer_ecrã_2d(tela);

    int largura_caixa = 340;
    int altura_caixa  = 210;
    int x0 = (tela->largura - largura_caixa) / 2;
    int y0 = (tela->altura  - altura_caixa)  / 2;
    int cx = tela->largura / 2;

    uint32_t cor_destaque = 0x00F5D4FF;
    if (jogo->fase_atual == FASE_PAUSA)   cor_destaque = 0xFFD166FF;
    if (jogo->fase_atual == FASE_DERROTA) cor_destaque = 0xE63946FF;
    if (jogo->fase_atual == FASE_VITÓRIA) cor_destaque = 0x06D6A0FF;

    desenhar_retângulo_2d(tela, x0, y0, largura_caixa, altura_caixa, cor_destaque);
    desenhar_retângulo_2d(tela, x0 + 4, y0 + 4, largura_caixa - 8, altura_caixa - 8, 0x0B132BFF);

    if (jogo->fase_atual == FASE_MENU) {
        desenhar_botão_play_2d(tela, cx, y0 + 62, 22, cor_destaque);

        desenhar_retângulo_2d(tela, cx - 94, y0 + 135, 8, 12, cor_destaque);
        desenhar_retângulo_2d(tela, cx + 86, y0 + 135, 8, 12, cor_destaque);

        for (size_t i = 0; i < TOTAL_NÍVEIS; i++) {
            int sx = cx - 68 + (int)i * 28;
            bool selecionado = (i == jogo->nível_selecionado_menu);
            if (selecionado) {
                desenhar_retângulo_2d(tela, sx - 3, y0 + 129, 26, 24, 0xFFD166FF);
                desenhar_retângulo_2d(tela, sx,     y0 + 132, 20, 18, cor_destaque);
                desenhar_dígito_2d(tela, (int)i + 1, sx + 7, y0 + 108, 3, 0xFFD166FF);
            } else {
                desenhar_retângulo_2d(tela, sx, y0 + 135, 20, 12, 0x3A506BFF);
            }
        }
    } else if (jogo->fase_atual == FASE_PAUSA) {
        desenhar_ícone_pausa_2d(tela, cx, y0 + 75, cor_destaque);
        desenhar_número_2d(tela, jogo->pontuação, cx - 45, y0 + 135, 4, 0xF1FAEEFF);
    } else if (jogo->fase_atual == FASE_DERROTA) {
        desenhar_ícone_cruz_2d(tela, cx, y0 + 75, cor_destaque);
        desenhar_número_2d(tela, jogo->pontuação, cx - 45, y0 + 135, 4, 0xF1FAEEFF);
    } else if (jogo->fase_atual == FASE_VITÓRIA) {
        desenhar_ícone_troféu_2d(tela, cx, y0 + 72, cor_destaque);
        desenhar_número_2d(tela, jogo->pontuação, cx - 55, y0 + 135, 4, 0xFFD166FF);
    }

    bool piscar = matemática_seno(jogo->tempo_decorrido * 6.0f) > 0.0f;
    if (piscar) {
        desenhar_retângulo_2d(tela, cx - 60, y0 + 178, 120, 8, cor_destaque);
    }
}

static float calcular_luminosidade_céu(uint32_t cor) {
    float r = (float)((cor >> 24) & 0xFFu);
    float g = (float)((cor >> 16) & 0xFFu);
    float b = (float)((cor >>  8) & 0xFFu);
    return (r * 0.299f + g * 0.587f + b * 0.114f) / 255.0f;
}

static void renderizar_gradiente_céu(
    Tela* tela,
    uint32_t cor_céu,
    float arfagem,
    float campo_visão
) {
    float luminosidade   = calcular_luminosidade_céu(cor_céu);
    uint32_t cor_zénite  = misturar_cores_rgba(cor_céu, 0x090D16FF, 0.48f);
    uint32_t cor_abismo  = misturar_cores_rgba(cor_céu, 0x0B132BFF, 0.78f);
    uint32_t cor_horizonte = (luminosidade > 0.45f)
        ? misturar_cores_rgba(cor_céu, 0xF1FAEEFF, 0.34f)
        : misturar_cores_rgba(cor_céu, 0x457B9DFF, 0.36f);

    float meio_fov = campo_visão * 0.5f;
    float inv_altura = 1.0f / (float)tela->altura;

    for (int y = 0; y < tela->altura; y++) {
        float ny = 1.0f - 2.0f * ((float)y + 0.5f) * inv_altura;
        float elevação = matemática_seno(arfagem + ny * meio_fov);

        uint32_t cor_linha;
        if (elevação >= 0.0f) {
            float t = limitar(elevação * 1.35f, 0.0f, 1.0f);
            t = t * (2.0f - t);
            cor_linha = misturar_cores_rgba(cor_horizonte, cor_zénite, t);
        } else {
            float t = limitar(-elevação * 2.2f, 0.0f, 1.0f);
            cor_linha = misturar_cores_rgba(cor_horizonte, cor_abismo, t);
        }

        size_t início_linha = (size_t)y * (size_t)tela->largura;
        for (int x = 0; x < tela->largura; x++) {
            tela->píxeis[início_linha + (size_t)x] = cor_linha;
            tela->profundidade[início_linha + (size_t)x] = 1.0f;
        }
    }
}

static bool projetar_direção_céu(
    Vetor3 direção,
    Câmara câmara,
    int largura,
    int altura,
    int* out_x,
    int* out_y,
    float* out_escala
) {
    float cos_arfagem = matemática_cosseno(câmara.arfagem);
    Vetor3 frente = vetor3_normalizar((Vetor3){
        matemática_seno(câmara.guinada) * cos_arfagem,
        matemática_seno(câmara.arfagem),
        matemática_cosseno(câmara.guinada) * cos_arfagem
    });
    Vetor3 direita = vetor3_normalizar(vetor3_produto_externo((Vetor3){ 0.0f, 1.0f, 0.0f }, frente));
    Vetor3 cima    = vetor3_produto_externo(frente, direita);

    float z_câmara = vetor3_produto_interno(direção, frente);
    if (z_câmara <= 0.05f) return false;

    float x_câmara = vetor3_produto_interno(direção, direita);
    float y_câmara = vetor3_produto_interno(direção, cima);

    float escala_y = 1.0f / matemática_tangente(câmara.campo_visão * 0.5f);
    float escala_x = escala_y / ((float)largura / (float)altura);

    float ndc_x = (x_câmara / z_câmara) * escala_x;
    float ndc_y = (y_câmara / z_câmara) * escala_y;

    *out_x = (int)((ndc_x + 1.0f) * 0.5f * (float)largura);
    *out_y = (int)((1.0f - ndc_y) * 0.5f * (float)altura);
    *out_escala = escala_y / z_câmara;
    return true;
}

static void renderizar_estrelas_céu(
    Tela* tela,
    const EstadoJogo* jogo,
    float luminosidade
) {
    if (luminosidade >= 0.52f) return;

    float intensidade_noite = limitar((0.52f - luminosidade) / 0.35f, 0.0f, 1.0f);
    uint32_t semente = 0x51A7BEEFu ^ (uint32_t)(jogo->nível_atual * 7919u);

    for (int i = 0; i < 120; i++) {
        float azimute  = (float)(próximo_aleatório_u32(&semente) & 0xFFFFu) / 65535.0f * DOIS_PI;
        float sin_elev = 0.04f + (float)(próximo_aleatório_u32(&semente) & 0xFFFFu) / 65535.0f * 0.92f;
        float cos_elev = raiz_quadrada(máximo(0.0f, 1.0f - sin_elev * sin_elev));
        float fase     = (float)(próximo_aleatório_u32(&semente) & 0xFFFFu) / 65535.0f * DOIS_PI;
        float freq     = 2.2f + (float)(próximo_aleatório_u32(&semente) & 0xFFu) / 255.0f * 3.5f;

        Vetor3 dir = {
            cos_elev * matemática_seno(azimute),
            sin_elev,
            cos_elev * matemática_cosseno(azimute)
        };

        int px = 0, py = 0;
        float escala = 0.0f;
        if (!projetar_direção_céu(dir, jogo->câmara, tela->largura, tela->altura, &px, &py, &escala)) {
            continue;
        }
        if (px < 0 || px >= tela->largura - 1 || py < 0 || py >= tela->altura - 1) {
            continue;
        }

        float brilho = (0.55f + 0.45f * matemática_seno(jogo->tempo_decorrido * freq + fase)) * intensidade_noite;
        uint32_t cor_estrela = (i % 4 == 0) ? 0xFFD166FF : ((i % 3 == 0) ? 0xCAE9FFFF : 0xFFF8E7FF);
        size_t idx = (size_t)py * (size_t)tela->largura + (size_t)px;

        tela->píxeis[idx] = misturar_cores_rgba(tela->píxeis[idx], cor_estrela, brilho);
        if (i % 5 == 0) {
            tela->píxeis[idx + 1] = misturar_cores_rgba(tela->píxeis[idx + 1], cor_estrela, brilho * 0.65f);
            tela->píxeis[idx + (size_t)tela->largura] = misturar_cores_rgba(
                tela->píxeis[idx + (size_t)tela->largura], cor_estrela, brilho * 0.65f
            );
        }
    }
}

static void renderizar_nuvens_céu(
    Tela* tela,
    const EstadoJogo* jogo,
    float luminosidade
) {
    uint32_t cor_nuvem = (luminosidade > 0.45f)
        ? misturar_cores_rgba(0xFFFFFFFF, jogo->cor_céu, 0.14f)
        : misturar_cores_rgba(0x8D99AEFF, jogo->cor_céu, 0.45f);
    uint32_t cor_sombra = misturar_cores_rgba(cor_nuvem, jogo->cor_céu, 0.38f);

    uint32_t semente = 0xC10D5999u + (uint32_t)(jogo->nível_atual * 1301u);

    for (int i = 0; i < 16; i++) {
        float azimute_base = (float)(próximo_aleatório_u32(&semente) & 0xFFFFu) / 65535.0f * DOIS_PI;
        float elevação     = 0.08f + (float)(próximo_aleatório_u32(&semente) & 0xFFFFu) / 65535.0f * 0.40f;
        float vel_vento    = 0.012f + (float)(próximo_aleatório_u32(&semente) & 0xFFu) / 255.0f * 0.018f;
        float fator_tam    = 0.75f + (float)(próximo_aleatório_u32(&semente) & 0xFFu) / 255.0f * 0.70f;

        float azimute  = matemática_normalizar_ângulo(azimute_base + jogo->tempo_decorrido * vel_vento);
        float cos_elev = matemática_cosseno(elevação);
        Vetor3 dir = {
            cos_elev * matemática_seno(azimute),
            matemática_seno(elevação),
            cos_elev * matemática_cosseno(azimute)
        };

        int cx = 0, cy = 0;
        float escala = 0.0f;
        if (!projetar_direção_céu(dir, jogo->câmara, tela->largura, tela->altura, &cx, &cy, &escala)) {
            continue;
        }

        int larg = (int)(escala * 62.0f * fator_tam);
        int alt  = (int)(escala * 16.0f * fator_tam);
        if (larg < 8 || alt < 4) continue;

        desenhar_retângulo_2d(tela, cx - larg / 2, cy, larg, alt / 2 + 2, cor_sombra);
        desenhar_retângulo_2d(tela, cx - larg / 2, cy - alt / 2, larg, alt, cor_nuvem);
        desenhar_retângulo_2d(tela, cx - larg / 3, cy - alt, (larg * 2) / 3, alt / 2 + 2, cor_nuvem);
        desenhar_retângulo_2d(tela, cx - larg / 8, cy - (alt * 5) / 4, larg / 3, alt / 2, cor_nuvem);
    }
}

static void desenhar_disco_celeste(
    Tela* tela,
    int cx,
    int cy,
    int raio,
    uint32_t cor_núcleo,
    uint32_t cor_halo,
    bool é_lua
) {
    if (raio < 2) return;

    int raio_halo = raio * 2;
    int x0 = (cx - raio_halo < 0) ? 0 : (cx - raio_halo);
    int y0 = (cy - raio_halo < 0) ? 0 : (cy - raio_halo);
    int x1 = (cx + raio_halo >= tela->largura) ? (tela->largura - 1) : (cx + raio_halo);
    int y1 = (cy + raio_halo >= tela->altura)  ? (tela->altura - 1)  : (cy + raio_halo);

    float r_quad      = (float)(raio * raio);
    float r_halo_quad = (float)(raio_halo * raio_halo);

    for (int y = y0; y <= y1; y++) {
        uint32_t* linha = tela->píxeis + (size_t)y * (size_t)tela->largura;
        float dy = (float)(y - cy);

        for (int x = x0; x <= x1; x++) {
            float dx = (float)(x - cx);
            float dist_quad = dx * dx + dy * dy;

            if (dist_quad <= r_quad) {
                if (é_lua) {
                    float dx_sombra = dx + (float)raio * 0.45f;
                    float dy_sombra = dy - (float)raio * 0.15f;
                    if (dx_sombra * dx_sombra + dy_sombra * dy_sombra < r_quad * 0.85f) {
                        linha[x] = misturar_cores_rgba(linha[x], cor_halo, 0.18f);
                        continue;
                    }
                }
                linha[x] = cor_núcleo;
            } else if (dist_quad <= r_halo_quad) {
                float t = 1.0f - (dist_quad - r_quad) / (r_halo_quad - r_quad);
                float intensidade = t * t * (é_lua ? 0.35f : 0.55f);
                linha[x] = misturar_cores_rgba(linha[x], cor_halo, intensidade);
            }
        }
    }
}

static void renderizar_astro_céu(
    Tela* tela,
    const EstadoJogo* jogo,
    float luminosidade
) {
    float órbita = jogo->tempo_decorrido * 0.015f;
    Vetor3 dir_astro = vetor3_normalizar((Vetor3){
        0.4f * matemática_cosseno(órbita) - 0.5f * matemática_seno(órbita),
        0.78f + 0.06f * matemática_seno(órbita * 0.5f),
        -0.5f * matemática_cosseno(órbita) - 0.4f * matemática_seno(órbita)
    });

    int cx = 0, cy = 0;
    float escala = 0.0f;
    if (!projetar_direção_céu(dir_astro, jogo->câmara, tela->largura, tela->altura, &cx, &cy, &escala)) {
        return;
    }

    bool é_noite = (luminosidade <= 0.42f);
    int raio = (int)(escala * (é_noite ? 24.0f : 30.0f));

    if (é_noite) {
        desenhar_disco_celeste(tela, cx, cy, raio, 0xFFF8E7FF, 0xCAE9FFFF, true);
    } else {
        uint32_t cor_sol  = (luminosidade < 0.65f) ? 0xFF9F1CFF : 0xFFF3B0FF;
        uint32_t cor_halo = (luminosidade < 0.65f) ? 0xFF5400FF : 0xFFD166FF;
        desenhar_disco_celeste(tela, cx, cy, raio, cor_sol, cor_halo, false);
    }
}

static void renderizar_horizonte_montanhas(
    Tela* tela,
    const EstadoJogo* jogo,
    float luminosidade
) {
    float escala_y   = 1.0f / matemática_tangente(jogo->câmara.campo_visão * 0.5f);
    float aspeto     = (tela->altura > 0) ? ((float)tela->largura / (float)tela->altura) : 1.0f;
    float fov_horiz  = jogo->câmara.campo_visão * aspeto;
    float sin_arf    = matemática_seno(jogo->câmara.arfagem);
    float cos_arf    = matemática_cosseno(jogo->câmara.arfagem);

    uint32_t cor_fundo  = misturar_cores_rgba(jogo->cor_céu, 0x1D3557FF, luminosidade > 0.45f ? 0.35f : 0.25f);
    uint32_t cor_frente = misturar_cores_rgba(jogo->cor_céu, 0x0B132BFF, luminosidade > 0.45f ? 0.62f : 0.72f);

    for (int x = 0; x < tela->largura; x++) {
        float ndc_x   = (2.0f * ((float)x + 0.5f) / (float)tela->largura) - 1.0f;
        float azimute = jogo->câmara.guinada + ndc_x * (fov_horiz * 0.5f);

        float pico_distante = 0.075f + 0.045f * matemática_seno(azimute * 3.0f + 0.5f)
                                     + 0.025f * matemática_cosseno(azimute * 7.0f);
        float pico_próximo  = 0.040f + 0.030f * matemática_seno(azimute * 5.0f + 1.8f)
                                     + 0.018f * matemática_cosseno(azimute * 11.0f);

        float y_cam_dist = pico_distante * cos_arf - sin_arf;
        float z_cam_dist = pico_distante * sin_arf + cos_arf;
        int topo_dist = (z_cam_dist > 0.05f)
            ? (int)((1.0f - (y_cam_dist / z_cam_dist) * escala_y) * 0.5f * (float)tela->altura)
            : tela->altura;

        float y_cam_prox = pico_próximo * cos_arf - sin_arf;
        float z_cam_prox = pico_próximo * sin_arf + cos_arf;
        int topo_prox = (z_cam_prox > 0.05f)
            ? (int)((1.0f - (y_cam_prox / z_cam_prox) * escala_y) * 0.5f * (float)tela->altura)
            : tela->altura;

        int y_ini_dist = (topo_dist < 0) ? 0 : topo_dist;
        int y_ini_prox = (topo_prox < 0) ? 0 : topo_prox;

        for (int y = y_ini_dist; y < y_ini_prox && y < tela->altura; y++) {
            tela->píxeis[(size_t)y * (size_t)tela->largura + (size_t)x] = cor_fundo;
        }
        for (int y = y_ini_prox; y < tela->altura; y++) {
            tela->píxeis[(size_t)y * (size_t)tela->largura + (size_t)x] = cor_frente;
        }
    }
}

static void renderizar_céu(Tela* tela, const EstadoJogo* jogo) {
    float luminosidade = calcular_luminosidade_céu(jogo->cor_céu);
    renderizar_gradiente_céu(tela, jogo->cor_céu, jogo->câmara.arfagem, jogo->câmara.campo_visão);
    renderizar_estrelas_céu(tela, jogo, luminosidade);
    renderizar_astro_céu(tela, jogo, luminosidade);
    renderizar_horizonte_montanhas(tela, jogo, luminosidade);
    renderizar_nuvens_céu(tela, jogo, luminosidade);
}

static void renderizar_transparentes_ordenados(
    Tela* tela,
    const EstadoJogo* jogo,
    Matriz4 vista_projeção,
    Vetor3 direção_luz
) {
    ItemTransparente lista[MÁX_PLATAFORMAS + MÁX_VENTOINHAS];
    size_t total = 0;

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        const Entidade* plat = &jogo->plataformas[i];
        if (!plat->destruída && (plat->cor & 0xFFu) < 255u) {
            Vetor3 diff = vetor3_subtrair(plat->posição, jogo->câmara.posição);
            lista[total++] = (ItemTransparente){
                .caixa              = *plat,
                .textura            = obter_textura_plataforma(plat->tipo),
                .distância_quadrada = vetor3_produto_interno(diff, diff)
            };
        }
    }

    for (size_t i = 0; i < jogo->total_ventoinhas; i++) {
        const Ventoinha* v = &jogo->ventoinhas[i];
        float metade_altura = v->altura_corrente * 0.5f;
        Entidade coluna_ar = {
            .posição = { v->posição.x, v->posição.y + metade_altura, v->posição.z },
            .tamanho = { v->tamanho_base.x * 0.9f, metade_altura, v->tamanho_base.z * 0.9f },
            .cor     = 0xCAF0F838u
        };
        Vetor3 diff = vetor3_subtrair(coluna_ar.posição, jogo->câmara.posição);
        lista[total++] = (ItemTransparente){
            .caixa              = coluna_ar,
            .textura            = TEXTURA_CÍCLICA,
            .distância_quadrada = vetor3_produto_interno(diff, diff)
        };
    }

    for (size_t i = 1; i < total; i++) {
        ItemTransparente chave = lista[i];
        size_t j = i;
        while (j > 0 && lista[j - 1].distância_quadrada < chave.distância_quadrada) {
            lista[j] = lista[j - 1];
            j--;
        }
        lista[j] = chave;
    }

    for (size_t i = 0; i < total; i++) {
        desenhar_caixa(
            tela, lista[i].caixa, vista_projeção,
            jogo->câmara.posição, direção_luz, jogo->cor_céu, lista[i].textura, jogo->tempo_decorrido
        );
    }
}

void renderizar_jogo(Tela* tela, const EstadoJogo* jogo) {
    constexpr Vetor3 DIREÇÃO_LUZ = { 0.4f, 0.8f, -0.5f };

    renderizar_céu(tela, jogo);

    float aspeto = (tela->altura > 0) ? ((float)tela->largura / (float)tela->altura) : 1.0f;
    Matriz4 projeção_atual = matriz4_projeção_perspetiva(
        jogo->câmara.campo_visão,
        aspeto,
        jogo->câmara.plano_próximo,
        jogo->câmara.plano_distante
    );
    Matriz4 vista = matriz4_vista(jogo->câmara);
    Matriz4 vista_projeção = matriz4_multiplicar(vista, projeção_atual);

    for (size_t i = 0; i < jogo->total_plataformas; i++) {
        const Entidade* plat = &jogo->plataformas[i];
        if (!plat->destruída && (plat->cor & 0xFFu) == 255u) {
            TipoTextura tex_plat = obter_textura_plataforma(plat->tipo);
            desenhar_caixa(tela, *plat, vista_projeção, jogo->câmara.posição, DIREÇÃO_LUZ, jogo->cor_céu, tex_plat, jogo->tempo_decorrido);
        }
    }

    desenhar_sombra_projetada(tela, jogo->jogador, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);
    desenhar_sombra_projetada(tela, jogo->objetivo, jogo->plataformas, jogo->total_plataformas, vista_projeção, jogo->cor_céu);

    desenhar_octaedro(tela, jogo->objetivo, vista_projeção, jogo->câmara.posição, DIREÇÃO_LUZ, jogo->cor_céu, TEXTURA_NENHUMA, 0.0f);
    renderizar_pontos_controlo(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_colecionáveis(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_chaves(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_inimigos(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_canhões_e_projéteis(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_ventoinhas(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_interruptores(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_tirolesas(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_ganchos(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    renderizar_powerups(tela, jogo, vista_projeção, DIREÇÃO_LUZ);

    renderizar_jogador(tela, jogo, vista_projeção, DIREÇÃO_LUZ);

    renderizar_partículas(tela, jogo->partículas, MÁX_PARTÍCULAS, vista_projeção, jogo->câmara.posição, DIREÇÃO_LUZ, jogo->cor_céu);

    renderizar_transparentes_ordenados(tela, jogo, vista_projeção, DIREÇÃO_LUZ);

    renderizar_editor_3d(tela, jogo, vista_projeção, DIREÇÃO_LUZ);
    aplicar_pós_processamento_ecrã(tela, jogo);

    if (jogo->fase_atual == FASE_A_JOGAR) {
        renderizar_hud(tela, jogo);
    } else if (jogo->fase_atual == FASE_EDITOR) {
        renderizar_hud_editor(tela, jogo);
    }
    renderizar_sobreposição_estado(tela, jogo);
}

static void alternar_nível_menu(EstadoJogo* jogo, SistemaÁudio* áudio, int delta) {
    if (delta < 0) {
        jogo->nível_selecionado_menu = (jogo->nível_selecionado_menu == 0)
            ? (TOTAL_NÍVEIS - 1)
            : (jogo->nível_selecionado_menu - 1);
    } else {
        jogo->nível_selecionado_menu = (jogo->nível_selecionado_menu + 1) % TOTAL_NÍVEIS;
    }

    carregar_nível(jogo, jogo->nível_selecionado_menu);
    tocar_som(áudio, SOM_COLECIONÁVEL);
}

static void processar_tecla_estado(
    SDL_Scancode tecla,
    const bool* estado_teclado,
    EstadoJogo* jogo,
    SistemaÁudio* áudio,
    SDL_Window* janela,
    bool* a_correr
) {
    if (tecla == SDL_SCANCODE_M) {
        áudio->música_ativa = !áudio->música_ativa;
    } else if (tecla == SDL_SCANCODE_Q) {
        *a_correr = false;
    } else if (tecla == SDL_SCANCODE_F7 && (jogo->fase_atual == FASE_MENU || jogo->fase_atual == FASE_A_JOGAR)) {
        if (carregar_nível_dinâmico_ficheiro(jogo)) {
            tocar_som(áudio, SOM_OBJETIVO);
        }
    } else if (jogo->fase_atual == FASE_MENU && (tecla == SDL_SCANCODE_LEFT || tecla == SDL_SCANCODE_A)) {
        alternar_nível_menu(jogo, áudio, -1);
    } else if (jogo->fase_atual == FASE_MENU && (tecla == SDL_SCANCODE_RIGHT || tecla == SDL_SCANCODE_D)) {
        alternar_nível_menu(jogo, áudio, 1);
    } else if (tecla == SDL_SCANCODE_P || tecla == SDL_SCANCODE_ESCAPE) {
        if (jogo->fase_atual == FASE_A_JOGAR) {
            jogo->fase_atual = FASE_PAUSA;
            SDL_SetWindowRelativeMouseMode(janela, false);
        } else if (jogo->fase_atual == FASE_PAUSA) {
            jogo->fase_atual = FASE_A_JOGAR;
            SDL_SetWindowRelativeMouseMode(janela, true);
        } else if (jogo->fase_atual == FASE_MENU) {
            *a_correr = false;
        }
    } else if (tecla == SDL_SCANCODE_RETURN || tecla == SDL_SCANCODE_SPACE) {
        if (jogo->fase_atual == FASE_MENU) {
            jogo->pontuação = 0;
            carregar_nível(jogo, jogo->nível_selecionado_menu);
            jogo->câmara.guinada = 0.0f;
            jogo->fase_atual = FASE_A_JOGAR;
            SDL_SetWindowRelativeMouseMode(janela, true);
            tocar_som(áudio, SOM_PONTO_CONTROLO);
        } else if (jogo->fase_atual == FASE_VITÓRIA) {
            jogo->pontuação = 0;
            jogo->nível_selecionado_menu = 0;
            carregar_nível(jogo, 0);
            jogo->fase_atual = FASE_MENU;
        } else if (jogo->fase_atual == FASE_DERROTA) {
            jogo->pontuação = (jogo->pontuação >= 300) ? (jogo->pontuação - 300) : 0;
            carregar_nível(jogo, jogo->nível_atual);
            jogo->fase_atual = FASE_A_JOGAR;
            SDL_SetWindowRelativeMouseMode(janela, true);
            tocar_som(áudio, SOM_PONTO_CONTROLO);
        }
    }

    if (tecla == SDL_SCANCODE_F1) {
        if (jogo->fase_atual == FASE_A_JOGAR || jogo->fase_atual == FASE_MENU) {
            jogo->fase_atual = FASE_EDITOR;
            jogo->editor.distância_câmara_anterior = jogo->câmara.distância;
            jogo->editor.cursor = jogo->jogador.posição;
            jogo->editor.alvo_câmara = jogo->jogador.posição;
            jogo->editor.altura_plano_construção = jogo->jogador.posição.y;
            jogo->editor.passo_grelha = 0.5f;
            jogo->editor.índice_selecionado = -1;
            jogo->editor.a_rodar_câmara = false;
            jogo->editor.histórico_inicializado = false;
            editor_registar_histórico(jogo);
            SDL_SetWindowRelativeMouseMode(janela, false);
            tocar_som(áudio, SOM_INTERRUPTOR);
        } else if (jogo->fase_atual == FASE_EDITOR) {
            jogo->jogador.posição = jogo->editor.cursor;
            jogo->jogador.velocidade = (Vetor3){ 0.0f, 0.0f, 0.0f };
            jogo->câmara.distância = (jogo->editor.distância_câmara_anterior > 0.1f)
                ? jogo->editor.distância_câmara_anterior : 8.5f;
            jogo->fase_atual = FASE_A_JOGAR;
            SDL_SetWindowRelativeMouseMode(janela, true);
            tocar_som(áudio, SOM_PONTO_CONTROLO);
        }
        return;
    }
    if (jogo->fase_atual == FASE_EDITOR) {
        processar_tecla_editor(tecla, estado_teclado, jogo, áudio);
        return;
    }
}

static void executar_passo_simulação(
    EstadoJogo* jogo,
    const bool* estado_teclado,
    SistemaÁudio* áudio,
    float* acumulador_tempo,
    float delta_tempo
) {
    constexpr float PASSO_FÍSICA_FIXO  = 1.0f / 120.0f;
    constexpr float DELTA_TEMPO_MÁXIMO = 0.1f;

    float dt_limitado = mínimo(delta_tempo, DELTA_TEMPO_MÁXIMO);
    *acumulador_tempo += dt_limitado;

    while (*acumulador_tempo >= PASSO_FÍSICA_FIXO) {
        atualizar_jogo(jogo, estado_teclado, áudio, PASSO_FÍSICA_FIXO);
        *acumulador_tempo -= PASSO_FÍSICA_FIXO;
    }

    atualizar_áudio(áudio, dt_limitado);
}

static bool editor_botão_permite_repetição(AçãoBotãoEditor ação) {
    if (ação >= BOTÃO_PROP_POS_X_MENOS && ação <= BOTÃO_PROP_EXTRA_MAIS) {
        return true;
    }

    switch (ação) {
        case BOTÃO_EDITOR_SUBTIPO_MENOS:
        case BOTÃO_EDITOR_SUBTIPO_MAIS:
        case BOTÃO_EDITOR_PLANO_DESCER:
        case BOTÃO_EDITOR_PLANO_SUBIR:
        case BOTÃO_EDITOR_ZOOM_APROXIMAR:
        case BOTÃO_EDITOR_ZOOM_AFASTAR:
            return true;
        default:
            return false;
    }
}

static void editor_atualizar_repetição_botão(
    EstadoJogo* jogo,
    SistemaÁudio* áudio,
    SDL_Window* janela,
    int largura_tela,
    float delta_tempo
) {
    constexpr float ATRASO_INICIAL_REPETIÇÃO   = 0.35f;
    constexpr float INTERVALO_REPETIÇÃO_RÁPIDA = 0.07f;

    EstadoEditor* ed = &jogo->editor;
    if (ed->botão_premido == BOTÃO_EDITOR_NENHUM) {
        return;
    }

    AçãoBotãoEditor sob_rato = editor_obter_botão_sob_rato(jogo, largura_tela, ed->rato_x, ed->rato_y);
    if (sob_rato != ed->botão_premido) {
        ed->temporizador_repetição_botão = ATRASO_INICIAL_REPETIÇÃO;
        return;
    }

    ed->temporizador_repetição_botão -= delta_tempo;
    if (ed->temporizador_repetição_botão <= 0.0f) {
        ed->temporizador_repetição_botão = INTERVALO_REPETIÇÃO_RÁPIDA;
        editor_executar_ação_botão(ed->botão_premido, jogo, áudio, janela);
    }
}

static void processar_eventos_rato_editor(
    const SDL_Event* evento,
    EstadoJogo* jogo,
    SistemaÁudio* áudio,
    SDL_Window* janela,
    int largura_tela,
    int altura_tela
) {
    constexpr float ATRASO_INICIAL_REPETIÇÃO = 0.35f;

    EstadoEditor* ed = &jogo->editor;
    if (evento->type == SDL_EVENT_MOUSE_MOTION) {
        ed->rato_x = evento->motion.x;
        ed->rato_y = evento->motion.y;
        if (ed->a_rodar_câmara) {
            constexpr float SENSIBILIDADE_ROTAÇÃO_EDITOR = 0.0012f;
            jogo->câmara.guinada += evento->motion.xrel * SENSIBILIDADE_ROTAÇÃO_EDITOR;
            jogo->câmara.arfagem -= evento->motion.yrel * SENSIBILIDADE_ROTAÇÃO_EDITOR;
            jogo->câmara.arfagem = limitar(jogo->câmara.arfagem, -1.35f, 0.65f);
        }
    } else if (evento->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        ed->rato_x = evento->button.x;
        ed->rato_y = evento->button.y;
        if (evento->button.button == SDL_BUTTON_RIGHT) {
            ed->a_rodar_câmara = true;
        } else if (evento->button.button == SDL_BUTTON_LEFT) {
            AçãoBotãoEditor botão = editor_obter_botão_sob_rato(jogo, largura_tela, ed->rato_x, ed->rato_y);
            int x_painel_prop = (largura_tela - 228 < 550) ? 550 : (largura_tela - 228);
            bool no_painel_prop = (ed->índice_selecionado >= 0) &&
                                  (ed->rato_x >= (float)x_painel_prop && ed->rato_x <= (float)(x_painel_prop + 212)) &&
                                  (ed->rato_y >= 96.0f && ed->rato_y <= 360.0f);

            if (botão != BOTÃO_EDITOR_NENHUM) {
                editor_executar_ação_botão(botão, jogo, áudio, janela);
                if (editor_botão_permite_repetição(botão)) {
                    ed->botão_premido                = botão;
                    ed->temporizador_repetição_botão = ATRASO_INICIAL_REPETIÇÃO;
                }
            } else if ((ed->rato_x >= 16.0f && ed->rato_x <= 534.0f && ed->rato_y >= 16.0f && ed->rato_y <= 86.0f) || no_painel_prop) {
                return;
            } else if (ed->ponto_secundário_alvo != ARRASTO_NENHUM) {
                editor_iniciar_arrasto(jogo, ed->ponto_secundário_alvo, largura_tela, altura_tela);
                tocar_som(áudio, SOM_INTERRUPTOR);
            } else if (ed->índice_alvo_raio >= 0) {
                ed->índice_selecionado    = ed->índice_alvo_raio;
                ed->categoria_selecionada = ed->categoria_alvo_raio;
                ed->categoria             = ed->categoria_alvo_raio;
                editor_iniciar_arrasto(jogo, ARRASTO_PLANO_XZ, largura_tela, altura_tela);
                tocar_som(áudio, SOM_CHAVE);
            } else {
                editor_inserir_elemento(jogo, áudio);
            }
        }
    } else if (evento->type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (evento->button.button == SDL_BUTTON_RIGHT) {
            ed->a_rodar_câmara = false;
        } else if (evento->button.button == SDL_BUTTON_LEFT) {
            ed->botão_premido                = BOTÃO_EDITOR_NENHUM;
            ed->temporizador_repetição_botão = 0.0f;

            if (ed->modo_arrasto != ARRASTO_NENHUM) {
                if (ed->houve_alteração_arrasto) {
                    editor_registar_histórico(jogo);
                    tocar_som(áudio, SOM_ATERRAGEM);
                }
                ed->modo_arrasto            = ARRASTO_NENHUM;
                ed->houve_alteração_arrasto = false;
            }
        }
    }
}

int main(void) {
    constexpr int LARGURA_INICIAL = 800;
    constexpr int ALTURA_INICIAL  = 600;

    if (!SDL_Init(SDL_INIT_VIDEO)) return 1;

    SistemaÁudio áudio = {0};
    inicializar_áudio(&áudio);

    SDL_Window* janela = SDL_CreateWindow(
        "Plataformas 3D - C23",
        LARGURA_INICIAL,
        ALTURA_INICIAL,
        SDL_WINDOW_RESIZABLE
    );
    SDL_Renderer* renderizador = janela ? SDL_CreateRenderer(janela, NULL) : NULL;
    SDL_Texture* textura       = NULL;
    Tela tela                  = {0};
    EstadoJogo jogo            = {0};

    inicializar_nível(&jogo, LARGURA_INICIAL, ALTURA_INICIAL);

    if (!renderizador || !redimensionar_tela(&tela, renderizador, &textura, &jogo, LARGURA_INICIAL, ALTURA_INICIAL)) {
        free(tela.píxeis);
        free(tela.profundidade);
        free(tela.linha_pós);
        libertar_áudio(&áudio);
        if (textura) SDL_DestroyTexture(textura);
        if (renderizador) SDL_DestroyRenderer(renderizador);
        if (janela) SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }

    uint64_t tempo_anterior = SDL_GetTicksNS();
    float acumulador_tempo  = 0.0f;
    bool a_correr           = true;

    while (a_correr) {
        uint64_t tempo_atual = SDL_GetTicksNS();
        float delta_tempo = (float)(tempo_atual - tempo_anterior) * 1e-9f;
        tempo_anterior = tempo_atual;

        const bool* estado_teclado = SDL_GetKeyboardState(NULL);
        SDL_Event evento;
        while (SDL_PollEvent(&evento)) {
            if (jogo.fase_atual == FASE_EDITOR) {
                processar_eventos_rato_editor(&evento, &jogo, &áudio, janela, tela.largura, tela.altura);
            } else if (evento.type == SDL_EVENT_MOUSE_MOTION && jogo.fase_atual == FASE_A_JOGAR) {
                constexpr float SENSIBILIDADE_RATO = 0.003f;
                jogo.câmara.guinada += evento.motion.xrel * SENSIBILIDADE_RATO;
                jogo.câmara.arfagem -= evento.motion.yrel * SENSIBILIDADE_RATO;
                jogo.câmara.arfagem = limitar(jogo.câmara.arfagem, -1.35f, 0.65f);
            }

            if (evento.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                if (!redimensionar_tela(&tela, renderizador, &textura, &jogo, evento.window.data1, evento.window.data2)) {
                    a_correr = false;
                }
            }
            if (evento.type == SDL_EVENT_QUIT) {
                a_correr = false;
            }
            if (evento.type == SDL_EVENT_KEY_DOWN && !evento.key.repeat) {
                processar_tecla_estado(evento.key.scancode, estado_teclado, &jogo, &áudio, janela, &a_correr);
            }
        }

        executar_passo_simulação(&jogo, estado_teclado, &áudio, &acumulador_tempo, delta_tempo);

        if (jogo.fase_atual == FASE_EDITOR) {
            editor_atualizar_repetição_botão(&jogo, &áudio, janela, tela.largura, delta_tempo);
            editor_atualizar_borda_câmara(&jogo, tela.largura, tela.altura, delta_tempo);
            editor_atualizar_alvo_raio(&jogo, tela.largura, tela.altura);
        }

        if (tela.largura > 0 && tela.altura > 0 && textura) {
            renderizar_jogo(&tela, &jogo);
            SDL_UpdateTexture(textura, NULL, tela.píxeis, tela.largura * (int)sizeof(uint32_t));
            SDL_RenderClear(renderizador);
            SDL_RenderTexture(renderizador, textura, NULL, NULL);
            SDL_RenderPresent(renderizador);
        }
    }

    free(tela.píxeis);
    free(tela.profundidade);
    free(tela.linha_pós);
    libertar_áudio(&áudio);
    SDL_DestroyTexture(textura);
    SDL_DestroyRenderer(renderizador);
    SDL_DestroyWindow(janela);
    SDL_Quit();

    return 0;
}
