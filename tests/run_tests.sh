#!/bin/bash
#
# Script de experimentação automatizada para:
#   - dijkstra
#   - radix_sssp
#
# Gera grafos, executa os algoritmos e consolida os tempos.
#
# Uso: 
#   chmod +x run_tests.sh
#   ./run_tests.sh
#

# -----------------------------------------
# CONFIGURAÇÕES DO EXPERIMENTO
# -----------------------------------------

OUTDIR="results"
GRAPHDIR="$OUTDIR/graphs"
LOGDIR="$OUTDIR/logs"
CSVFILE="$OUTDIR/results.csv"

mkdir -p "$OUTDIR" "$GRAPHDIR" "$LOGDIR"

# Conjuntos de tamanhos (exemplo baseado no PDF)
VERTICES=(1000 3000 5000)
DENSITIES=(0.005 0.01)

REPEAT=3               # repetir cada teste para média
MAXW=1000              # peso máximo
SOURCE=0               # vértice fonte padrão

DIJK="./dijkstra"
RADIX="./radix_sssp"
GEN="./gen_graphs.py"

# -----------------------------------------
# VERIFICAÇÃO DOS BINÁRIOS
# -----------------------------------------

if [[ ! -x "$DIJK" ]]; then
    echo "Erro: binário 'dijkstra' não encontrado."
    exit 1
fi

if [[ ! -x "$RADIX" ]]; then
    echo "Erro: binário 'radix_sssp' não encontrado."
    exit 1
fi

if [[ ! -f "$GEN" ]]; then
    echo "Erro: gerador '$GEN' não encontrado."
    exit 1
fi

# -----------------------------------------
# CSV HEADER
# -----------------------------------------

echo "n,m,density,alg,time_s,run_id" > "$CSVFILE"

# -----------------------------------------
# LOOP PRINCIPAL DE EXPERIMENTOS
# -----------------------------------------

for n in "${VERTICES[@]}"; do
    for density in "${DENSITIES[@]}"; do

        # gera o arquivo de grafo
        graph_file="$GRAPHDIR/g_${n}_${density}.txt"

        echo "Gerando grafo: n=$n density=$density ..."
        python3 "$GEN" \
            --n "$n" \
            --density "$density" \
            --maxw "$MAXW" \
            --out "$graph_file" \
            --directed \
            --simple \
            --seed 123

        # extrai número real de arestas
        m=$(head -n 1 "$graph_file" | awk '{print $2}')

        # repetir os testes REPEAT vezes
        for run in $(seq 1 $REPEAT); do

            echo "Rodando Dijkstra (run $run) ..."
            log_dijk="$LOGDIR/dijkstra_${n}_${density}_$run.log"
            time_dijk=$(
                { /usr/bin/time -f "%e" $DIJK "$graph_file" $SOURCE > "$log_dijk"; } \
                2>&1
            )

            echo "$n,$m,$density,dijkstra,$time_dijk,$run" >> "$CSVFILE"

            echo "Rodando RadixSSSP (run $run) ..."
            log_radix="$LOGDIR/radix_${n}_${density}_$run.log"
            time_radix=$(
                { /usr/bin/time -f "%e" $RADIX "$graph_file" $SOURCE > "$log_radix"; } \
                2>&1
            )

            echo "$n,$m,$density,radix,$time_radix,$run" >> "$CSVFILE"

        done
    done
done

echo ""
echo "===== EXPERIMENTOS FINALIZADOS ====="
echo "Resultados disponíveis em:"
echo "  -> $CSVFILE"
echo "Logs em:"
echo "  -> $LOGDIR/"
