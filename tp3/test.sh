#!/bin/sh

set -u

if [ "$#" -lt 1 ] || [ "$#" -gt 2 ]; then
    echo "Uso: $0 CAMINHO_DO_EXECUTAVEL [ULTIMO_CASO]" >&2
    exit 2
fi

executavel=$1

if [ ! -x "$executavel" ]; then
    echo "Erro: '$executavel' não existe ou não possui permissão de execução." >&2
    exit 2
fi

diretorio=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
entradas=$diretorio/testes/entradas
saidas=$diretorio/testes/saidas

total=0
for entrada in "$entradas"/caso*.in; do
    total=$((total + 1))
done

if [ "$total" -eq 0 ]; then
    echo "Erro: nenhum caso em $entradas." >&2
    exit 2
fi

ultimo=${2:-$total}

case $ultimo in
    ''|*[!0-9]*)
        echo "Erro: ULTIMO_CASO deve ser um inteiro entre 1 e $total." >&2
        exit 2
        ;;
esac

if [ "$ultimo" -lt 1 ] || [ "$ultimo" -gt "$total" ]; then
    echo "Erro: ULTIMO_CASO deve ser um inteiro entre 1 e $total." >&2
    exit 2
fi

atual=$(mktemp "${TMPDIR:-/tmp}/tp03-saida.XXXXXX") || exit 2
erros=$(mktemp "${TMPDIR:-/tmp}/tp03-erros.XXXXXX") || {
    rm -f "$atual"
    exit 2
}
trap 'rm -f "$atual" "$erros"' EXIT HUP INT TERM

passaram=0
indice=0
status=0

for entrada in "$entradas"/caso*.in; do
    indice=$((indice + 1))
    if [ "$indice" -gt "$ultimo" ]; then
        break
    fi

    caso=$(basename -- "$entrada" .in)
    esperada=$saidas/$caso.out

    if "$executavel" < "$entrada" > "$atual" 2> "$erros"; then
        if diff -u "$esperada" "$atual" > /dev/null; then
            passaram=$((passaram + 1))
            printf '%s: OK\n' "$caso"
            continue
        fi
    fi

    status=1
    printf '%s: resposta incorreta\n' "$caso"
    diff -u "$esperada" "$atual" || true
    if [ -s "$erros" ]; then
        echo "mensagens de erro:"
        sed 's/^/    /' "$erros"
    fi
done

printf '\n%d/%d casos passaram.\n' "$passaram" "$ultimo"
exit "$status"
