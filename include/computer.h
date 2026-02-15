#ifndef COMPUTER_H
#define COMPUTER_H

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#ifndef BONUS
#define BONUS 1
#endif

#define PI 3.141592653589793

#define FORMULA_LIMIT 2048

#define DONT_BREAK_GROUP 1
#define BREAK_GROUP 2

enum element_types {
	FORMULA = 1,
	KNOWN_VAR,
	VARIABLE,
	COMPLEX,
	INTEGER,
	FLOAT,
	OPERATOR,
	PARENTHESIS,
	NAME
};

struct variable_s {
	char *var_name;
	int immutable;
	struct formula_node_s *value;
};

struct unknown_var_s {
	char *name;
	int	degree;
	int coef_is_double;
	int int_coef;
	double double_coef;
};

struct formula_node_s {
	int element_type;
	union {
		char symbol;
		long int num;
		double real;
		struct variable_s *known_var;
		struct unknown_var_s variable;
		struct formula_node_s *value;
		char *str;
	};
};

struct poly_result_s {
	int highest_degree;
	int nb_parts;
	int nb_solution;
	struct formula_node_s *response;
};

typedef struct formula_node_s formula_node_t;
typedef struct variable_s variable_t;
typedef struct unknown_var_s unknown_var_t;
typedef struct poly_result_s poly_result_t;

int compute_formula(formula_node_t *formula);

formula_node_t *lexe_formula(char *formula);
formula_node_t **parse_elements(formula_node_t *elements);
int check_formula_error(formula_node_t *formula);

poly_result_t *solve_formula(formula_node_t *raw_elements);
poly_result_t *solve_polynomial(unknown_var_t **polys, int depth_level,
				int nb_parts, int highest_poly);

unknown_var_t *group_polynomial(formula_node_t *elements);


int	compute_power(formula_node_t *middle);
int	compute_multiplication(formula_node_t *middle);
int	compute_division(formula_node_t *middle);
int	compute_modulo(formula_node_t *middle);
int	compute_addition(formula_node_t *middle);
int	compute_subtraction(formula_node_t *middle);


//math utils
int is_operator(char c);
int my_pow(int nb, int exp);
double my_fpow(double nb, int exp);
double my_sqrt(double nb);
double my_fabs(double n);


//string utils
char *my_strdup(char *src);
char *my_strndup(char *src, unsigned int n);
void lower_str(char *src);


//var utils
variable_t *register_var(char *name, int immutable, formula_node_t *value);
size_t delete_var(char *name, int free_name);
variable_t *get_var(char *name, int free_name);
void delete_all_vars(void);

//node utils
//formula_node_t *create_single_formula_node(double nb);
void delete_nodes(formula_node_t *start, int n, int size);
int join_nodes(formula_node_t *start, formula_node_t *to_add);
int get_parenthesis_len(formula_node_t *start);
int node_is_number(formula_node_t *node);
int node_is_var(formula_node_t *node);

void formula_assign_symbol(formula_node_t *node, int elem_type, int op);
void formula_assign_real(formula_node_t *node, double nb);
void formula_assign_int(formula_node_t *node, long int nb);

formula_node_t *create_double_formula_node(double nb);
formula_node_t *create_int_formula_node(int nb);

//solvers
int get_highest_poly(unknown_var_t *poly);
void solve_second_degree_poly(unknown_var_t *poly, poly_result_t *dest, int depth);

//frees
void free_polys(unknown_var_t **polys);

void display_formula_nodes(formula_node_t *nodes, int newline);
void display_formula_nodes_list(formula_node_t **list, int newline);
void display_polynomials(unknown_var_t *polys);

#endif
