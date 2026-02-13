#include "computer.h"

int get_highest_poly(poly_infos_t *poly)
{
	int i = -1;
	int max = 0;

	while (poly[++i].degree >= 0) {
		if (poly[i].double_coef)
			max = i;
	}
	return (max);
}

static void solve_first_degree_poly(poly_infos_t *poly, formula_node_t *dest)
{
	int res_is_double = 0;

	dest->element_type = INTEGER;
	if (poly[0].coef_is_double || poly[1].coef_is_double) {
		res_is_double = 1;
		dest->element_type = FLOAT;
	}

	if (poly[1].double_coef == 0.0) {
		if (res_is_double)
			dest->real = 0.0;
		else
			dest->num = 0;
		return ;
	}

	if (!res_is_double && !(poly[0].int_coef % poly[1].int_coef)) {
		dest->num = (-poly[0].int_coef / poly[1].int_coef);
		return ;
	}
	dest->element_type = FLOAT;
	dest->real = (-poly[0].double_coef / poly[1].double_coef);
	return ;
}

static void choose_formula(poly_result_t *res, poly_infos_t *poly,
		int level, int depth)
{
	if (level == 0) {
		res->nb_solution = (poly[0].double_coef == 0.0);
	}
	else if (level == 1) {
		if (poly[1].double_coef == 0.0 && poly[0].double_coef)
			return ;

		formula_node_t *form = malloc(sizeof(formula_node_t) * 2);
		res->nb_solution = 1;
		solve_first_degree_poly(poly, form);
		form[1].element_type = 0;
		res->response = form;
	}
	else if (level == 2) {
		solve_second_degree_poly(poly, res, depth);
		return ;
	}
}

poly_result_t *solve_polynomial(poly_infos_t **polys, int depth_level,
		int nb_parts, int highest_poly)
{
	poly_result_t *res = malloc(sizeof(poly_result_t));

	res->highest_degree = highest_poly;
	res->nb_parts = nb_parts;
	res->nb_solution = 0;
	res->response = NULL;

	if (highest_poly > 2) {
		printf("The polynomial degree is strictly greater than 2, I can't solve.\n");
		free_polys(polys);
		return (res);
	}
	else if (nb_parts == 1 && highest_poly == 0) {
		formula_node_t *form_res = malloc(sizeof(formula_node_t) * 2);
		if (polys[0][0].coef_is_double)
			formula_assign_real(form_res, polys[0][0].double_coef);
		else
			formula_assign_int(form_res, polys[0][0].int_coef);
		form_res[1].element_type = 0;
		res->response = form_res;
		res->nb_solution = 1;
		free_polys(polys);
		return (res);
	}

	choose_formula(res, polys[0], highest_poly, depth_level);
	free_polys(polys);
	return (res);
}
