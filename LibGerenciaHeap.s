# Biblioteca para gerenciamento de memória dinâmica (Heap)
.section .data
.global original_brk
original_brk: .quad 0 # Guarda o valor inicial de brk 
current_brk: .quad 0 # Guarda o valor atual de brk
.section .text
.global setup_brk
.global dismiss_brk
.global memory_alloc
.global memory_free

# Obtem o endereco de brk
# via syscall e inicializa original_brk e current_brk
# void setup_brk();
setup_brk:
pushq %rbp
movq %rsp, %rbp
movq $12, %rax
subq %rdi, %rdi
syscall
movq %rax, original_brk # Inicializa original_brk
movq %rax, current_brk # Inicializa current_brk
_fini_sb:
popq %rbp
ret

# Restaura o endereco de brk
# void dismiss_brk();
dismiss_brk:
pushq %rbp
movq %rsp, %rbp
movq original_brk, %r9
movq %r9, current_brk
popq %rbp
ret

# 1 - Procura bloco livre com tamanho igual ou superior a bytes
# 2 - se strategy == 0 (worst fit), ocupa o primeiro bloco livre que encontrar
#     se startegy == 1 (best fit), cria um subregistro apenas se restar espaco
#     para um novo registro de pelo menos 1 byte de dado (10 bytes no total).
# 3 - se nao encontrar, abre espaco para um novo bloco
# 4 - Se nao encontrar, cria um novo registro
# 5 - Retorna o endereco correspondente
# void* memory_alloc(unsigned long int bytes, unsigned char strategy);
memory_alloc:
pushq %rbp
movq %rsp, %rbp
movq current_brk, %r9
movq original_brk, %r10
movq %r10, %rcx # Inicia iterador com original_brk
movq %rdi, %r12
addq $9, %r12 # r12 possui o tamanho total da requisicao
movq %r12, %r13
addq $10, %r13 # r13 possui o tamanho para criar subregistro
movq $0, %r14 # Indica que nao foram encontrados blocos disponiveis ainda
cmpq %r9, %r10
je _create_block # Se nao tem frame, cria novo bloco
cmpq $1, %rsi
je _iterate_best_fit

_iterate_worst_fit:
cmpq %r9, %rcx # Chegou no final?
jl __continue_wf
cmpq $0, %r14 # Encontrou um bloco disponivel?
je _create_block
jmp _block_allocate
__continue_wf:
cmpb $1, (%rcx) # Bloco atual esta ocupado?
je __increment_wf
movq %rcx, %rdx
incq %rdx
movq (%rdx), %r11
cmpq %rdi, %r11 # Bloco atual comporta a requisicao?
jl __increment_wf # Se nao comporta, passa para prox. frame
cmpq $0, %r14 # Eh o primeiro bloco disponivel encontrado?
jne __verify_bigger
movq %rcx, %r14
jmp __increment_wf
__verify_bigger:
movq %r14, %r15
incq %r15
cmpq (%r15), %r11 # Bloco atual eh o maior ate agora?
jle __increment_wf
movq %rcx, %r14 # Atualiza r14
__increment_wf:
incq %rcx
movq (%rcx), %r11
addq $8, %rcx
addq %r11, %rcx # Vai para proximo frame
jmp _iterate_worst_fit

_iterate_best_fit:
cmpq %r9, %rcx # Chegou no final?
jl __continue_bf
cmpq $0, %r14 # Encontrou um bloco disponivel?
je _create_block
jmp _block_allocate 
__continue_bf:
cmpb $1, (%rcx) # Bloco atual esta ocupado?
je __increment_bf
movq %rcx, %rdx
incq %rdx
movq (%rdx), %r11
cmpq %rdi, %r11 # Bloco atual comporta a requisicao?
jl __increment_bf # Se nao comporta, passa para prox. frame
cmpq $0, %r14 # Eh o primeiro bloco disponivel encontrado?
jne __verify_lower
movq %rcx, %r14
jmp __increment_bf
__verify_lower:
movq %r14, %r15 # Mantem o r14 inalterado
incq %r15
cmpq (%r15), %r11 # Bloco atual eh o menor ate agora?
jge __increment_bf
movq %rcx, %r14 # Atualiza r14
__increment_bf:
incq %rcx
movq (%rcx), %r11
addq $8, %rcx
addq %r11, %rcx
jmp _iterate_best_fit

_block_allocate: # Altera o bit de ocupacao para 1
movq %r14, %rdx
incq %rdx
movq (%rdx), %r11
cmpq %r13, %r11 # Eh possivel criar subregistro?
movq %r14, %rcx # Passa o endereco do frame
jge _create_frame
movb $1, (%rcx)
movq %rcx, %r14
addq $9, %r14
movq %r14, %rax # Retorna o endereco alocado
jmp _fini
_create_block:
movq $12, %rax
movq %r9, %r14 # Salva o endereco atual
addq %r12, %r9
pushq %rdi # Salva o argumento na pilha
movq %r9, %rdi
syscall # Aumenta o brk para current_brk + requisicao total
movq %r9, current_brk 
popq %rdi # Restaura o argumento
movb $1, (%r14) # Escreve bit de ocupacao no novo bloco
incq %r14
movq %rdi, (%r14) # Escreve tamanho do bloco no novo bloco
addq $8, %r14
movq %r14, %rax # Retorna o endereco do novo bloco
jmp _fini
_create_frame:
movq %rcx, %r14
movb $1, (%r14)
incq %r14
movq %rdi, (%r14)
addq $8, %r14
addq %rdi, %r14 # Chega no subframe criado
movb $0, (%r14)
incq %r14
movq %rdi, %r15
subq %r15, %r11 # r15 tem o tamanho do subframe
subq $9, %r11 # Subtrai do tamanho os bytes informativos
movq %r11, (%r14)
addq $9, %rcx
movq %rcx, %rax # Retorna o endereco do bloco utilizavel
jmp _fini
_fini:
popq %rbp
ret

# Marca um bloco ocupado como livre:
# int memory_free(void *pointer); 
memory_free:
pushq %rbp
movq %rsp, %rbp
_verify_addr: # Verifica se pointer eh da heap
cmpq current_brk, %rdi
jge _ret0
cmpq original_brk, %rdi
jl _ret0
_free: # Altera bit de ocupacao
movq %rdi, %r10
subq $9, %r10
movq %r10, %r12 # r12 aponta para o inicio do bloco -- %r12 não deveria ser preservado?
movb $0, (%r10)
_ret1:
movq $1, %rax # Retorna 1 (sucesso)
jmp _fini_mf
_ret0:
movq $0, %rax # Retorna 0 (endereco invalido)
_fini_mf:
popq %rbp
ret

.section .note.GNU-stack,"",@progbits
