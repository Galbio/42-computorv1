#include "computer.h"

void delete_nodes(formula_node_t *start, int n, int size)
{
	int i = n;

	if (size == -1) {
		while (start[++size].element_type)
			;
	}

	while (i < size) {
		start[i - n] = start[i];
		++i;
	}
	while (n) {
		start[size - n].element_type = 0;
		--n;
	}
}

int join_nodes(formula_node_t *start, formula_node_t *to_add)
{
	int add_size = 0;
	int src_size = 0;

	while (start[src_size].element_type)
		++src_size;

	while (to_add[add_size].element_type)
		++add_size;

	int i = src_size;
	while (--i >= 0)
		start[i + add_size] = start[i];

	int temp = add_size;
	while (--temp >= 0)
		start[temp] = to_add[temp];
	return (add_size);
}

int get_parenthesis_len(formula_node_t *start)
{
	int len = 0;
	int nb_paren = 1;

	while (1) {
		++len;
		if (!start[len].element_type)
			return (-1);
		if (start[len].element_type == PARENTHESIS) {
			if (start[len].symbol == '(')
				nb_paren++;
			else
				nb_paren--;
		}
		if (!nb_paren)
			break ;
	}
	return (len);
}

void formula_assign_symbol(formula_node_t *node, int elem_type, int symbol)
{
	node->element_type = elem_type;
	node->symbol = symbol;
}

void formula_assign_real(formula_node_t *node, double nb)
{
	node->element_type = FLOAT;
	node->real = nb;
}

void formula_assign_int(formula_node_t *node, long int nb)
{
	node->element_type = INTEGER;
	node->num = nb;
}

int node_is_number(formula_node_t *node)
{
	return (node->element_type == INTEGER || node->element_type == FLOAT);
}

int node_is_var(formula_node_t *node)
{
	return (node->element_type == VARIABLE || node->element_type == COMPLEX);
}

formula_node_t *create_double_formula_node(double nb)
{
	formula_node_t *dest = malloc(sizeof(formula_node_t) * 2);

	dest[0].element_type = FLOAT;
	dest[0].real = nb;
	dest[1].element_type = 0;
	return (dest);
}

formula_node_t *create_int_formula_node(int nb)
{
	formula_node_t *dest = malloc(sizeof(formula_node_t) * 2);

	dest[0].element_type = INTEGER;
	dest[0].num = nb;
	dest[1].element_type = 0;
	return (dest);
}
