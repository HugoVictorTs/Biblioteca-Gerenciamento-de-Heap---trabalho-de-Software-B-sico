#include <stdio.h>
#include <stdlib.h>

void setup_brk();
void dismiss_brk();
void* memory_alloc(unsigned long int bytes, unsigned char strategy);
int memory_free(void *pointer);						

extern void *original_brk;	/* Você precisa ter a variável global que armazena o valor de brk como um extern aqui.
				No código de teste estou chamandando de original_brk, utilizem esse nome também. */

int main() { 

	printf("============================== ROTINAS DE TESTE ==============================\n");
	
	setup_brk();
	void *initial_brk = original_brk;
	void *f_pnt, *s_pnt, *t_pnt, *fo_pnt;

	f_pnt = memory_alloc(100, 0);
	printf("==>> ALOCANDO UM ESPAÇO DE 100 BYTES WORST FIT:\n");
	printf("\tLOCAL: %s\n", f_pnt-9 == initial_brk ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (f_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (f_pnt-8)) == 100 ? "CORRETO!" : "INCORRETO!");

	printf("==>> DESALOCANDO UM ESPAÇO DE 100 BYTES:\n");
	memory_free(f_pnt);
	printf("\tIND. DE USO: %s\n", *((char*) (f_pnt-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (f_pnt-8)) == 100 ? "CORRETO!" : "INCORRETO!");

	s_pnt = memory_alloc(50, 0);
	t_pnt = memory_alloc(100, 0);
	printf("==>> ALOCANDO UM ESPAÇO DE 50 BYTES WORST FIT:\n");
	printf("\tLOCAL: %s\n", s_pnt-9 == initial_brk ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (s_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (s_pnt-8)) == 50 ? "CORRETO!" : "INCORRETO!");
	printf("==>> ALOCANDO UM ESPAÇO DE 100 BYTES WORST FIT:\n");
	printf("\tLOCAL: %s\n", s_pnt+100 == t_pnt-9 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (t_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (t_pnt-8)) == 100 ? "CORRETO!" : "INCORRETO!");
	printf("==> VERIFICANDO A FRAGMENTAÇÃO DE MEMÓRIA:\n");
	printf("\tIND. DE USO: %s\n", *((char*) (s_pnt+50)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (s_pnt+51)) == 41 ? "CORRETO!" : "INCORRETO!");
	
	printf("==>> DESALOCANDO TUDO:\n");
	memory_free(s_pnt);
	memory_free(t_pnt);
	printf("\tIND. DE USO: %s\n", *((char*) (s_pnt-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (s_pnt-8)) == 50 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (t_pnt-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (t_pnt-8)) == 100 ? "CORRETO!" : "INCORRETO!");
	
	printf("==>> ALOCANDO UM ESPAÇO DE 40 BYTES BEST FIT:\n");
	fo_pnt = memory_alloc(40, 1);
	printf("\tLOCAL: %s\n", s_pnt+59 == fo_pnt ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (fo_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (fo_pnt-8)) == 41 ? "CORRETO!" : "INCORRETO!");

	printf("==>> DESALOCANDO UM ESPAÇO DE 40 BYTES:\n");
	memory_free(fo_pnt);
	printf("\tIND. DE USO: %s\n", *((char*) (fo_pnt-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (fo_pnt-8)) == 41 ? "CORRETO!" : "INCORRETO!");

	printf("==>> DESALOCANDO A PILHA (ILEGAL):\n");
	unsigned long long stack_var = 0;
	unsigned int alloc_return = memory_free((void*) &stack_var);
	if (!alloc_return) printf("\tO RETORNO DA LIBERAÇÃO FOI NULL!\n");
	else printf("\tO RETORNO DA LIBERAÇÃO NÃO FOI NULL!\n");

	printf("============================== ROTINAS DE TESTE 2 ==============================\n");

	/* Reinicia a heap para não depender dos testes anteriores */
	dismiss_brk();
	setup_brk();
	initial_brk = original_brk;

	void *p1, *p2, *p3, *g1, *g2, *g3;
	void *w1_pnt, *b1_pnt, *w2_pnt, *b2_pnt;

	/* Monta a heap: [120] [10] [200] [10] [80] [10]
	   Os blocos de 10 bytes ficam ocupados e separam os blocos livres. */
	p1 = memory_alloc(120, 0);
	g1 = memory_alloc(10, 0);
	p2 = memory_alloc(200, 0);
	g2 = memory_alloc(10, 0);
	p3 = memory_alloc(80, 0);
	g3 = memory_alloc(10, 0);

	printf("==>> PREPARANDO BLOCOS LIVRES DE 120, 200 E 80 BYTES:\n");
	memory_free(p1);
	memory_free(p2);
	memory_free(p3);
	printf("\tLOCAL: %s\n", p1-9 == initial_brk && g1-9 == p1+120 && p2-9 == g1+10 &&
		g2-9 == p2+200 && p3-9 == g2+10 && g3-9 == p3+80 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (p1-9)) == 0 && *((char*) (p2-9)) == 0 &&
		*((char*) (p3-9)) == 0 ? "CORRETO!" : "INCORRETO!");

	/* Livres: 120, 200, 80 -> worst fit escolhe o de 200 */
	printf("==>> ALOCANDO UM ESPAÇO DE 50 BYTES WORST FIT:\n");
	w1_pnt = memory_alloc(50, 0);
	printf("\tLOCAL: %s\n", w1_pnt == p2 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (w1_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (w1_pnt-8)) == 50 ? "CORRETO!" : "INCORRETO!");
	printf("\tSOBRA - IND. DE USO: %s\n", *((char*) (w1_pnt+50)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tSOBRA - TAMANHO: %s\n", *((long long*) (w1_pnt+51)) == 141 ? "CORRETO!" : "INCORRETO!");

	/* Livres: 120, 141, 80 -> best fit escolhe o de 80 (sobra de 5 não comporta cabeçalho) */
	printf("==>> ALOCANDO UM ESPAÇO DE 75 BYTES BEST FIT:\n");
	b1_pnt = memory_alloc(75, 1);
	printf("\tLOCAL: %s\n", b1_pnt == p3 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (b1_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (b1_pnt-8)) == 80 ? "CORRETO!" : "INCORRETO!");

	/* Livres: 120, 141 -> worst fit escolhe o de 141 */
	printf("==>> ALOCANDO UM ESPAÇO DE 60 BYTES WORST FIT:\n");
	w2_pnt = memory_alloc(60, 0);
	printf("\tLOCAL: %s\n", w2_pnt == w1_pnt+59 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (w2_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (w2_pnt-8)) == 60 ? "CORRETO!" : "INCORRETO!");
	printf("\tSOBRA - IND. DE USO: %s\n", *((char*) (w2_pnt+60)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tSOBRA - TAMANHO: %s\n", *((long long*) (w2_pnt+61)) == 72 ? "CORRETO!" : "INCORRETO!");

	/* Livres: 120, 72 -> best fit escolhe o de 72 */
	printf("==>> ALOCANDO UM ESPAÇO DE 40 BYTES BEST FIT:\n");
	b2_pnt = memory_alloc(40, 1);
	printf("\tLOCAL: %s\n", b2_pnt == w2_pnt+69 ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (b2_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (b2_pnt-8)) == 40 ? "CORRETO!" : "INCORRETO!");
	printf("\tSOBRA - IND. DE USO: %s\n", *((char*) (b2_pnt+40)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tSOBRA - TAMANHO: %s\n", *((long long*) (b2_pnt+41)) == 23 ? "CORRETO!" : "INCORRETO!");

	printf("==>> VERIFICANDO O BLOCO DE 120 BYTES (NÃO DEVE TER SIDO USADO):\n");
	printf("\tIND. DE USO: %s\n", *((char*) (p1-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (p1-8)) == 120 ? "CORRETO!" : "INCORRETO!");


	printf("============================== ROTINAS DE TESTE 3 ==============================\n");

	dismiss_brk();
	setup_brk();
	initial_brk = original_brk;

	void *d_pnt, *guard_pnt, *r_pnt;
	int intacto;

	d_pnt = memory_alloc(64, 0);
	guard_pnt = memory_alloc(10, 0);	// impede que o bloco testado seja o último da heap

	for (int i = 0; i < 64; i++) ((char *) d_pnt)[i] = 10;
	for (int i = 0; i < 10; i++) ((char*) guard_pnt)[i] = 20;

	printf("==>> DESALOCANDO UM BLOCO DE 64 BYTES PREENCHIDO:\n");
	memory_free(d_pnt);
	printf("\tIND. DE USO: %s\n", *((char*) (d_pnt-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (d_pnt-8)) == 64 ? "CORRETO!" : "INCORRETO!");

	printf("==>> LENDO O BLOCO DESALOCADO:\n");
	intacto = 1;
	for (int i = 0; i < 64; i++)
		if (((char*) d_pnt)[i] != 10) intacto = 0;
	printf("\tCONTEÚDO PRESERVADO: %s\n", intacto ? "CORRETO!" : "INCORRETO!");

	printf("==>> ESCREVENDO NO BLOCO DESALOCADO:\n");
	for (int i = 0; i < 64; i++) ((char*) d_pnt)[i] = 30;
	intacto = 1;
	for (int i = 0; i < 64; i++)
		if (((char*) d_pnt)[i] != 30) intacto = 0;
	printf("\tESCRITA REALIZADA: %s\n", intacto ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (d_pnt-9)) == 0 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (d_pnt-8)) == 64 ? "CORRETO!" : "INCORRETO!");

	printf("==>> VERIFICANDO O BLOCO VIZINHO:\n");
	intacto = 1;
	for (int i = 0; i < 10; i++)
		if (((char*) guard_pnt)[i] != 20) intacto = 0;
	printf("\tIND. DE USO: %s\n", *((char*) (guard_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (guard_pnt-8)) == 10 ? "CORRETO!" : "INCORRETO!");
	printf("\tCONTEÚDO PRESERVADO: %s\n", intacto ? "CORRETO!" : "INCORRETO!");

	printf("==>> REALOCANDO O BLOCO DESALOCADO (64 BYTES BEST FIT):\n");
	r_pnt = memory_alloc(64, 1);
	printf("\tLOCAL: %s\n", r_pnt == d_pnt ? "CORRETO!" : "INCORRETO!");
	printf("\tIND. DE USO: %s\n", *((char*) (r_pnt-9)) == 1 ? "CORRETO!" : "INCORRETO!");
	printf("\tTAMANHO: %s\n", *((long long*) (r_pnt-8)) == 64 ? "CORRETO!" : "INCORRETO!");
	intacto = 1;
	for (int i = 0; i < 64; i++)
		if (((char*) r_pnt)[i] != 30) intacto = 0;
	printf("\tCONTEÚDO ANTIGO AINDA PRESENTE: %s\n", intacto ? "CORRETO!" : "INCORRETO!");

	dismiss_brk();

	return 0;
}
