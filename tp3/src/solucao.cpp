#include "solucao.hpp"

int64_t distancia(const Endereco& a, const Endereco& b) {
    int64_t dx = a.x > b.x ? a.x - b.x : b.x - a.x;
    int64_t dy = a.y > b.y ? a.y - b.y : b.y - a.y;
    return dx + dy;
}

// Os enderecos chegam ordenados por x: 0 e o mais a oeste, n-1 o mais a leste.
Resultado resolveRotaBitonica(const std::vector<Endereco>& e) {
    const int n = static_cast<int>(e.size());
 
    // N = 2: ida e volta usam a mesma aresta, há uma unica sequência.
    if (n == 2) {
        return {2 * distancia(e[0], e[1]), 1};
    }
 
    std::vector<std::vector<int64_t>> dp(n, std::vector<int64_t>(n, 0));
    std::vector<std::vector<int64_t>> cnt(n, std::vector<int64_t>(n, 0));
 
    // Base: o endereco 1 entra em um dos caminhos (sem rótulo, uma forma so).
    dp[1][0] = distancia(e[0], e[1]);
    cnt[1][0] = 1;
 
    // Só é preciso preencher ate i = n-2; o endereco n-1 é tratado no fechamento.
    for (int i = 2; i <= n - 2; i++) {
        // Caso 1 (j < i-1): i-1 não e fim de caminho, entao esta logo antes
        // de i no mesmo caminho. Transição unica, sem minimo.
        const int64_t passo = distancia(e[i - 1], e[i]);
        for (int j = 0; j < i - 1; j++) {
            dp[i][j] = dp[i - 1][j] + passo;
            cnt[i][j] = cnt[i - 1][j];
        }
 
        // Caso 2 (j = i-1): o caminho que chega em i veio de algum k < i-1.
        // Minimo sobre k, somando as contagens dos k que empatam.
        int64_t melhor = dp[i - 1][0] + distancia(e[0], e[i]);
        int64_t formas = cnt[i - 1][0];
        for (int k = 1; k < i - 1; k++) {
            const int64_t v = dp[i - 1][k] + distancia(e[k], e[i]);
            if (v < melhor) {
                melhor = v;
                formas = cnt[i - 1][k];
            } else if (v == melhor) {
                formas += cnt[i - 1][k];
            }
        }
        dp[i][i - 1] = melhor;
        cnt[i][i - 1] = formas;
    }
 
    // Fechamento: os dois caminhos terminam em n-1. Partindo de dp[n-2][k],
    // um caminho vai de n-2 a n-1 e o outro de k a n-1. Usar dp[n-1][*]
    // contaria cada ciclo duas vezes.
    const int u = n - 2;
    const int ultimo = n - 1;
    const int64_t fechaU = distancia(e[u], e[ultimo]);
 
    int64_t melhor = dp[u][0] + fechaU + distancia(e[0], e[ultimo]);
    int64_t formas = cnt[u][0];
    for (int k = 1; k < u; k++) {
        const int64_t v = dp[u][k] + fechaU + distancia(e[k], e[ultimo]);
        if (v < melhor) {
            melhor = v;
            formas = cnt[u][k];
        } else if (v == melhor) {
            formas += cnt[u][k];
        }
    }
 
    // Cada ciclo é percorrido nos dois sentidos: duas sequencias distintas.
    return {melhor, 2 * formas};
}