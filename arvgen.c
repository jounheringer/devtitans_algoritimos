#include <stdio.h>
#include <stdlib.h>

struct arvgen {
  int info;
  struct arvgen *prim;
  struct arvgen *prox;
};
typedef struct arvgen ArvGen;

ArvGen* cria (int info)
{
  ArvGen *a =(ArvGen *)malloc(sizeof(ArvGen));
  a->info = info;
  a->prim = NULL;
  a->prox = NULL;
  return a;
}

void insere (ArvGen* a, ArvGen* f)
{
  f->prox = a->prim;
  a->prim = f;
}

void libera (ArvGen* a)
{
  ArvGen* p = a->prim;
  while (p!=NULL) {
    ArvGen* t = p->prox;
    libera(p);
    p = t;
  }
  free(a);
}

void imprime (ArvGen* a)
{
  ArvGen* p;
  printf("%c ", a->info);
  for (p=a->prim; p!=NULL; p=p->prox)
    imprime(p);
}

// void imprime_formatado (ArvGen* a, int level)
// {
//   if (a == NULL) return;
//   for (int i = 0; i < level; i++) {
//     printf("  ");
//   }
//   printf("%c\n", a->info);
//   ArvGen* p;
//   for (p = a->prim; p != NULL; p = p->prox) {
//     imprime_formatado(p, level + 1);
//   }
// }

int busca (ArvGen* a, char c)
{
  ArvGen* p;
  if (a->info==c)
    return 1;
  else {
    for (p=a->prim; p!=NULL; p=p->prox) {
      if (busca(p,c))
        return 1;
    }
  }
  return 0;
}

ArvGen* busca_no(ArvGen* a, char c)
{
  if (a == NULL) return NULL;
  if (a->info == c) return a;
  ArvGen* p;
  for (p = a->prim; p != NULL; p = p->prox) {
    ArvGen* res = busca_no(p, c);
    if (res != NULL) return res;
  }
  return NULL;
}

ArvGen* retira_subarvore(ArvGen* a, char c)
{
  if (a == NULL) return NULL;
  if (a->info == c) {
    libera(a);
    return NULL;
  }
  
  ArvGen* ant = NULL;
  ArvGen* p = a->prim;
  while (p != NULL) {
    if (p->info == c) {
      if (ant == NULL) {
        a->prim = p->prox;
      } else {
        ant->prox = p->prox;
      }
      p->prox = NULL;
      libera(p);
      return a;
    }
    retira_subarvore(p, c);
    ant = p;
    p = p->prox;
  }
  return a;
}

int main()
{
  // (i) gere exatamente a árvore genérica abaixo
  ArvGen* a = cria('A');
  ArvGen* b = cria('B');
  ArvGen* f = cria('F');
  ArvGen* g = cria('G');
  ArvGen* c = cria('C');
  ArvGen* e = cria('E');
  ArvGen* h = cria('H');
  ArvGen* i = cria('I');
  ArvGen* d = cria('D');
  ArvGen* j = cria('J');

  // Filhos de I
  insere(i, j);

  // Filhos de G
  insere(g, i);
  insere(g, h);

  // Filhos de C
  insere(c, d);

  // Filhos de B
  insere(b, e);
  insere(b, c);

  // Filhos de A
  insere(a, g);
  insere(a, f);
  insere(a, b);

  printf("--- Árvore Original ---\n");
  imprime(a);
  printf("\n\n");

  // (ii) implemente uma função de busca nesta subárvore
  printf("--- Busca por 'J' ---\n");
  ArvGen* no_j = busca_no(a, 'J');
  if (no_j != NULL) {
    printf("Nó '%c' encontrado!\n\n", no_j->info);
  } else {
    printf("Nó 'J' não encontrado!\n\n");
  }

  // (iii) implemente uma função que remova da árvore a subárvore
  printf("--- Removendo subárvore 'G' ---\n");
  a = retira_subarvore(a, 'G');
  imprime(a);
  printf("\n\n");

  // (iv) liberartoda a memória árvore genérica resultante
  libera(a);

  return 0;
}
