#include "computer.h"

poly_result_t *solve_formula(formula_node_t *raw_elements)
{
	static int depth_level = -1;

	depth_level++;
	formula_node_t	**elements;

	if (!depth_level) {
		printf("Pre parsing : ");
		display_formula_nodes(raw_elements, 1);
	}

	if (!raw_elements[0].element_type) {
		printf("Error: empty input\n");
		return (NULL);
	}

	elements = parse_elements(raw_elements);
	
	if (!depth_level) {
		printf("Post parsing : ");
		display_formula_nodes_list(elements, 1);
		printf("\n");
	}

	int nb_parts = 0;
	int error = 0;
	while (elements[nb_parts]) {
		if (!error)
			error = check_formula_error(elements[nb_parts]);
		++nb_parts;
	}

	if (error) {
		for (int i = 0; i < nb_parts; i++)
			free(elements[i]);
		free(elements);
		return (NULL);
	}

	if (!depth_level) {
		printf("Pre computation : ");
		display_formula_nodes_list(elements, 1);
	}

	error = 0;
	for (int i = 0; i < nb_parts; i++) {
		error = compute_formula(elements[i]);
		if (error)
			break ;
	}

	if (error)
		return (NULL);

	if (!depth_level) {
		printf("Post computation : ");
		display_formula_nodes_list(elements, 1);
		printf("\n");
	}


	poly_infos_t **polys = malloc(sizeof(poly_infos_t *) * (nb_parts + 1));
	if (!polys)
		return (NULL);

	for (int i = 0; i < nb_parts; i++) {
		polys[i] = group_polynomial(elements[i]);
	}
	polys[nb_parts] = NULL;

	for (int i = 0; i < nb_parts; i++) {
		free(elements[i]);
	}
	free(elements);

	int highest_poly = get_highest_poly(polys[0]);
	if (BONUS && !depth_level) {
		display_polynomials(polys[0]);
		if (nb_parts > 1) {
			printf(" = ");
			display_polynomials(polys[1]);
		}
		printf("\n");
	}
	
	if (nb_parts > 1) {
		int other_high_poly = get_highest_poly(polys[1]);
		if (other_high_poly > highest_poly) {
			polys[0] = realloc(polys[0], other_high_poly + 2);
			for (int i = highest_poly; i <= other_high_poly; i++)
				polys[0][i] = (poly_infos_t){i, 0, 0, 0.0, 0};
			polys[0][other_high_poly + 1].degree = -1;
		}
	}

	int i = -1;
	if (nb_parts > 1) {
		while (polys[1][++i].degree >= 0) {
			polys[0][i].must_print |= polys[1][i].must_print;
			polys[0][i].double_coef -= polys[1][i].double_coef;
			polys[0][i].coef_is_double |= polys[1][i].coef_is_double;
			polys[1][i].double_coef = 0;
			polys[1][i].must_print = 0;
		}
		polys[1][0].must_print = 1;
	}

	i = -1;
	while (polys[0][++i].degree >= 0)
		polys[0][i].int_coef = (int)polys[0][i].double_coef;

	if (!depth_level) {
		display_polynomials(polys[0]);
		printf(" = ");
		display_polynomials(polys[1]);
		printf("\n");
	}

	if (depth_level == 0)
		printf("Polynomial degree: %d\n", highest_poly);

	poly_result_t *dest = solve_polynomial(polys, depth_level, nb_parts, highest_poly);
	depth_level--;
	return (dest);
}

int	main(int argc, char **argv)
{
	if (argc == 1)
		return (0);

	register_var(my_strdup("pi"), 1, create_double_formula_node(PI));

	char *input = my_strdup(argv[1]);
	if (!input)
		return (1);

	formula_node_t *raw = lexe_formula(input);
	poly_result_t *res = solve_formula(raw);
	free(raw);
	free(input);

	delete_all_vars();
	if (!res)
		return (1);

	if (!res->nb_solution) {
		free(res);
		printf("No solution\n");
		return (0);
	}

	if (res->highest_degree == 0 && res->nb_parts == 1) {
		printf("Equation solution = ");
		if (res->response[0].element_type == INTEGER)
			printf("%ld\n", res->response[0].num);
		else
			printf("%g\n", res->response[0].real);
	}

	else if (res->highest_degree == 0) {
		printf("Any real number is a solution\n");
	}

	else if (res->highest_degree == 1) {
		printf("Equation solution : X = ");
		display_formula_nodes(res->response, 1);
	}

	else if (res->highest_degree == 2) {
		printf("Equation has %d solution : X = ", res->nb_solution);
		display_formula_nodes(res->response, 1);
	}

	if (res->response)
		free(res->response);
	free(res);
	return (0);
}
