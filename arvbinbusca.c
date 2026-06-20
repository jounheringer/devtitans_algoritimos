#include <stdio.h>
#include <stdlib.h>

struct arv {
  int info;
  struct arv* esq;
  struct arv* dir;
};

typedef struct arv Arv;

int vazia(Arv* a)
{
  return a == NULL;
}

Arv* busca (Arv* r, int v)
{
  if (r == NULL) return NULL;
  else if (r->info > v) return busca(r->esq,v);
  else if (r->info < v) return busca(r->dir,v);
  else return r;
}

Arv* insere (Arv* a, int v)
{
  if (a==NULL) {
    a = (Arv*)malloc(sizeof(Arv));
    a->info = v;
    a->esq = a->dir = NULL;
  }
  else if (v < a->info)
    a->esq = insere(a->esq,v);
  else /* v < a->info */
    a->dir = insere(a->dir,v);
  return a;
}

Arv* libera (Arv* a){
  if (!vazia(a)){
    libera(a->esq); /* libera sae */
    libera(a->dir); /* libera sad */
    free(a); /* libera raiz */
  }
  return NULL;
}

void imprime_in (Arv* r)
{
  if (r != NULL) {
    imprime_in(r->esq);
    printf("%d ", r->info);
    imprime_in(r->dir);
  }
}

int main(void)
{
  // Questão 5
  printf("--- Questão 5 ---\n");
  Arv* a = NULL;
  int elementos5[] = {1, 2, 3, 5, 15, 7};
  int n5 = sizeof(elementos5) / sizeof(elementos5[0]);
  
  for (int i = 0; i < n5; i++) {
    a = insere(a, elementos5[i]);
    printf("Após inserir %d: ", elementos5[i]);
    imprime_in(a);
    printf("\n");
  }

  printf("\nBuscando elemento 2: ");
  if (busca(a, 2) != NULL) {
    printf("Encontrado!\n");
  } else {
    printf("Não encontrado!\n");
  }

  printf("Buscando elemento 8: ");
  if (busca(a, 8) != NULL) {
    printf("Encontrado!\n");
  } else {
    printf("Não encontrado!\n");
  }
  
  libera(a);
  printf("\n");

  // Questão 6
  printf("--- Questão 6 ---\n");
  Arv* b = NULL;
  int elementos6[] = {2, 4, 6, 8, 10, 12, 14, 16, 18};
  int count6 = sizeof(elementos6) / sizeof(elementos6[0]);

  for (int i = 0; i < count6; i++) {
    b = insere(b, elementos6[i]);
  }

  printf("Árvore in-fixada: ");
  imprime_in(b);
  printf("\n\n");

  printf("Problema percebido na Questão 6:\n");
  printf("Os numeros da lista são sequenciais fazendo com que a lista seja simplementes uma lista encadeada\n");
  printf("e com isso algoritimos de busca focados em arvores binarias ficam menos eficientes ao ser usadas nessa arvore\n");
  printf("já que é uma arvore com todos os galhos a direita da raiz\n");

  libera(b);

  return 0;
}
