A biblioteca de gerenciamento foi escrita em assembly AMD 64 (LibGerenciaHeap.s). Para teste, é utilizado o arquivo main.c.

Para compilar, usar:
gcc -c LibGerenciaHeap.s -o LibGerenciaHeap.o
gcc main.c LibGerenciaHeap.o -o main -no-pie


