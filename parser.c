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
*
*/
void rep(char *exp) {

	tree_node_t *parseTree = make_parse_tree(exp);

	if (parseTree == NULL) {

		return;

	}

	int result = eval_tree(parseTree);

	print_infix(parseTree);

	printf(" =%d\n", result);

	cleanup_tree(parseTree);

}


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


/**
*
*
*
*
*
*/
int eval_tree(tree_node_t *node) {

	if (node == NULL) {

		return 0;

	}

	if (node->type == LEAF) {

		leaf_node_t *leafNode = (leaf_node_t *)node->node;

		if (leafNode->exp_type == INTEGER) {

			printf("The node: %s\n", node->token);

			if (node->token == NULL) {

				fprintf(stderr, "Empty token\n");

				exit(EXIT_FAILURE);

			}

			char *ptr;

			int leafVal = strtol(node->token, &ptr, 10);

			if (*ptr != '\0') {

				fprintf(stderr, "Invalid l-value\n");

				exit(EXIT_FAILURE);

			}

			return leafVal;


		} else if (leafNode->exp_type == SYMBOL) {


			symbol_t *symbolVal = lookup_table(node->token);

			if (symbolVal == NULL) {

				fprintf(stderr, "Undefined symbol");

				exit(EXIT_FAILURE);
			}

			return symbolVal->val;

		}

	} else if (node->type == INTERIOR) {

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		tree_node_t *leftNode = interiorNode->left;

		tree_node_t *rightNode = interiorNode->right;

		if (interiorNode->op != ASSIGN_OP || interiorNode->op != Q_OP) {

			int leftVal = eval_tree(interiorNode->left);

			int rightVal = eval_tree(interiorNode->right);

			if (interiorNode->op == '+') {

				return leftVal * rightVal;

			} else if (interiorNode->op == '-') {

				return leftVal - rightVal;

			} else if (interiorNode->op == '*') {

				return leftVal * rightVal;

			} else if (interiorNode->op == '/') {

				if (rightVal == 0) {

					fprintf(stderr, "Division by zero\n");

					exit(EXIT_FAILURE);

				}

				return leftVal / rightVal;

			}

		} else {

			if (interiorNode->op == ASSIGN_OP) {

				if (leftNode->type != LEAF) {

					fprintf(stderr, "error");

					exit(EXIT_FAILURE);

				}

				char *varName = leftNode->token;

				symbol_t *sym = lookup_table(varName);

				int val = eval_tree(rightNode);

				if (sym == NULL) {

					sym = create_symbol(varName, val);

				}

				sym->val = val;

				return val;

			} else {

				int conditionNode = eval_tree(leftNode);

				interior_node_t *altNode = (interior_node_t *)rightNode->node;

				return conditionNode ? eval_tree(altNode->left) : eval_tree(altNode->right);

			}

		}

	} else {

		fprintf(stderr, "Unknown operation\n");

		exit(EXIT_FAILURE);

	}

	return 0; //if there's no interior or leaf node

}

/**
*
*
*
*
*
*
*/
void print_infix(tree_node_t * node) {

	if (node == NULL) {

		return;

	}

	//example: "a" "b" "+" "c" "*" "7" "+" =  (((a+b)*c)+7)

	if (node->type == LEAF) { //either integer or symbol

		printf("%s", node->token);

	} else if (node->type == INTERIOR) { //operations like +, -, /, *

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		printf("(");

		print_infix(interiorNode->left);

		printf("%s", node->token);

		print_infix(interiorNode->right);

		printf(")");

	}

}


/**
*
*
*
*
*/
void cleanup_tree(tree_node_t * node) {

	if (node == NULL) {

		return;

	}

	if (node->type == INTERIOR) { //interior has two node childs

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		cleanup_tree(interiorNode->left); //recursively call for freeing left child

		cleanup_tree(interiorNode->right); //recursively call for freeing right child

	}

	free(node);

}
