#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

#define LARGURA_ECRÃ 800
#define ALTURA_ECRÃ 600
#define PI 3.14159265358979323846f

typedef struct {
    float x;
    float y;
    float z;
} Vetor3D;

typedef struct {
    float m[4][4];
} Matriz4x4;

typedef struct {
    Vetor3D vértices[3];
    Vetor3D normais[3];
    float   intensidades[3];
} Triângulo;

typedef struct {
    Triângulo* triângulos;
    int        total_triângulos;
} Malha3D;

typedef struct {
    Malha3D malha;
    Vetor3D posição;
    Vetor3D rotação;
} InstânciaObjeto;

typedef struct {
    uint32_t* píxeis;
    float*    buffer_de_profundidade;
    int       largura;
    int       altura;
} Tela;

typedef enum {
    SOMBREAMENTO_PLANO,
    SOMBREAMENTO_GOURAUD,
    SOMBREAMENTO_PHONG
} ModoSombreamento;

Vetor3D vetor3d_subtrair(Vetor3D a, Vetor3D b) {
    return (Vetor3D){a.x - b.x, a.y - b.y, a.z - b.z};
}

Vetor3D vetor3d_produto_vetorial(Vetor3D a, Vetor3D b) {
    return (Vetor3D){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

Vetor3D vetor3d_normalizar(Vetor3D v) {
    float comprimento = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (comprimento == 0.0f) return v;
    return (Vetor3D){v.x / comprimento, v.y / comprimento, v.z / comprimento};
}

Vetor3D triângulo_calcular_normal(Triângulo t) {
    Vetor3D a1 = vetor3d_subtrair(t.vértices[1], t.vértices[0]);
    Vetor3D a2 = vetor3d_subtrair(t.vértices[2], t.vértices[0]);
    return vetor3d_produto_vetorial(a1, a2);
}

float vetor3d_produto_escalar(Vetor3D a, Vetor3D b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

void ordenar_vértices_por_y(
    Vetor3D* v0, Vetor3D* v1, Vetor3D* v2,
    float* i0, float* i1, float* i2,
    Vetor3D* n0, Vetor3D* n1, Vetor3D* n2,
    Vetor3D* m0, Vetor3D* m1, Vetor3D* m2
) {
    if (v0->y > v1->y) {
        Vetor3D tv = *v0; *v0 = *v1; *v1 = tv;
        float   ti = *i0; *i0 = *i1; *i1 = ti;
        Vetor3D tn = *n0; *n0 = *n1; *n1 = tn;
        Vetor3D tm = *m0; *m0 = *m1; *m1 = tm;
    }
    if (v0->y > v2->y) {
        Vetor3D tv = *v0; *v0 = *v2; *v2 = tv;
        float   ti = *i0; *i0 = *i2; *i2 = ti;
        Vetor3D tn = *n0; *n0 = *n2; *n2 = tn;
        Vetor3D tm = *m0; *m0 = *m2; *m2 = tm;
    }
    if (v1->y > v2->y) {
        Vetor3D tv = *v1; *v1 = *v2; *v2 = tv;
        float   ti = *i1; *i1 = *i2; *i2 = ti;
        Vetor3D tn = *n1; *n1 = *n2; *n2 = tn;
        Vetor3D tm = *m1; *m1 = *m2; *m2 = tm;
    }
}

Vetor3D vetor3d_interpolar(Vetor3D a, Vetor3D b, float t) {
    return (Vetor3D){
        a.x + t * (b.x - a.x),
        a.y + t * (b.y - a.y),
        a.z + t * (b.z - a.z)
    };
}

Vetor3D vetor3d_multiplicar_escalar(Vetor3D v, float s) {
    return (Vetor3D){v.x * s, v.y * s, v.z * s};
}

Matriz4x4 matriz4x4_identidade(void) {
    Matriz4x4 mat = {0};
    mat.m[0][0] = 1.0f;
    mat.m[1][1] = 1.0f;
    mat.m[2][2] = 1.0f;
    mat.m[3][3] = 1.0f;
    return mat;
}

Matriz4x4 matriz4x4_multiplicar(Matriz4x4 a, Matriz4x4 b) {
    Matriz4x4 resultado = {0};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            resultado.m[i][j] = a.m[i][0] * b.m[0][j] +
                                a.m[i][1] * b.m[1][j] +
                                a.m[i][2] * b.m[2][j] +
                                a.m[i][3] * b.m[3][j];
        }
    }
    return resultado;
}

Vetor3D matriz4x4_multiplicar_vetor3d(Matriz4x4 m, Vetor3D v) {
    float x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0];
    float y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1];
    float z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2];
    float w = v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3];

    if (w != 0.0f) {
        x /= w; y /= w; z /= w;
    }
    return (Vetor3D){x, y, z};
}

Matriz4x4 matriz4x4_rotação_x(float ângulo) {
    Matriz4x4 mat = matriz4x4_identidade();
    mat.m[1][1] = cosf(ângulo);
    mat.m[1][2] = sinf(ângulo);
    mat.m[2][1] = -sinf(ângulo);
    mat.m[2][2] = cosf(ângulo);
    return mat;
}

Matriz4x4 matriz4x4_rotação_y(float ângulo) {
    Matriz4x4 mat = matriz4x4_identidade();
    mat.m[0][0] = cosf(ângulo);
    mat.m[0][2] = -sinf(ângulo);
    mat.m[2][0] = sinf(ângulo);
    mat.m[2][2] = cosf(ângulo);
    return mat;
}

Matriz4x4 matriz4x4_translação(float x, float y, float z) {
    Matriz4x4 mat = matriz4x4_identidade();
    mat.m[3][0] = x;
    mat.m[3][1] = y;
    mat.m[3][2] = z;
    return mat;
}

Matriz4x4 matriz4x4_perspetiva(float fov_radianos, float aspeto, float próximo, float distante) {
    Matriz4x4 mat = {0};
    float f = 1.0f / tanf(fov_radianos * 0.5f);
    mat.m[0][0] = f / aspeto;
    mat.m[1][1] = f;
    mat.m[2][2] = distante / (distante - próximo);
    mat.m[2][3] = 1.0f;
    mat.m[3][2] = (-distante * próximo) / (distante - próximo);
    return mat;
}

Tela tela_criar(int largura, int altura) {
    Tela tela;
    tela.largura = largura;
    tela.altura = altura;
    tela.píxeis = malloc(sizeof(uint32_t) * largura * altura);
    tela.buffer_de_profundidade = malloc(sizeof(float) * largura * altura);
    return tela;
}

void tela_limpar(Tela* tela, uint32_t cor_fundo) {
    int total_píxeis = tela->largura * tela->altura;
    for (int i = 0; i < total_píxeis; i++) {
        tela->píxeis[i] = cor_fundo;
        tela->buffer_de_profundidade[i] = 0.0f;
    }
}

Vetor3D projetar_vértice(Vetor3D v_mundo, Matriz4x4 mat_projeção, int largura_tela, int altura_tela) {
    float x = v_mundo.x * mat_projeção.m[0][0] + v_mundo.y * mat_projeção.m[1][0] + v_mundo.z * mat_projeção.m[2][0] + mat_projeção.m[3][0];
    float y = v_mundo.x * mat_projeção.m[0][1] + v_mundo.y * mat_projeção.m[1][1] + v_mundo.z * mat_projeção.m[2][1] + mat_projeção.m[3][1];
    float w = v_mundo.x * mat_projeção.m[0][3] + v_mundo.y * mat_projeção.m[1][3] + v_mundo.z * mat_projeção.m[2][3] + mat_projeção.m[3][3];

    float inv_w = (w != 0.0f) ? (1.0f / w) : 0.0f;
    x *= inv_w;
    y *= inv_w;

    return (Vetor3D){
        .x = (x + 1.0f) * 0.5f * (float)largura_tela,
        .y = (1.0f - (y + 1.0f) * 0.5f) * (float)altura_tela,
        .z = inv_w
    };
}

void tela_destruir(Tela* tela) {
    free(tela->píxeis);
    free(tela->buffer_de_profundidade);
    tela->píxeis = NULL;
    tela->buffer_de_profundidade = NULL;
}

bool verificar_face_visível(Triângulo t_transformado) {
    Vetor3D normal_mundo = triângulo_calcular_normal(t_transformado);
    Vetor3D raio_visão = vetor3d_subtrair(t_transformado.vértices[0], (Vetor3D){0.0f, 0.0f, 0.0f});

    return (vetor3d_produto_escalar(normal_mundo, raio_visão) < 0.0f);
}

uint32_t cor_multiplicar_intensidade(uint32_t cor, float fator) {
    if (fator < 0.0f) fator = 0.0f;

    uint8_t r = cor & 0xFF;
    uint8_t g = (cor >> 8) & 0xFF;
    uint8_t b = (cor >> 16) & 0xFF;
    uint8_t a = (cor >> 24) & 0xFF;

    float r_final = (float)r * fator;
    float g_final = (float)g * fator;
    float b_final = (float)b * fator;

    r = (r_final > 255.0f) ? 255 : (uint8_t)r_final;
    g = (g_final > 255.0f) ? 255 : (uint8_t)g_final;
    b = (b_final > 255.0f) ? 255 : (uint8_t)b_final;

    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
}

uint32_t calcular_iluminação_plana(Triângulo t, Vetor3D direção_luz, uint32_t cor_base) {
    Vetor3D normal = vetor3d_normalizar(triângulo_calcular_normal(t));

    direção_luz = vetor3d_normalizar(direção_luz);
    float intensidade = vetor3d_produto_escalar(normal, direção_luz);
    if (intensidade < 0.0f) intensidade = 0.0f;

    float ambiente = 0.15f;
    float fator_total = ambiente + intensidade * (1.0f - ambiente);

    return cor_multiplicar_intensidade(cor_base, fator_total);
}

float calcular_fator_iluminação(Vetor3D normal, Vetor3D direção_luz) {
    normal = vetor3d_normalizar(normal);
    direção_luz = vetor3d_normalizar(direção_luz);

    float intensidade = vetor3d_produto_escalar(normal, direção_luz);
    if (intensidade < 0.0f) intensidade = 0.0f;

    float ambiente = 0.15f;
    return ambiente + intensidade * (1.0f - ambiente);
}

float calcular_fator_iluminação_phong(Vetor3D normal, Vetor3D direção_luz, Vetor3D pos_mundo) {
    normal = vetor3d_normalizar(normal);
    direção_luz = vetor3d_normalizar(direção_luz);

    float difusa = vetor3d_produto_escalar(normal, direção_luz);
    if (difusa < 0.0f) difusa = 0.0f;

    Vetor3D direção_visão = vetor3d_normalizar((Vetor3D){-pos_mundo.x, -pos_mundo.y, -pos_mundo.z});
    Vetor3D meio_vetor = vetor3d_normalizar((Vetor3D){
        direção_luz.x + direção_visão.x,
        direção_luz.y + direção_visão.y,
        direção_luz.z + direção_visão.z
    });
    
    float spec_ângulo = vetor3d_produto_escalar(normal, meio_vetor);
    float especular = (spec_ângulo > 0.0f) ? powf(spec_ângulo, 32.0f) : 0.0f;

    float ambiente = 0.15f;
    return ambiente + difusa * (1.0f - ambiente) + especular * 0.5f;
}

Malha3D malha_criar_esfera(float raio, int anéis, int segmentos) {
    Malha3D malha;
    int max_triângulos = anéis * segmentos * 2;
    malha.triângulos = malloc(sizeof(Triângulo) * max_triângulos);
    malha.total_triângulos = 0;

    for (int i = 0; i < anéis; i++) {
        float phi1 = PI * (float)i / (float)anéis;
        float phi2 = PI * (float)(i + 1) / (float)anéis;

        for (int j = 0; j < segmentos; j++) {
            float theta1 = 2.0f * PI * (float)j / (float)segmentos;
            float theta2 = 2.0f * PI * (float)(j + 1) / (float)segmentos;

            Vetor3D v1 = {raio * sinf(phi1) * cosf(theta1), raio * cosf(phi1), raio * sinf(phi1) * sinf(theta1)};
            Vetor3D v2 = {raio * sinf(phi1) * cosf(theta2), raio * cosf(phi1), raio * sinf(phi1) * sinf(theta2)};
            Vetor3D v3 = {raio * sinf(phi2) * cosf(theta1), raio * cosf(phi2), raio * sinf(phi2) * sinf(theta1)};
            Vetor3D v4 = {raio * sinf(phi2) * cosf(theta2), raio * cosf(phi2), raio * sinf(phi2) * sinf(theta2)};

            Vetor3D n1 = vetor3d_normalizar(v1);
            Vetor3D n2 = vetor3d_normalizar(v2);
            Vetor3D n3 = vetor3d_normalizar(v3);
            Vetor3D n4 = vetor3d_normalizar(v4);

            if (i != 0) {
                malha.triângulos[malha.total_triângulos++] = (Triângulo){
                    .vértices = {v1, v2, v3},
                    .normais  = {n1, n2, n3}
                };
            }
            if (i != anéis - 1) {
                malha.triângulos[malha.total_triângulos++] = (Triângulo){
                    .vértices = {v2, v4, v3},
                    .normais  = {n2, n4, n3}
                };
            }
        }
    }
    return malha;
}

Matriz4x4 instância_calcular_matriz_mundo(InstânciaObjeto obj) {
    Matriz4x4 mat_rot_y = matriz4x4_rotação_y(obj.rotação.y);
    Matriz4x4 mat_rot_x = matriz4x4_rotação_x(obj.rotação.x);
    Matriz4x4 mat_trans = matriz4x4_translação(obj.posição.x, obj.posição.y, obj.posição.z);

    Matriz4x4 mat_mundo = matriz4x4_multiplicar(mat_rot_x, mat_rot_y);
    return matriz4x4_multiplicar(mat_mundo, mat_trans);
}

void desenhar_linha_z_buffer_gouraud(Tela* tela, int y, float x1, float z1, float i1, float x2, float z2, float i2, uint32_t cor_base) {
    if (x1 > x2) {
        float temp_x = x1; x1 = x2; x2 = temp_x;
        float temp_z = z1; z1 = z2; z2 = temp_z;
        float temp_i = i1; i1 = i2; i2 = temp_i;
    }

    int início_x = (int)ceilf(x1);
    int fim_x = (int)ceilf(x2);

    if (início_x < 0) início_x = 0;
    if (fim_x > tela->largura) fim_x = tela->largura;

    float dx = x2 - x1;

    for (int x = início_x; x < fim_x; x++) {
        float t = (dx != 0.0f) ? ((float)x - x1) / dx : 0.0f;
        float inv_w = z1 + t * (z2 - z1);
        int índice = y * tela->largura + x;

        if (inv_w > tela->buffer_de_profundidade[índice]) {
            tela->buffer_de_profundidade[índice] = inv_w;
            float intensidade_atual = i1 + t * (i2 - i1);
            tela->píxeis[índice] = cor_multiplicar_intensidade(cor_base, intensidade_atual);
        }
    }
}

void desenhar_linha_z_buffer(
    Tela* tela, int y,
    float x1, float z1, float i1, Vetor3D n1, Vetor3D m1,
    float x2, float z2, float i2, Vetor3D n2, Vetor3D m2,
    uint32_t cor_base, Vetor3D direção_luz, ModoSombreamento modo
) {
    if (x1 > x2) {
        float   temp_x = x1; x1 = x2; x2 = temp_x;
        float   temp_z = z1; z1 = z2; z2 = temp_z;
        float   temp_i = i1; i1 = i2; i2 = temp_i;
        Vetor3D temp_n = n1; n1 = n2; n2 = temp_n;
        Vetor3D temp_m = m1; m1 = m2; m2 = temp_m;
    }

    int início_x = (int)ceilf(x1);
    int fim_x = (int)ceilf(x2);

    if (início_x < 0) início_x = 0;
    if (fim_x > tela->largura) fim_x = tela->largura;

    float dx = x2 - x1;

    for (int x = início_x; x < fim_x; x++) {
        float t = (dx != 0.0f) ? ((float)x - x1) / dx : 0.0f;
        float inv_w = z1 + t * (z2 - z1);
        int índice = y * tela->largura + x;

        if (inv_w > tela->buffer_de_profundidade[índice]) {
            tela->buffer_de_profundidade[índice] = inv_w;

            float w_atual = 1.0f / inv_w;
            float intensidade_atual;

            if (modo == SOMBREAMENTO_PHONG) {
                Vetor3D normal_sobre_w    = vetor3d_interpolar(n1, n2, t);
                Vetor3D pos_mundo_sobre_w = vetor3d_interpolar(m1, m2, t);

                Vetor3D normal_atual    = vetor3d_multiplicar_escalar(normal_sobre_w, w_atual);
                Vetor3D pos_mundo_atual = vetor3d_multiplicar_escalar(pos_mundo_sobre_w, w_atual);

                intensidade_atual = calcular_fator_iluminação_phong(normal_atual, direção_luz, pos_mundo_atual);
            } else {
                float intensidade_sobre_w = i1 + t * (i2 - i1);
                intensidade_atual = intensidade_sobre_w * w_atual;
            }

            tela->píxeis[índice] = cor_multiplicar_intensidade(cor_base, intensidade_atual);
        }
    }
}

void desenhar_triângulo_sombreado(
    Tela* tela, Triângulo t_proj, Triângulo t_mundo,
    uint32_t cor_base, Vetor3D direção_luz, ModoSombreamento modo
) {
    Vetor3D v0 = t_proj.vértices[0], v1 = t_proj.vértices[1], v2 = t_proj.vértices[2];
    float   i0 = t_proj.intensidades[0], i1 = t_proj.intensidades[1], i2 = t_proj.intensidades[2];
    Vetor3D n0 = t_proj.normais[0], n1 = t_proj.normais[1], n2 = t_proj.normais[2];
    Vetor3D m0 = t_mundo.vértices[0], m1 = t_mundo.vértices[1], m2 = t_mundo.vértices[2];

    ordenar_vértices_por_y(&v0, &v1, &v2, &i0, &i1, &i2, &n0, &n1, &n2, &m0, &m1, &m2);

    if (v0.y == v2.y) return;

    i0 *= v0.z;  i1 *= v1.z;  i2 *= v2.z;

    n0 = vetor3d_multiplicar_escalar(n0, v0.z);
    n1 = vetor3d_multiplicar_escalar(n1, v1.z);
    n2 = vetor3d_multiplicar_escalar(n2, v2.z);

    m0 = vetor3d_multiplicar_escalar(m0, v0.z);
    m1 = vetor3d_multiplicar_escalar(m1, v1.z);
    m2 = vetor3d_multiplicar_escalar(m2, v2.z);

    int início_y = (int)ceilf(v0.y);
    int fim_y = (int)ceilf(v2.y);

    if (início_y < 0) início_y = 0;
    if (fim_y > tela->altura) fim_y = tela->altura;

    for (int y = início_y; y < fim_y; y++) {
        bool na_metade_superior = y < v1.y;

        if (na_metade_superior && v0.y == v1.y) continue;
        if (!na_metade_superior && v1.y == v2.y) continue;

        float t_total = (float)(y - v0.y) / (v2.y - v0.y);
        float t_segmento = na_metade_superior ? (float)(y - v0.y) / (v1.y - v0.y) : (float)(y - v1.y) / (v2.y - v1.y);

        float   ax = v0.x + t_total * (v2.x - v0.x);
        float   az = v0.z + t_total * (v2.z - v0.z);
        float   ai = i0   + t_total * (i2 - i0);
        Vetor3D an = vetor3d_interpolar(n0, n2, t_total);
        Vetor3D am = vetor3d_interpolar(m0, m2, t_total);

        float   bx = na_metade_superior ? v0.x + t_segmento * (v1.x - v0.x) : v1.x + t_segmento * (v2.x - v1.x);
        float   bz = na_metade_superior ? v0.z + t_segmento * (v1.z - v0.z) : v1.z + t_segmento * (v2.z - v1.z);
        float   bi = na_metade_superior ? i0   + t_segmento * (i1 - i0)   : i1   + t_segmento * (i2 - i1);
        Vetor3D bn = na_metade_superior ? vetor3d_interpolar(n0, n1, t_segmento) : vetor3d_interpolar(n1, n2, t_segmento);
        Vetor3D bm = na_metade_superior ? vetor3d_interpolar(m0, m1, t_segmento) : vetor3d_interpolar(m1, m2, t_segmento);

        desenhar_linha_z_buffer(tela, y, ax, az, ai, an, am, bx, bz, bi, bn, bm, cor_base, direção_luz, modo);
    }
}

void renderizar_objeto(Tela* tela, InstânciaObjeto obj, Matriz4x4 mat_projeção, Vetor3D direção_luz, uint32_t cor_base, ModoSombreamento modo) {
    Matriz4x4 mat_rot_y = matriz4x4_rotação_y(obj.rotação.y);
    Matriz4x4 mat_rot_x = matriz4x4_rotação_x(obj.rotação.x);
    Matriz4x4 mat_rotação = matriz4x4_multiplicar(mat_rot_x, mat_rot_y);
    Matriz4x4 mat_trans = matriz4x4_translação(obj.posição.x, obj.posição.y, obj.posição.z);
    Matriz4x4 mat_mundo = matriz4x4_multiplicar(mat_rotação, mat_trans);

    for (int i = 0; i < obj.malha.total_triângulos; i++) {
        Triângulo t_original = obj.malha.triângulos[i];
        Triângulo t_transformado, t_projetado;

        for (int v = 0; v < 3; v++) {
            t_transformado.vértices[v] = matriz4x4_multiplicar_vetor3d(mat_mundo, t_original.vértices[v]);
        }

        if (verificar_face_visível(t_transformado)) {
            if (modo == SOMBREAMENTO_PHONG) {
                for (int v = 0; v < 3; v++) {
                    t_projetado.normais[v] = matriz4x4_multiplicar_vetor3d(mat_rotação, t_original.normais[v]);
                }
            } else if (modo == SOMBREAMENTO_GOURAUD) {
                for (int v = 0; v < 3; v++) {
                    Vetor3D normal_rodada = matriz4x4_multiplicar_vetor3d(mat_rotação, t_original.normais[v]);
                    t_projetado.intensidades[v] = calcular_fator_iluminação(normal_rodada, direção_luz);
                }
            } else {
                Vetor3D normal_face = triângulo_calcular_normal(t_transformado);
                float fator_plano = calcular_fator_iluminação(normal_face, direção_luz);
                t_projetado.intensidades[0] = fator_plano;
                t_projetado.intensidades[1] = fator_plano;
                t_projetado.intensidades[2] = fator_plano;
            }

            for (int v = 0; v < 3; v++) {
                t_projetado.vértices[v] = projetar_vértice(
                    t_transformado.vértices[v],
                    mat_projeção,
                    tela->largura,
                    tela->altura
                );
            }

            desenhar_triângulo_sombreado(tela, t_projetado, t_transformado, cor_base, direção_luz, modo);
        }
    }
}

#include <time.h>
#include <SDL3/SDL.h>

typedef struct {
    SDL_Window*   janela;
    SDL_Renderer* renderizador;
    SDL_Texture*  textura;
} SubsistemaJanela;

bool inicializar_janela(SubsistemaJanela* sj, int largura, int altura) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    sj->janela = SDL_CreateWindow(
        "Demonstração de Flat Shading Autónoma em C23 (Esfera)",
        largura,
        altura,
        0
    );
    if (!sj->janela) return false;

    sj->renderizador = SDL_CreateRenderer(sj->janela, NULL);
    if (!sj->renderizador) return false;

    sj->textura = SDL_CreateTexture(
        sj->renderizador,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        largura,
        altura
    );
    if (!sj->textura) return false;

    return true;
}

void processar_eventos(bool* em_execução) {
    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        if (evento.type == SDL_EVENT_QUIT) {
            *em_execução = false;
        }
    }
}

void atualizar_janela_com_tela(SubsistemaJanela* sj, const Tela* tela) {

    SDL_UpdateTexture(
        sj->textura,
        NULL,
        tela->píxeis,
        tela->largura * (int)sizeof(uint32_t)
    );

    SDL_RenderClear(sj->renderizador);

    SDL_RenderTexture(sj->renderizador, sj->textura, NULL, NULL);

    SDL_RenderPresent(sj->renderizador);
}

void destruir_janela(SubsistemaJanela* sj) {
    SDL_DestroyTexture(sj->textura);
    SDL_DestroyRenderer(sj->renderizador);
    SDL_DestroyWindow(sj->janela);
    SDL_Quit();
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;

    SubsistemaJanela sistema_visual;
    if (!inicializar_janela(&sistema_visual, LARGURA_ECRÃ, ALTURA_ECRÃ)) {
        return -1;
    }

    Tela tela = tela_criar(LARGURA_ECRÃ, ALTURA_ECRÃ);

    InstânciaObjeto objeto = {
        .malha = malha_criar_esfera(2.0f, 16, 24),
        .posição = {0.0f, 0.0f, 6.0f},
        .rotação = {0.0f, 0.0f, 0.0f}
    };

    Vetor3D direção_luz = {1.0f, 1.0f, -1.0f};

    uint32_t cor_base_objeto = 0xFF0096FF;

    Matriz4x4 mat_projeção = matriz4x4_perspetiva(
        PI / 3.0f,
        (float)LARGURA_ECRÃ / ALTURA_ECRÃ,
        0.1f,
        100.0f
    );

    bool em_execução = true;

    srand((unsigned int)time(NULL));
    uint64_t bloco_tempo_anterior = UINT64_MAX;
    ModoSombreamento modo_atual = SOMBREAMENTO_PLANO;

    const char* títulos_janela[] = {
        "Demonstração em C23 - Flat Shading",
        "Demonstração em C23 - Gouraud Shading",
        "Demonstração em C23 - Phong Shading"
    };

    while (em_execução) {
        processar_eventos(&em_execução);

        uint64_t bloco_tempo_atual = SDL_GetTicks() / 5000;
        if (bloco_tempo_atual != bloco_tempo_anterior) {
            ModoSombreamento novo_modo;
            do {
                novo_modo = (ModoSombreamento)(rand() % 3);
            } while (novo_modo == modo_atual);

            modo_atual = novo_modo;
            SDL_SetWindowTitle(sistema_visual.janela, títulos_janela[modo_atual]);
            bloco_tempo_anterior = bloco_tempo_atual;
        }

        objeto.rotação.y += 0.005f;
        objeto.rotação.x += 0.002f;

        tela_limpar(&tela, 0xFF101015);
        renderizar_objeto(&tela, objeto, mat_projeção, direção_luz, cor_base_objeto, modo_atual);
        atualizar_janela_com_tela(&sistema_visual, &tela);
    }

    free(objeto.malha.triângulos);
    tela_destruir(&tela);
    destruir_janela(&sistema_visual);

    return 0;
}
