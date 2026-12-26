
static DefiniçãoNível obter_definição_nível_5(void) {
    return (DefiniçãoNível){
        .posição_inicial  = { 0.0f, 1.5f, 0.0f },
        .posição_objetivo = { 0.0f, 10.5f, 44.5f },
        .cor_céu          = 0x1B263BFF,
        .total_plataformas = 16,
        .plataformas = {
            // Início e ponte de gelo sob fogo cruzado
            { .posição = { 0.0f, -0.5f, 0.0f }, .tamanho = { 3.0f, 0.5f, 3.0f }, .cor = 0x415A77FF },
            { .tipo = PLATAFORMA_GELO, .posição = { 0.0f, -0.5f, 8.5f }, .tamanho = { 2.2f, 0.5f, 4.5f }, .cor = 0x90E0EFFF },

            // Praça central com ponto de controlo e ventoinha
            { .posição = { 0.0f, 0.5f, 18.0f }, .tamanho = { 3.6f, 0.5f, 3.6f }, .cor = 0x415A77FF },

            // Ala Esquerda (Chave 1 - Dourada)
            { .tipo = PLATAFORMA_FRÁGIL, .posição = { -6.5f, 2.0f, 18.0f }, .posição_base = { -6.5f, 2.0f, 18.0f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0xBC6C25FF },
            { .posição = { -11.5f, 3.2f, 18.0f }, .tamanho = { 2.2f, 0.5f, 2.2f }, .cor = 0x2A9D8FFF },

            // Ala Direita (Chave 2 - Ciano)
            { .tipo = PLATAFORMA_CÍCLICA, .posição = { 6.5f, 2.0f, 18.0f }, .posição_base = { 6.5f, 2.0f, 18.0f }, .tamanho = { 1.7f, 0.4f, 1.7f }, .cor = 0x9B5DE5FF, .duração_visível = 2.2f, .duração_oculta = 1.4f, .desfasamento_ciclo = 0.0f },
            { .posição = { 11.5f, 3.2f, 18.0f }, .tamanho = { 2.2f, 0.5f, 2.2f }, .cor = 0xE76F51FF },

            // Torre central alcançada pela ventoinha da praça
            { .posição = { 0.0f, 6.2f, 23.5f }, .tamanho = { 2.4f, 0.5f, 2.0f }, .cor = 0x415A77FF },

            // Ponte temporizada por interruptor
            { .tipo = PLATAFORMA_INTERRUPTOR, .canal_interruptor = 1, .destruída = true, .posição = { 0.0f, 6.8f, 28.5f }, .posição_base = { 0.0f, 6.8f, 28.5f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0x00F5D4FF },
            { .tipo = PLATAFORMA_INTERRUPTOR, .canal_interruptor = 1, .destruída = true, .posição = { 0.0f, 7.4f, 33.0f }, .posição_base = { 0.0f, 7.4f, 33.0f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0x00F5D4FF },

            // Fortaleza final com duas fechaduras sequenciais e espaço amplo
            { .posição = { 0.0f, 8.0f, 41.0f }, .tamanho = { 3.6f, 0.5f, 5.5f }, .cor = 0x1D3557FF },
            { .tipo = PLATAFORMA_FECHADURA, .canal_fechadura = 1, .posição = { 0.0f, 10.0f, 37.8f }, .tamanho = { 3.4f, 1.5f, 0.35f }, .cor = 0xFFD166FF },
            { .tipo = PLATAFORMA_FECHADURA, .canal_fechadura = 2, .posição = { 0.0f, 10.0f, 40.4f }, .tamanho = { 3.4f, 1.5f, 0.35f }, .cor = 0x00F5D4FF },

            // Torres laterais dos canhões na ponte de gelo
            { .posição = { -4.5f, 0.0f, 6.5f }, .tamanho = { 0.8f, 0.8f, 0.8f }, .cor = 0x2B2D42FF },
            { .posição = {  4.5f, 0.0f, 10.5f }, .tamanho = { 0.8f, 0.8f, 0.8f }, .cor = 0x2B2D42FF },

            // Trampolim de retorno rápido na ala direita
            { .tipo = PLATAFORMA_ELÁSTICA, .posição = { 11.5f, 3.85f, 19.3f }, .tamanho = { 0.7f, 0.25f, 0.7f }, .cor = 0x06D6A0FF }
        },
        .total_chaves = 2,
        .chaves = {
            { .posição_base = { -11.5f, 4.5f, 18.0f }, .canal_fechadura = 1, .cor = 0xFFD166FF },
            { .posição_base = {  11.5f, 4.5f, 17.2f }, .canal_fechadura = 2, .cor = 0x00F5D4FF }
        },
        .total_colecionáveis = 6,
        .colecionáveis = {
            { .posição_base = { 0.0f, 0.8f, 8.5f }, .valor_pontos = 200, .fase_flutuação = 0.0f },
            { .posição_base = { -11.5f, 5.6f, 18.0f }, .valor_pontos = 300, .fase_flutuação = 1.0f },
            { .posição_base = { 11.5f, 5.6f, 17.2f }, .valor_pontos = 300, .fase_flutuação = 2.0f },
            { .posição_base = { 0.0f, 8.1f, 28.5f }, .valor_pontos = 250, .fase_flutuação = 3.0f },
            { .posição_base = { 0.0f, 9.2f, 39.1f }, .valor_pontos = 350, .fase_flutuação = 4.0f },
            { .posição_base = { 0.0f, 9.2f, 42.6f }, .valor_pontos = 500, .fase_flutuação = 5.0f }
        },
        .total_inimigos = 2,
        .inimigos = {
            { .ponto_inicial = { -2.8f, 1.45f, 16.2f }, .ponto_final = { 2.8f, 1.45f, 16.2f }, .tamanho = { 0.45f, 0.45f, 0.45f }, .velocidade = 1.6f, .direção = 1 },
            { .ponto_inicial = { -2.6f, 8.95f, 42.4f }, .ponto_final = { 2.6f, 8.95f, 42.4f }, .tamanho = { 0.48f, 0.48f, 0.48f }, .velocidade = 1.8f, .direção = -1 }
        },
        .total_ventoinhas = 1,
        .ventoinhas = {
            { .posição = { 0.0f, 1.25f, 19.6f }, .tamanho_base = { 1.4f, 0.25f, 1.4f }, .altura_corrente = 6.2f, .força_ascendente = 46.0f }
        },
        .total_interruptores = 1,
        .interruptores = {
            { .posição = { 0.0f, 6.85f, 23.5f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 6.5f }
        },
        .total_pontos_controlo = 1,
        .pontos_controlo = {
            { .posição = { -2.4f, 1.12f, 19.8f }, .posição_renascimento = { -1.6f, 2.5f, 19.2f } }
        },
        .total_canhões = 2,
        .canhões = {
            {
                .posição = { -4.5f, 1.25f, 6.5f },
                .direção_disparo = { 1.0f, 0.0f, 0.0f },
                .intervalo_disparo = 2.4f,
                .desfasamento_inicial = 0.0f,
                .velocidade_projétil = 6.5f,
                .duração_projétil = 1.6f
            },
            {
                .posição = { 4.5f, 1.25f, 10.5f },
                .direção_disparo = { -1.0f, 0.0f, 0.0f },
                .intervalo_disparo = 2.4f,
                .desfasamento_inicial = 1.2f,
                .velocidade_projétil = 6.5f,
                .duração_projétil = 1.6f
            }
        }
    };
}

static DefiniçãoNível obter_definição_nível_5(void) {
    return (DefiniçãoNível){
        .posição_inicial  = { 0.0f, 2.0f, 0.0f },
        .posição_objetivo = { 0.0f, 16.5f, 41.2f },
        .cor_céu          = 0x2B2D42FF,
        .total_plataformas = 10,
        .plataformas = {
            { .posição = { 0.0f, -0.5f, 0.0f }, .tamanho = { 2.8f, 0.5f, 2.8f }, .cor = 0x3D5A80FF },
            { .posição = { 0.0f, 1.0f, 7.5f }, .tamanho = { 3.5f, 0.4f, 1.4f }, .velocidade_angular = { 0.0f, 1.5f, 0.0f }, .cor = 0xE76F51FF },
            { .tipo = PLATAFORMA_FRÁGIL, .posição = { 0.0f, 2.2f, 14.5f }, .posição_base = { 0.0f, 2.2f, 14.5f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0xBC6C25FF },
            { .tipo = PLATAFORMA_FRÁGIL, .posição = { 0.0f, 3.4f, 19.5f }, .posição_base = { 0.0f, 3.4f, 19.5f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0xBC6C25FF },
            { .posição = { 0.0f, 4.5f, 25.0f }, .tamanho = { 2.5f, 0.5f, 2.5f }, .cor = 0x3D5A80FF },
            { .posição = { -3.2f, 8.5f, 29.0f }, .tamanho = { 0.6f, 4.0f, 2.0f }, .cor = 0x2A9D8FFF },
            { .posição = {  3.2f, 10.5f, 29.0f }, .tamanho = { 0.6f, 4.0f, 2.0f }, .cor = 0x2A9D8FFF },
            { .tipo = PLATAFORMA_CÍCLICA, .posição = { 0.0f, 12.5f, 31.5f }, .posição_base = { 0.0f, 12.5f, 31.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0x9B5DE5FF, .duração_visível = 2.0f, .duração_oculta = 1.5f, .desfasamento_ciclo = 0.0f },
            { .posição = { 0.0f, 14.0f, 38.0f }, .tamanho = { 3.2f, 0.5f, 4.8f }, .cor = 0x1D3557FF },
            { .tipo = PLATAFORMA_FECHADURA, .canal_fechadura = 1, .posição = { 0.0f, 16.0f, 35.6f }, .tamanho = { 3.0f, 1.5f, 0.35f }, .cor = 0xFFD166FF }
        },
        .total_chaves = 1,
        .chaves = {
            { .posição_base = { 3.2f, 15.2f, 29.0f }, .canal_fechadura = 1, .cor = 0xFFD166FF }
        },
        .total_colecionáveis = 5,
        .colecionáveis = {
            { .posição_base = { 0.0f, 2.2f, 7.5f }, .valor_pontos = 200, .fase_flutuação = 0.0f },
            { .posição_base = { 0.0f, 3.5f, 14.5f }, .valor_pontos = 200, .fase_flutuação = 1.0f },
            { .posição_base = { 0.0f, 4.7f, 19.5f }, .valor_pontos = 200, .fase_flutuação = 2.0f },
            { .posição_base = { 0.0f, 9.5f, 25.0f }, .valor_pontos = 300, .fase_flutuação = 3.0f },
            { .posição_base = { 0.0f, 15.2f, 38.8f }, .valor_pontos = 400, .fase_flutuação = 4.0f }
        },
        .total_inimigos = 2,
        .inimigos = {
            { .ponto_inicial = { -2.0f, 5.45f, 25.0f }, .ponto_final = { 2.0f, 5.45f, 25.0f }, .tamanho = { 0.45f, 0.45f, 0.45f }, .velocidade = 1.4f, .direção = 1 },
            { .ponto_inicial = { -2.4f, 14.95f, 38.2f }, .ponto_final = { 2.4f, 14.95f, 38.2f }, .tamanho = { 0.45f, 0.45f, 0.45f }, .velocidade = 1.5f, .direção = -1 }
        },
        .total_ventoinhas = 1,
        .ventoinhas = {
            { .posição = { 0.0f, 5.25f, 25.0f }, .tamanho_base = { 1.3f, 0.25f, 1.3f }, .altura_corrente = 6.5f, .força_ascendente = 48.0f }
        },
        .total_interruptores = 0,
        .total_pontos_controlo = 1,
        .pontos_controlo = {
            { .posição = { -1.8f, 5.12f, 23.4f }, .posição_renascimento = { -1.2f, 6.5f, 24.5f } }
        },
        .total_canhões = 2,
        .canhões = {
            {
                .posição = { -2.0f, 5.55f, 26.8f },
                .direção_disparo = { 1.0f, 0.0f, 0.0f },
                .intervalo_disparo = 2.6f,
                .desfasamento_inicial = 0.0f,
                .velocidade_projétil = 6.0f,
                .duração_projétil = 1.2f
            },
            {
                .posição = { 2.0f, 5.55f, 23.2f },
                .direção_disparo = { -1.0f, 0.0f, 0.0f },
                .intervalo_disparo = 2.6f,
                .desfasamento_inicial = 1.3f,
                .velocidade_projétil = 6.0f,
                .duração_projétil = 1.2f
            }
        }
    };
}

static DefiniçãoNível obter_definição_nível_5(void) {
    return (DefiniçãoNível){
        .posição_inicial  = { 0.0f, 2.0f, 0.0f },
        .posição_objetivo = { 0.0f, 11.5f, 44.0f },
        .cor_céu          = 0xF4A261FF,
        .total_plataformas = 10,
        .plataformas = {
            { .posição = { 0.0f, -0.5f, 0.0f }, .tamanho = { 2.8f, 0.5f, 2.8f }, .cor = 0x264653FF },
            { .tipo = PLATAFORMA_GELO, .posição = { 0.0f, -0.5f, 8.0f }, .posição_base = { 0.0f, -0.5f, 8.0f }, .tamanho = { 2.2f, 0.5f, 4.2f }, .cor = 0xA8DADCFF },
            { .tipo = PLATAFORMA_CÍCLICA, .posição = { 0.0f, 0.8f, 16.0f }, .posição_base = { 0.0f, 0.8f, 16.0f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0x9B5DE5FF, .duração_visível = 2.2f, .duração_oculta = 1.6f, .desfasamento_ciclo = 0.0f },
            { .tipo = PLATAFORMA_CÍCLICA, .posição = { 0.0f, 2.0f, 21.5f }, .posição_base = { 0.0f, 2.0f, 21.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0x9B5DE5FF, .duração_visível = 2.2f, .duração_oculta = 1.6f, .desfasamento_ciclo = 1.9f },
            { .tipo = PLATAFORMA_INTERRUPTOR, .canal_interruptor = 1, .destruída = true, .posição = { 0.0f, 3.0f, 27.5f }, .posição_base = { 0.0f, 3.0f, 27.5f }, .tamanho = { 2.0f, 0.4f, 2.5f }, .cor = 0x00F5D4FF },
            { .posição = { -4.5f, 2.5f, 21.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0x2A9D8FFF },
            { .tipo = PLATAFORMA_FRÁGIL, .posição = { 0.0f, 4.2f, 33.5f }, .posição_base = { 0.0f, 4.2f, 33.5f }, .tamanho = { 1.7f, 0.4f, 1.7f }, .cor = 0xBC6C25FF },
            { .tipo = PLATAFORMA_ELÁSTICA, .posição = { 0.0f, 4.2f, 38.5f }, .posição_base = { 0.0f, 4.2f, 38.5f }, .tamanho = { 1.8f, 0.5f, 1.8f }, .cor = 0xF77F00FF },
            { .posição = { 0.0f, 9.0f, 44.0f }, .tamanho = { 3.0f, 0.5f, 3.0f }, .cor = 0x1D3557FF },
            { .posição = { 3.2f, 6.5f, 38.5f }, .tamanho = { 0.6f, 3.0f, 1.8f }, .cor = 0x264653FF }
        },
        .total_colecionáveis = 5,
        .colecionáveis = {
            { .posição_base = { 0.0f, 0.8f, 8.0f }, .valor_pontos = 150, .fase_flutuação = 0.0f },
            { .posição_base = { -4.5f, 3.8f, 21.5f }, .valor_pontos = 200, .fase_flutuação = 1.0f },
            { .posição_base = { 0.0f, 4.2f, 27.5f }, .valor_pontos = 200, .fase_flutuação = 2.0f },
            { .posição_base = { 0.0f, 7.5f, 38.5f }, .valor_pontos = 250, .fase_flutuação = 3.0f },
            { .posição_base = { 0.0f, 10.3f, 41.8f }, .valor_pontos = 300, .fase_flutuação = 4.0f }
        },
        .total_inimigos = 2,
        .inimigos = {
            { .ponto_inicial = { -1.8f, 0.45f, 8.0f }, .ponto_final = { 1.8f, 0.45f, 8.0f }, .tamanho = { 0.45f, 0.45f, 0.45f }, .velocidade = 1.3f, .direção = 1 },
            { .ponto_inicial = { -2.2f, 9.95f, 43.0f }, .ponto_final = { 2.2f, 9.95f, 43.0f }, .tamanho = { 0.45f, 0.45f, 0.45f }, .velocidade = 1.2f, .direção = -1 }
        },
        .total_ventoinhas = 0,
        .total_interruptores = 1,
        .interruptores = {
            { .posição = { -4.5f, 3.05f, 21.5f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 7.0f }
        },
        .total_pontos_controlo = 1,
        .pontos_controlo = {
            { .posição = { -5.6f, 3.02f, 22.6f }, .posição_renascimento = { -4.5f, 4.5f, 21.5f } }
        },
        .total_canhões = 1,
        .canhões = {
            {
                .posição = { 0.0f, 10.05f, 45.8f },
                .direção_disparo = { 0.0f, 0.0f, -1.0f },
                .intervalo_disparo = 2.0f,
                .desfasamento_inicial = 0.5f,
                .velocidade_projétil = 9.0f,
                .duração_projétil = 2.2f
            }
        },
    };
}

static void configurar_inimigos_nível_5(DefiniçãoNível* def) {
    def->total_inimigos = 3;
    def->inimigos[0] = (Inimigo){
        .tipo          = INIMIGO_SALTADOR,
        .ponto_inicial = { -2.2f, 0.45f, 2.0f },
        .ponto_final   = {  2.2f, 0.45f, 2.0f },
        .tamanho       = { 0.45f, 0.45f, 0.45f },
        .velocidade    = 0.9f,
        .altura_salto  = 1.8f,
        .direção       = 1
    };
    def->inimigos[1] = (Inimigo){
        .tipo          = INIMIGO_PERSEGUIDOR,
        .ponto_inicial = { 0.0f, 4.95f, 34.0f },
        .tamanho       = { 0.48f, 0.48f, 0.48f },
        .velocidade    = 3.4f,
        .raio_deteção  = 6.5f
    };
    def->inimigos[2] = (Inimigo){
        .tipo          = INIMIGO_ESPINHOS,
        .ponto_inicial = { -2.2f, 10.95f, 37.0f },
        .ponto_final   = {  2.2f, 10.95f, 37.0f },
        .tamanho       = { 0.46f, 0.46f, 0.46f },
        .velocidade    = 1.1f,
        .direção       = -1
    };
}

static DefiniçãoNível obter_definição_nível_5(void) {
    DefiniçãoNível def = (DefiniçãoNível){
        .posição_inicial  = { 0.0f, 2.0f, 0.0f },
        .posição_objetivo = { 0.0f, 13.0f, 40.0f },
        .cor_céu          = 0x8ECAE6FF,
        .total_plataformas = 14,
        .plataformas = {
            { .posição = { 0.0f, -0.5f, 0.0f }, .tamanho = { 3.0f, 0.5f, 3.0f }, .cor = 0x457B9DFF },
            { .posição = { 0.0f, 0.5f, 7.0f }, .posição_base = { 0.0f, 0.5f, 7.0f }, .amplitude = { 2.5f, 0.0f, 0.0f }, .frequência = 1.8f, .tamanho = { 2.0f, 0.5f, 2.0f }, .cor = 0x2A9D8FFF },
            { .tipo = PLATAFORMA_ELÁSTICA, .posição = { 3.5f, 1.8f, 13.0f }, .posição_base = { 3.5f, 1.8f, 13.0f }, .tamanho = { 2.0f, 0.5f, 2.0f }, .cor = 0xF77F00FF },
            { .posição = { -2.5f, 3.0f, 19.0f }, .posição_base = { -2.5f, 3.0f, 19.0f }, .amplitude = { 0.0f, 1.2f, 0.0f }, .frequência = 1.5f, .tamanho = { 2.0f, 0.5f, 2.0f }, .cor = 0x2A9D8FFF },
            { .tipo = PLATAFORMA_FRÁGIL, .posição = { -1.0f, 4.0f, 23.5f }, .posição_base = { -1.0f, 4.0f, 23.5f }, .tamanho = { 1.8f, 0.4f, 1.8f }, .cor = 0xBC6C25FF },
            { .tipo = PLATAFORMA_GELO, .posição = { 0.0f, 4.0f, 34.0f }, .posição_base = { 0.0f, 4.0f, 34.0f }, .tamanho = { 9.0f, 0.5f, 7.0f }, .cor = 0xA8DADCFF },
            { .posição = { -4.0f, 7.25f, 33.0f }, .tamanho = { 2.0f, 2.75f, 2.5f }, .cor = 0x457B9DFF },
            { .posição = {  4.0f, 7.25f, 33.0f }, .tamanho = { 2.0f, 2.75f, 2.5f }, .cor = 0x457B9DFF },
            { .posição = { 0.0f, 10.0f, 39.0f }, .tamanho = { 3.0f, 0.5f, 3.0f }, .cor = 0x1D3557FF },
            { .posição = { -6.5f, 0.8f, 3.0f }, .tamanho = { 2.0f, 0.4f, 4.0f }, .rotação = { -0.35f, 0.0f, 0.0f }, .cor = 0x457B9DFF },
            { .posição = { -6.5f, 2.2f, 11.0f }, .tamanho = { 3.5f, 0.4f, 1.4f }, .velocidade_angular = { 0.0f, 1.2f, 0.0f }, .cor = 0xE76F51FF },
            { .tipo = PLATAFORMA_CÍCLICA, .posição = { 6.5f, 0.0f, 3.0f }, .posição_base = { 6.5f, 0.0f, 3.0f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0x9B5DE5FF, .duração_visível = 2.6f, .duração_oculta = 2.0f, .desfasamento_ciclo = 0.0f },
            { .tipo = PLATAFORMA_CÍCLICA, .posição = { 6.5f, 1.0f, 8.0f }, .posição_base = { 6.5f, 1.0f, 8.0f }, .tamanho = { 1.6f, 0.4f, 1.6f }, .cor = 0x9B5DE5FF, .duração_visível = 2.6f, .duração_oculta = 2.0f, .desfasamento_ciclo = 2.3f },
            { .tipo = PLATAFORMA_INTERRUPTOR, .canal_interruptor = 1, .destruída = true, .posição = { -5.0f, 0.2f, -5.0f }, .posição_base = { -5.0f, 0.2f, -5.0f }, .tamanho = { 1.5f, 0.4f, 2.2f }, .cor = 0x00F5D4FF }
        },
        .total_colecionáveis = 8,
        .colecionáveis = {
            { .posição_base = {  0.0f, 1.3f,  2.2f }, .valor_pontos = 100, .fase_flutuação = 0.0f },
            { .posição_base = {  3.5f, 3.2f, 13.0f }, .valor_pontos = 100, .fase_flutuação = 1.0f },
            { .posição_base = { -1.0f, 5.2f, 23.5f }, .valor_pontos = 150, .fase_flutuação = 2.0f },
            { .posição_base = {  0.0f, 6.8f, 30.0f }, .valor_pontos = 200, .fase_flutuação = 3.0f },
            { .posição_base = { -6.5f, 1.5f,  1.2f }, .valor_pontos = 100, .fase_flutuação = 0.5f },
            { .posição_base = { -6.5f, 2.3f,  3.5f }, .valor_pontos = 100, .fase_flutuação = 1.5f },
            { .posição_base = { -6.5f, 3.1f,  5.8f }, .valor_pontos = 100, .fase_flutuação = 2.5f },
            { .posição_base = { -6.5f, 3.6f, 10.5f }, .valor_pontos = 300, .fase_flutuação = 3.5f }
        },
        .total_ventoinhas = 2,
        .ventoinhas = {
            { .posição = { 11.0f, 1.5f, 6.0f }, .tamanho_base = { 1.4f, 0.25f, 1.4f }, .altura_corrente = 8.5f, .força_ascendente = 46.0f },
            { .posição = { 6.0f, 4.25f, 44.0f }, .tamanho_base = { 1.6f, 0.25f, 1.6f }, .altura_corrente = 8.0f, .força_ascendente = 50.0f }
        },
        .total_interruptores = 1,
        .interruptores = {
            { .posição = { -2.2f, 0.15f, -1.0f }, .tamanho_base = { 0.85f, 0.15f, 0.85f }, .canal_alvo = 1, .duração_ativa = 6.5f }
        },
        .total_pontos_controlo = 1,
        .pontos_controlo = {
            { .posição = { -6.5f, 4.62f, 28.0f }, .posição_renascimento = { -5.0f, 6.0f, 28.0f } }
        },
        .total_canhões = 1,
        .canhões = {
            {
                .posição = { 8.0f, 5.05f, 33.5f },
                .direção_disparo = { 0.0f, 0.0f, -1.0f },
                .intervalo_disparo = 2.4f,
                .desfasamento_inicial = 1.0f,
                .velocidade_projétil = 7.5f,
                .duração_projétil = 2.4f
            }
        },
    };
    configurar_inimigos_nível_5(&def);
    return def;
}
