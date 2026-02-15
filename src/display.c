#include "computer.h"

void	display_formula_nodes(formula_node_t *nodes, int newline)
{
	int i = -1;
	while (nodes[++i].element_type) {
		if (nodes[i].element_type == OPERATOR)
			printf("%c", nodes[i].symbol);
		else if (nodes[i].element_type == KNOWN_VAR)
			printf("%s", nodes[i].known_var->var_name);
		else if (nodes[i].element_type == VARIABLE) {
			int degree = nodes[i].variable.degree;
			if (nodes[i].variable.coef_is_double)
				printf("%g", nodes[i].variable.double_coef);
			else
				printf("%d", nodes[i].variable.int_coef);
			printf("X");
			if (degree != 1)
				printf("^%d", degree);
		}
		else if (nodes[i].element_type == NAME)
			printf("%s", nodes[i].str);
		else if (nodes[i].element_type == INTEGER)
			printf("%ld", nodes[i].num);
		else if (nodes[i].element_type == FLOAT)
			printf("%g", nodes[i].real);
		else if (nodes[i].element_type == PARENTHESIS) {
			printf("%c", nodes[i].symbol);
		}
	}
	if (newline)
		printf("\n");
}

void display_formula_nodes_list(formula_node_t **list, int newline)
{
	int i = -1;

	while (list[++i]) {
		if (i)
			printf(" = ");
		display_formula_nodes(list[i], 0);
	}
	if (newline)
		printf("\n");
}

static void	print_poly_coef(unknown_var_t *poly, int must_print)
{
	if (poly->coef_is_double) {
		double coef = my_fabs(poly->double_coef);
		if (!must_print && coef == 1.0)
			return ;
		printf("%g", coef);
	}
	else {
		int coef = abs(poly->int_coef);
		if (!must_print && coef == 1)
			return ;
		printf("%d", coef);
	}
}

void	display_polynomials(unknown_var_t *polys)
{
	int size = 0;
	int first_print = 1;

	if (polys == NULL) {
		printf("0");
		return ;
	}

	while (polys[size].degree >= 0)
		++size;

	while (--size >= 0) {
		if (size == 0 && first_print) {
			if (polys[size].double_coef < 0)
				printf("-");
			print_poly_coef(&polys[0], 1);
			break ;
		}
		if (polys[size].double_coef) {
			if (!first_print) {
				if (polys[size].double_coef < 0)
					printf(" - ");
				else
					printf(" + ");
			}
			else if (polys[size].double_coef < 0)
				printf("-");
			first_print = 0;

			print_poly_coef(&polys[size], 0);
			if (size != 0)
				printf("X");
			if (size > 1)
				printf("^%d", size);
		}
	}
}
