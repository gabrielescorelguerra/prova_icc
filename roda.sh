#!/bin/bash
# Compila e coleta FLOPS_DP e L2CACHE com LIKWID para cada teste*.dat
METRICAS="FLOPS_DP L2CACHE"
CPU=3

rm -f likwid.log
make clean
make || exit 1

for f in teste*.dat
do
    for m in ${METRICAS}
    do
        TEMP="temp.txt"
        TEMPOS="tempos.log"

        # stdout do programa (TEMPO_*) -> tempos.log ; relatorio LIKWID (CSV) -> temp.txt
        likwid-perfctr -O -C ${CPU} -g ${m} -o "${TEMP}" -m ./labSisLin < "${f}" > "${TEMPOS}"

        printf "\n%s | %s\n" "${f}" "${m}" >> likwid.log
        grep "TEMPO_" "${TEMPOS}" >> likwid.log
        cat "${TEMP}" >> likwid.log
    done
done

rm -f temp.txt tempos.log
