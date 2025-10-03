/*STANESCU Delia-Georgiana*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"
#define DIE(condition, message) \
	do { \
		if (condition) { \
			fprintf(stderr, "Error: %s\n", message); \
			exit(EXIT_FAILURE); \
		} \
	} while (0)

void ll_free(struct pagelist **list)
{
	if (!list || !(*list) || !(*list)->head)
		return;
	struct pagenode *aux = (*list)->head->next, *prev;
	while (aux != (*list)->head) {
		prev = aux;
		aux = aux->next;
		prev->data = NULL;
		free(prev);
	}
	free((*list)->head);
	free(*list);
	*list = NULL;
}

void free_tab(struct tab *t)
{
	if (!t)
		return;
	if (t->forwardStack) {
		ll_free(&t->forwardStack->list);
		free(t->forwardStack);
	}
	if (t->backwardStack) {
		ll_free(&t->backwardStack->list);
		free(t->backwardStack);
	}
	free(t);
}

struct pagelist *page_create(void)
{
	struct pagelist *lista = malloc(sizeof(struct pagelist));
	DIE(!lista, "Memory allocation failed");
	lista->head = malloc(sizeof(struct pagenode));
	DIE(!lista->head, "Memory allocation failed");
	lista->head->prev = lista->head;
	lista->head->next = lista->head;
	lista->head->data = NULL;
	lista->size = 0;
	return lista;
}

struct stack *st_create(void)
{
	struct stack *stack = malloc(sizeof(struct stack));
	DIE(!stack, "Memory allocation failed");
	stack->list = page_create();
	return stack;
}

struct tab *implicit_page(struct page v[])
{
	struct tab *t = malloc(sizeof(struct tab));
	DIE(!t, "Memory allocation failed");
	t->id = 0;
	t->backwardStack = st_create();
	t->forwardStack = st_create();
	t->currentPage = &v[0];
	return t;
}

struct browser *init_browser(struct page v[])
{
	struct browser *b = malloc(sizeof(struct browser));
	DIE(!b, "Memory allocation failed");
	struct node *s = malloc(sizeof(struct node));
	DIE(!s, "Memory allocation failed");
	struct node *nxt = malloc(sizeof(struct node));
	DIE(!nxt, "Memory allocation failed");
	s->tab_data = NULL; //santinela care nu are info
	s->next = NULL;
	s->prev = NULL;
	nxt->tab_data = implicit_page(v);
	nxt->next = NULL;
	nxt->prev = NULL;
	s->next = nxt;
	nxt->prev = s;
	nxt->next = s;
	s->prev = nxt;
	b->list = malloc(sizeof(struct tabsList));
	DIE(!b->list, "Memory allocation failed");
	b->list->head = s;
	b->list->size = 1;
	b->current = nxt->tab_data;
	return b;
}

void add_page(struct pagelist *list, struct page *new_data)
{
	//noua pagina se adauga la inceputul listei
	struct pagenode *aux = malloc(sizeof(struct pagenode));
	DIE(!aux, "Memory allocation failed");
	aux->data = new_data;
	struct pagenode *first = list->head->next;
	aux->next = first;
	aux->prev = list->head;
	list->head->next = aux;
	first->prev = aux;
	list->size++;
}

void add_tab(struct tabsList *list, int n, struct tab *new_data)
{
	int i = 0;
	struct node *nod = list->head->next, *aux = malloc(sizeof(struct node));
	DIE(!aux, "Memory allocation failed");
	aux->next = NULL;
	aux->prev = NULL;
	aux->tab_data = new_data;
	if (!list->head || n == 0) {
		aux->next = list->head;
		list->head = aux;
	} else {
		if (n > list->size)
			n = list->size;
		while (i != (n - 1) && nod && nod->next) {
			nod = nod->next;
			i++;
		}
		aux->next = nod->next;
		aux->prev = nod;
		nod->next->prev = aux;
		nod->next = aux;
	}
	list->size++;
}

struct pagenode *remove_page(struct pagelist *list)
{
	//se sterge pagina de la inceputul listei (exceptand santinela)
	struct pagenode *first = list->head->next;
	list->head->next = first->next;
	first->next->prev = list->head;
	first->next = NULL;
	first->prev = NULL;
	list->size--;
	return first;
}

void push_page(struct stack *st, struct page *p)
{
	if (st)
		add_page(st->list, p);
}

void pop_page(struct stack *st)
{
	if (st) {
		struct pagenode *deleted = remove_page(st->list);
		deleted->data = NULL;
		free(deleted);
		deleted = NULL;
	}
}

unsigned int st_get_size(struct stack *st)
{
	return st->list->size;
}

unsigned int st_is_empty(struct stack *st)
{
	if (st && st_get_size(st)) {
		return 0;
	}
	return 1;
}

struct page *st_peek(struct stack *st)
{
	if (st_is_empty(st)) {
		return NULL;
	}
	return st->list->head->next->data;
}

void st_clear(struct stack *st)
{
	if (st_is_empty(st) == 0 && st->list->head) {
		ll_free(&st->list);
		st->list = page_create();
	}
}

void new_tab(struct browser *b, struct page v[], int cnt)
{
	struct tab *t = implicit_page(v);
	t->id = cnt;
	add_tab(b->list, b->list->size + 1, t);
	b->current = t;
}

void close(struct browser *b, FILE *f)
{
	if (b->current->id == 0) {
		fprintf(f, "403 Forbidden\n");
		return;
	}
	struct node *n = b->list->head->next, *p;
	while (n->tab_data->id != b->current->id)
		n = n->next;
	p = n->prev;
	p->next = n->next;
	n->next->prev = p;
	n->next = NULL;
	n->prev = NULL;
	if (n->tab_data)
		free_tab(n->tab_data);
	free(n);
	b->list->size--;
	b->current = p->tab_data;
}

void open(struct browser *b, int idnr, FILE *f)
{
	struct node *n = b->list->head->next;
	while (n != b->list->head && n->tab_data->id != idnr)
		n = n->next;
	if (n == b->list->head) {//nu a gasit tabul cu id ul cerut
		fprintf(f, "403 Forbidden\n");
		return;
	}
	b->current = n->tab_data;
}

void next(struct browser *b, int cnt)
{
	if (b->list->size == 1)
		return; //current ramane tot head
	if (b->current == b->list->head->tab_data || b->current->id == 0) {
		b->current = b->list->head->next->next->tab_data;
		return;
	}
	struct node *aux = b->list->head->next;
	if (b->current->id == cnt - 1) {
		b->current = b->list->head->next->tab_data;
		return;
	}
	while (aux->tab_data->id != b->current->id)
		aux = aux->next;
	if (aux->next == b->list->head) {
		b->current = b->list->head->next->tab_data;
		return;
	}
	b->current = aux->next->tab_data;
}

void prev(struct browser *b)
{
	struct node *aux = b->list->head->next;
	if (b->current->id == 0) {
		b->current = b->list->head->prev->tab_data;
		return;
	}
	while (aux->tab_data->id != b->current->id)
		aux = aux->next;
	b->current = aux->prev->tab_data;
}

void page(struct browser *b, int idnr, int nrpages, struct page v[], FILE *f)
{
	int ok = 0, i;
	for (i = 0; i <= nrpages; i++)
		if (v[i].id == idnr) {
			ok = 1;
			break;
		}
	if (ok == 0) {
		fprintf(f, "403 Forbidden\n");
		return;
	}
	push_page(b->current->backwardStack, b->current->currentPage);
	b->current->currentPage = &v[i];
	if (st_is_empty(b->current->forwardStack) == 0)
		st_clear(b->current->forwardStack);
}

void backward(struct browser *b, FILE *f)
{
	if (st_is_empty(b->current->backwardStack)) {
		fprintf(f, "403 Forbidden\n");
		return;
	}
	push_page(b->current->forwardStack, b->current->currentPage);
	struct page *aux = st_peek(b->current->backwardStack);
	b->current->currentPage = aux;
	pop_page(b->current->backwardStack);
}

void forward(struct browser *b, FILE *f)
{
	if (st_is_empty(b->current->forwardStack)) {
		fprintf(f, "403 Forbidden\n");
		return;
	}
	push_page(b->current->backwardStack, b->current->currentPage);
	struct page *aux = st_peek(b->current->forwardStack);
	b->current->currentPage = aux;
	pop_page(b->current->forwardStack);
}

void print(struct browser *b, FILE *f)
{
	struct node *curr = b->list->head->next;
	while (curr->tab_data->id != b->current->id)
		curr = curr->next;
	fprintf(f, "%d ", curr->tab_data->id);
	if (curr->next == b->list->head)
		curr = b->list->head->next;
	else
		curr = curr->next;
	while (curr->tab_data->id != b->current->id) {
		fprintf(f, "%d ", curr->tab_data->id);
		if (curr->next == b->list->head)
			curr = b->list->head->next;
		else
			curr = curr->next;
	}
	fprintf(f, "\n%s\n", curr->tab_data->currentPage->description);
}

void print_history(struct browser *b, int idnr, FILE *f, int cnt)
{
	if (idnr >= cnt) {
		fprintf(f, "403 Forbidden\n");
		return;
	}
	struct node *nod = b->list->head->next;
	while (nod != b->list->head && nod->tab_data->id != idnr)
		nod = nod->next;
	if (nod == b->list->head) {// nu a fost gasit
		fprintf(f, "403 Forbidden\n");
		return;
	}
	//acum afisam stiva forward invers deci de la ultima pagina la prima
	struct pagenode *pg = nod->tab_data->forwardStack->list->head->prev;
	while (pg != nod->tab_data->forwardStack->list->head) {
		fprintf(f, "%s\n", pg->data->url);
		pg = pg->prev;
	}
	fprintf(f, "%s\n", nod->tab_data->currentPage->url);
	//stiva backward normal (de la inceput la final)
	pg = nod->tab_data->backwardStack->list->head->next;
	while (pg != nod->tab_data->backwardStack->list->head) {
		fprintf(f, "%s\n", pg->data->url);
		pg = pg->next;
	}
}

void free_browser(struct browser *b)
{
	if (!b)
		return;
	if (b->list) {
		struct node *curr = b->list->head->next;
		while (curr != b->list->head) {
			struct node *next = curr->next;
			if (curr->tab_data)
				free_tab(curr->tab_data);
			free(curr);
			curr = next;
		}
		free(b->list->head);  // santinela
		free(b->list);
	}
	free(b);
}
