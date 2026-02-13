#include "computer.h"

int	check_formula_error(formula_node_t *formula)
{
	int formula_size = 0;

	while (formula[formula_size].element_type)
		++formula_size;

	if (formula_size == 0) {
		printf("Error: empty expression\n");
		return (1);
	}

	if (formula[0].element_type == OPERATOR) {
		printf("Error: formula cannot start by operator `%c'\n", formula[0].symbol);
		return (1);
	}
	else if (formula[formula_size - 1].element_type == OPERATOR) {
		printf("Error: formula cannot end by operator `%c'\n", formula[formula_size - 1].symbol);
		return (1);
	}

	int i = -1;
	--formula_size;
	while (++i < formula_size) {
		if (formula[i].element_type == PARENTHESIS) {
			int par_len = get_parenthesis_len(formula + i);
			if (par_len == -1) {
				printf("Error: parenthesis not closed\n");
				return (1);
			}
			i += par_len;
		}
		if (node_is_number(&formula[i])) {
			if (formula[i + 1].element_type == OPERATOR)
				continue ;
			else if (formula[i + 1].element_type == PARENTHESIS)
				continue ;
			printf("Error: number must not be followed by another number\n");
			return (1);
		}
		else if (formula[i].element_type == OPERATOR) {
			if (formula[i + 1].element_type != OPERATOR)
				continue ;
			printf("Error: an operator cannot be followed by another operator\n");
			return (1);
		}
	}
	return (0);
}
