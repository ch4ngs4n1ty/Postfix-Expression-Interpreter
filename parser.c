//
// file:
// description:
//
// @author: Ethan Chang
//
//


#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "stack.h"

#include "tree_node.h"

#include "parser.h"

parse_error_t parseError = PARSE_NONE; //global variable representing parsing errors, starts with no errors in beginning

/**
*
*
*
*
*
*/
tree_node_t *make_parse_tree(char *expr) {

	stack_t *stackParse = make_stack();

	if (stackParse == NULL) {

		fprintf(stderr, "stack can't be created\n");

		return NULL;

	}

	char *tokenParse = strtok(expr, " ");

	while (tokenParse) {

		push(stackParse, tokenParse);

		tokenParse = strtok(NULL, " ");

	}

	tree_node_t *rootParse = parse(stackParse); //parse function used later

	if (rootParse == NULL) {

		parseError == TOO_FEW_TOKENS; //not enough tokens to be parsed

		fprintf(stderr, "Invalid expression, not enough tokens");

		free_stack(stackParse);

		return NULL;

	}

	if (empty_stack(stackParse) == 0) { //checks if stack is not empty and see if there's too many tokens

		parseError = TOO_MANY_TOKENS; //too many tokens to be parsed

		fprintf(stderr, "Invalid expression, too many tokens");

		free_stack(stackParse);

		return NULL;

	}

	free_stack(stackParse);

	return rootParse;

}
