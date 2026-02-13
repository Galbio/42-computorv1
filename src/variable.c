#include "computer.h"

#define ADD_VAR 1
#define DEL_VAR 2
#define GET_VAR 3
#define DEL_ALL 4

static void _delete_variable(variable_t ***vars, int index, int size)
{
	variable_t **new = *vars;
	int i = index;

	free(new[index]->var_name);
	free(new[index]->value);
	free(new[index]);

	while (i < size)
		new[i] = new[i + 1];

	new = realloc(new, sizeof(variable_t *) * (size - 1));

	*vars = new;
}

static variable_t *operate_var(char *name, int mode, variable_t *add)
{
	static variable_t **vars = NULL;
	static int size = 0;

	if (mode == DEL_ALL) {
		while (--size >= 0) {
			free(vars[size]->var_name);
			free(vars[size]->value);
			free(vars[size]);
		}
		free(vars);
		size = 0;
		vars = NULL;
		return (NULL);
	}

	lower_str(name);
	int found_index = -1;
	for (int i = 0; i < size; i++) {
		if (!strcmp(name, vars[i]->var_name)) {
			found_index = i;
			break ;
		}
	}

	if (mode == ADD_VAR) {
		if (found_index != -1 && vars[found_index]->immutable)
			return (NULL);

		if (found_index == -1) {
			vars = realloc(vars, sizeof(variable_t *) * (size + 1));
			found_index = size++;
			vars[found_index] = add;
		}
		else {
			free(vars[found_index]->value);
			vars[found_index]->value = add->value;
			free(add);
		}
		return (vars[found_index]);
	}

	if (mode == GET_VAR) {
		if (found_index == -1)
			return (NULL);
		return (vars[found_index]);
	}
	
	if (mode == DEL_VAR) {
		if (found_index == -1)
			return (NULL);
		_delete_variable(&vars, found_index, size--);
		return ((void *)1);
	}
	return (NULL);
}

variable_t *get_var(char *name, int free_name)
{
	if (!free_name)
		name = my_strdup(name);

	variable_t *res = operate_var(name, GET_VAR, NULL);

	free(name);
	return (res);
}

size_t delete_var(char *name, int free_name)
{
	if (!free_name)
		name = my_strdup(name);

	size_t res = (size_t)operate_var(name, DEL_VAR, NULL);

	free(name);
	return (res);
}

void delete_all_vars(void)
{
	operate_var(NULL, DEL_ALL, NULL);
}

variable_t *register_var(char *name, int immutable, formula_node_t *value)
{
	variable_t *to_add = malloc(sizeof(variable_t));

	to_add->var_name = name;
	to_add->immutable = immutable;
	to_add->value = value;

	variable_t *dest = operate_var(name, ADD_VAR, to_add);
	if (!dest) {
		free(name);
		free(value);
		free(to_add);
	}
	return (dest);
}
