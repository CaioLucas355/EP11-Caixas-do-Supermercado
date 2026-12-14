#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

#define CHECKOUTS 3

//ideia: FUNÇÃO SEPARADA PARA DISTRIBUIR UM CLIENTE ENTRE AS FILAS
int fila_mais_curta(Queue **vet, int caixaFechado[]) {
   int maisCurto = -1;

   for (int i = 0; i < CHECKOUTS; i++) {

      if (caixaFechado[i] == 1) {
         continue;
      }

      if (maisCurto == -1 ||
         q_size(vet[i]) < q_size(vet[maisCurto])) {
         maisCurto = i;
      }
   }

   return maisCurto;
}
void redistribuicao_pos_fechamento(int caixa,Queue **vetCaixa,int caixaFechado[]) { //ideia: FAZER LOOP PECORRENDO A FILA E DISTRIBUINDO CADA ENTEGRANTE SEGUNDO A FUNÇÃO SEPARADA
   /*o caixa fecha  os clientes da sua fila, na ordem da fila 
   vão um a um para a fila mais curta dos caixas abertos*/
   int aux;

   while (q_size(vetCaixa[caixa]) > 0) {

      aux = q_dequeue(vetCaixa[caixa]);

      int destino = fila_mais_curta(vetCaixa, caixaFechado);

      q_enqueue(vetCaixa[destino], aux);
    }
}



void liberar_caixas(Queue **vetCaixa) {
    for (int i = 0; i < CHECKOUTS; i++) {
        q_free(vetCaixa[i]);
    }

    free(vetCaixa);
}


// TODO: read events.txt and handle the commands C, A and F. Use only the
// functions of queue.h to handle the queues.
int main(void)
{
   printf("Programa iniciado!\n");
      Queue **vetCaixa = malloc(CHECKOUTS * sizeof(Queue *));

   if (vetCaixa == NULL) {
      printf("Erro ao alocar memoria para os caixas.\n");
      return 1;
   }

   int caixaFechado[CHECKOUTS] = {0};

   for (int i = 0; i < CHECKOUTS; i++) {
      vetCaixa[i] = q_create();

      if (vetCaixa[i] == NULL) {
         printf("Erro ao criar fila do caixa %d.\n", i);

         for (int j = 0; j < i; j++) {
            q_free(vetCaixa[j]);
         }

         free(vetCaixa);
         return 1;
      }
   }

   FILE *file = fopen("events.txt", "r");

   if (file == NULL) {
        printf("Erro ao abrir events.txt\n");
        liberar_caixas(vetCaixa);
        return 1;
   }

   char evento;
   int senha, caixa;   

   while (fscanf(file, " %c", &evento) == 1) {

      switch (evento) {
         case 'A': 
            /*Processar atendimento 
            cada caixa aberto atende o primeiro cliente
            */
               for(int i = 0; i < 3; i++){

                  if (caixaFechado[i] == 1) {
                     continue;
                  }
                  senha = q_dequeue(vetCaixa[i]);
                  printf("Caixa %d atende %d\n", i, senha);
               }
               
               break;
         case 'C': 
               fscanf(file, "%d", &senha); 
               /*Processar chegada do cliente
               fila mais curta entre os caixas abertos
               caso de empate, vale o caixa de menor número
               */
               
               caixa = fila_mais_curta(vetCaixa, caixaFechado);

               if (caixa == -1) {
                  printf("Nenhum caixa disponivel.\n");
                  break;
               }

               q_enqueue(vetCaixa[caixa], senha);

               printf("Cliente %d -> caixa %d\n", senha, caixa);
               break;

            case 'F': 
               fscanf(file, "%d", &caixa); // Processar fechamento do caixa

               if (caixa < 0 || caixa >= CHECKOUTS) {
                  printf("Numero de caixa invalido: %d\n", caixa);
                  break;
               }
               if (caixaFechado[caixa] == 1) {
                  printf("Caixa %d ja esta fechado.\n", caixa);
                  break;
               }

               caixaFechado[caixa] = 1;
               printf("Caixa %d fechado\n", caixa);
               redistribuicao_pos_fechamento(caixa, vetCaixa, caixaFechado);  
               break;
      }
   }
   printf("Situação final\n");
   for (int i = 0; i < 3; i++) {
      printf("Caixa %d: ", i);

      if (caixaFechado[i] == 1) { // como cada numero do caixa corresponde ao indice
         printf("fechado\n");       // o indice que tiver o valor 1 é fechado, o valor 0 é aberto
         continue;
      }

      if (q_size(vetCaixa[i]) != 0) {
         q_print(vetCaixa[i]);      // chamo a função criada por mim para printar todas as senhas 
         printf("\n");
      } else {                   // se o caixa não está fechado e nao tem pessoa na fila ele só pode estar vazio
         printf("vazio\n");
      }
   }
   fclose(file);

   liberar_caixas(vetCaixa);

   return 0;
}