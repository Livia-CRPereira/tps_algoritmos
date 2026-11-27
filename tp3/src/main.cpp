#include <algorithm>
#include <iostream>
#include <vector>

#include "solucao.hpp"

int main() {
    int n;
    if (!(std::cin >> n)) return 0;

    std::vector<Endereco> enderecos(n);
    for (int i = 0; i < n; i++) {
        std::cin >> enderecos[i].x >> enderecos[i].y;
    }

    // Os x sao distintos, entao a ordem oeste -> leste e unica.
    std::sort(enderecos.begin(), enderecos.end(),
              [](const Endereco& a, const Endereco& b) { return a.x < b.x; });

    Resultado r = resolveRotaBitonica(enderecos);
    std::cout << r.comprimento << ' ' << r.quantidade << '\n';

    return 0;
}