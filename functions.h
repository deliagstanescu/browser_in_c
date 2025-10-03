/*STANESCU Delia-Georgiana*/
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

struct page {
	int id;
	char url[50];
	char *description;
};

struct tab {
	int id;
	struct page *currentPage;
	struct stack *backwardStack;
	struct stack *forwardStack;
};

struct browser {
	struct tab *current;
	struct tabsList *list;
};

struct node {
	struct tab *tab_data;
	struct node *prev, *next;
};

struct tabsList {
	struct node *head;
	int size;
};

struct pagenode {
	struct page *data;
	struct pagenode *prev, *next;
};

struct pagelist {
	struct pagenode *head;
	int size;
};

struct stack {
	struct pagelist *list;
};

struct browser *init_browser(struct page v[]);
void push_page(struct stack *st, struct page *p);
void pop_page(struct stack *st);
void st_clear(struct stack *st);
void new_tab(struct browser *b, struct page v[], int cnt);
void close(struct browser *b, FILE *f);
void open(struct browser *b, int idnr, FILE *f);
void next(struct browser *b, int cnt);
void prev(struct browser *b);
void page(struct browser *b, int idnr, int nrpages, struct page v[], FILE *f);
void backward(struct browser *b, FILE *f);
void forward(struct browser *b, FILE *f);
void print(struct browser *b, FILE *f);
void print_history(struct browser *b, int idnr, FILE *f, int cnt);
void free_browser(struct browser *b);
#endif
