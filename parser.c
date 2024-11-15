// file:
// description:
//
// @author: Ethan Chang
//
//

#include <stdio.h>

#include <stdlib.h>

#include <stddef.h>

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
op_type_t op_check(const char *token) {

	if (strcmp(token, ADD_OP_STR) == 0) { //addition

		return ADD_OP;

	} else if (strcmp(token, SUB_OP_STR) == 0 ) { //subtraction

		return SUB_OP;

	} else if (strcmp(token, MUL_OP_STR) == 0 ) { //multiplication

		return MUL_OP;

	} else if (strcmp(token, DIV_OP_STR) == 0 ) { //division

		return DIV_OP;

	} else if (strcmp(token, MOD_OP_STR) == 0 ) { //modulus

		return MOD_OP;

//	} else if (strcmp(token, Q_OP_STR) == 0 ) { //ternary operation

//		return Q_OP;

	} else if (strcmp(token, ASSIGN_OP_STR) == 0 ) { //assignment

		return ASSIGN_OP;

	}

	return NO_OP; //if token doesn't match any operation

}

/**
*
*
*
*
*
*
*/
exp_type_t int_check(const char *token) {

	char *ptr;

	strtol(token, &ptr, 10); //extracting the string into an integer

	return (*ptr == '\0') ? INTEGER : SYMBOL;  //if it's not null terminated

}

/**
*
*
*
*
*
*/
tree_node_t *parse(stack_t *stack) {

	if (empty_stack(stack)) {

		parseError = TOO_FEW_TOKENS;

		return NULL;

	}

	char *tokenParse = top(stack);

	pop(stack); //must remove token in the stack

	op_type_t opParse = op_check(tokenParse);

	if (opParse != NO_OP) {

		tree_node_t *rightNode = parse(stack);

		tree_node_t *leftNode = parse(stack);

		return make_interior(opParse, tokenParse, leftNode, rightNode);

	} else { //if token isn't an operation, token is a decimal integer, symbol, or literal

		exp_type_t expParse = int_check(tokenParse) ? INTEGER : SYMBOL;

		return make_leaf(expParse, tokenParse);

	}

	if (opParse == Q_OP) { // ternary operation: a ? b : c

		tree_node_t *testParse = parse(stack); //a expression

		tree_node_t *trueParse = parse(stack); //b expression, true

		tree_node_t *falseParse = parse(stack); //c expression, false

		tree_node_t *altParse = make_interior(ALT_OP, ":", trueParse, falseParse); //makes an alternative as b : c

		tree_node_t *ternaryParse =  make_interior(Q_OP, tokenParse, testParse, NULL);

		((interior_node_t*)ternaryParse)->right = altParse;

		return ternaryParse;

	}

	fprintf(stderr, "Illegal token");

	return NULL;

}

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

		if (parseError == TOO_FEW_TOKENS) { //not enough tokens to be parsed

			fprintf(stderr, "Invalid expression, not enough tokens");

			free_stack(stackParse);

			return NULL;

		}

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
