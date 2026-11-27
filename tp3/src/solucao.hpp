#ifndef SOLUCAO_HPP
#define SOLUCAO_HPP

#include <cstdint>
#include <vector>

struct Endereco {
    int64_t x;
    int64_t y;
};

struct Resultado {
    int64_t comprimento;  // C: menor comprimento de uma rota bitonica
    int64_t quantidade;   // Q: numero de rotas com comprimento exatamente C
};

// Distancia de Manhattan entre dois enderecos.
int64_t distancia(const Endereco& a, const Endereco& b);

// Recebe os enderecos JA ORDENADOS por x crescente.
Resultado resolveRotaBitonica(const std::vector<Endereco>& enderecos);

#endif