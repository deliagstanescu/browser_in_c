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

int main(void)
{
	FILE *file = fopen("tema1.in", "r");
	DIE(!file, "Could not open file");
	FILE *out = fopen("tema1.out", "wt");
	DIE(!out, "Could not open file");
	struct page v[52];
	int nrpages, n, cnt = 1;
	fscanf(file, "%d", &nrpages);
	for (int i = 1; i <= nrpages; i++) {
		fscanf(file, "%d", &v[i].id);
		fscanf(file, "%s", v[i].url);
		fgetc(file); //newlineul de la final
		char desc[101];
		fgets(desc, 101, file);
		if (desc[strlen(desc) - 1] == '\n')
			desc[strlen(desc) - 1] = '\0';
		v[i].description = malloc((strlen(desc) + 1) * sizeof(char));
		DIE(!v[i].description, "Memory allocation failed");
		strcpy(v[i].description, desc);
	}
	//dam valori si pt pagina implicita
	v[0].id = 0;
	strcpy(v[0].url, "https://acs.pub.ro/");
	v[0].description = malloc(18 * sizeof(char));
	DIE(!v[0].description, "Memory allocation failed");
	strcpy(v[0].description, "Computer Science");
	struct browser *b = init_browser(v);
	DIE(!b, "Memory allocation failed");
	fscanf(file, "%d", &n);
	fgetc(file);
	for (int i = 0; i < n; i++) {
		char line[101];
		fgets(line, 101, file);
		if (line[strlen(line) - 1] == '\n')
			line[strlen(line) - 1] = '\0';
		if (strcmp(line, "NEW_TAB") == 0) {
			new_tab(b, v, cnt);
			cnt++; //nr de taburi deschise
		} else if (strcmp(line, "CLOSE") == 0)
			close(b, out);
		else if (strstr(line, "OPEN")) {
			int idnr;
			DIE(sscanf(line + 5, "%d", &idnr) != 1, "Failed sscanf");
			//ia nr dupa cuvantul OPEN
			open(b, idnr, out);
		} else if (strcmp(line, "NEXT") == 0)
			next(b, cnt);
		else if (strcmp(line, "PREV") == 0)
			prev(b);
		else if (strstr(line, "PAGE")) {
			int idnr;
			DIE(sscanf(line + 5, "%d", &idnr) != 1, "Failed sscanf");
			//imi cauta nr dupa cuvantul PAGE
			page(b, idnr, nrpages, v, out);
		} else if (strcmp(line, "BACKWARD") == 0)
			backward(b, out);
		else if (strcmp(line, "FORWARD") == 0)
			forward(b, out);
		else if (strcmp(line, "PRINT") == 0)
			print(b, out);
		else if (strstr(line, "PRINT_HISTORY")) {
			int idnr;
			DIE(sscanf(line + 14, "%d", &idnr) != 1, "Failed sscanf");
			//cauta dupa PRINT_HISTORY
			print_history(b, idnr, out, cnt);
		}
	}
	fclose(file);
	fclose(out);
	for (int i = 0; i <= nrpages; i++)
		free(v[i].description);
	free_browser(b);
	return 0;
}
