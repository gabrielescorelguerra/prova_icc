CC = gcc

# -O3 -march=native: otimizacao exigida no enunciado
# -DLIKWID_PERFMON : ativa os LIKWID_MARKER_* (sem isso viram macros vazias)
CFLAGS = -O3 -march=native -DLIKWID_PERFMON -I/home/soft/likwid/include
LFLAGS = -lm -L/home/soft/likwid/lib -llikwid

PROG = labSisLin

OBJS = linear.o utils.o

all: $(PROG)

# $@ é o alvo da regra
# $^ são as dependências (OBJS e prog.o)

$(PROG): $(OBJS) $(PROG).o
	$(CC) $(CFLAGS) -o $@ $^ $(LFLAGS)

$(PROG).o: $(PROG).c utils.h linear.h
	$(CC) $(CFLAGS) -c $<

linear.o: linear.c linear.h utils.h
utils.o: utils.c utils.h

clean:
	rm -f $(PROG) $(OBJS) $(PROG).o
