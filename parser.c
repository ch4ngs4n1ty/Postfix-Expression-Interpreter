//
// file: parser.c
// description: implementation of parser data type, 
// evaluating and parsing the user's expressions
//
// @author: Ethan Chang
//
//

#include <stdio.h>

#include <stdlib.h>

#include <stddef.h>

#include <string.h>

//#include <ctype.h> //used to obtain isdigit() function

#include "stack.h"

#include "symtab.h"

#include "tree_node.h"

#include "parser.h"

parse_error_t parseError = PARSE_NONE; //global variable representing parsing errors, starts with no errors in beginning

/**
* Reads the expression, evaluates the expression, and outputs it in a loop
*
* @param exp: an expression the user inputs
*
* @return: output of the infix expression
*
*/
void rep(char *exp) {

	tree_node_t *parseTree = make_parse_tree(exp);

	if (parseTree == NULL) {

		return;

	}

	int result = eval_tree(parseTree);

	print_infix(parseTree);

	printf(" = %d\n", result); //results come after the = sign

	cleanup_tree(parseTree); //deallocates the tree and nodes

}

/**
* Helper function to check to see if the token is an operator or not
*
* @param token: an element of the string the user inputted
*
* @return: op_type_t of the specific mathematical operator, if none then NO_OP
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

	} else if (strcmp(token, Q_OP_STR) == 0 ) { //ternary operation

		return Q_OP;

	} else if (strcmp(token, ASSIGN_OP_STR) == 0 ) { //assignment

		return ASSIGN_OP;

	}

	return NO_OP; //if token doesn't match any operation

}

/**
* Helper function to check if the token is an int or not
*
* @param token: an element of the string the user inputted
*
* @return: exp_type_t that's either integer or symbol
*
*/
exp_type_t int_check(const char *token) {

	char *tokenPtr;

	strtol(token, &tokenPtr, 10); //extracting the string into an integer

	if (*tokenPtr == '\0') {
		
		return INTEGER; //if it has null terminator

	} else {

		return SYMBOL;

	}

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

	if (opParse != NO_OP && opParse != Q_OP) {

		tree_node_t *rightNode = parse(stack);

		tree_node_t *leftNode = parse(stack);

		if (rightNode == NULL) {

			return NULL;

		}

		if (leftNode == NULL) {

			return NULL;

		}

		return make_interior(opParse, tokenParse, leftNode, rightNode);

	} else if (opParse == Q_OP) { // ternary operation: a ? b : c

		tree_node_t *falseNode = parse(stack); //a expression

		tree_node_t *trueNode = parse(stack); //c expression, true

		tree_node_t *testNode = parse(stack); //b expression, false

		if (testNode == NULL || trueNode == NULL || falseNode == NULL) {

			return NULL;

		}

		tree_node_t *altNode = make_interior(ALT_OP, ":", trueNode, falseNode);

		tree_node_t *ternaryParse = make_interior(Q_OP, Q_OP_STR, testNode, altNode);

		return ternaryParse;

	} else {  //if token isn't an operation, token is a decimal integer, symbol, or literal

		exp_type_t expParse = int_check(tokenParse);

		return make_leaf(expParse, tokenParse);

	}


	fprintf(stderr, "Illegal token\n");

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

	while (tokenParse) { //iterates each token and pushing it into the stack

		push(stackParse, tokenParse);

		tokenParse = strtok(NULL, " ");

	}

	tree_node_t *rootParse = parse(stackParse); //parse function used later

	if (rootParse == NULL) {

		if (parseError == TOO_FEW_TOKENS) { //not enough tokens to be parsed

			fprintf(stderr, "Invalid expression, not enough tokens\n"); 

			free_stack(stackParse);

			return NULL;

		}

	}

	if (!empty_stack(stackParse)) { //checks if stack is not empty and see if there's too many tokens

		parseError = TOO_MANY_TOKENS; //too many tokens to be parsed

		fprintf(stderr, "Invalid expression, too many tokens\n");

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

				fprintf(stderr, "Undefined symbol\n");

				exit(EXIT_FAILURE);
			}

			return symbolVal->val;

		}

	} else if (node->type == INTERIOR) {

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		tree_node_t *leftNode = interiorNode->left;

		tree_node_t *rightNode = interiorNode->right;

		if (interiorNode->op != ASSIGN_OP && interiorNode->op != Q_OP) {

			int leftVal = eval_tree(leftNode);

			int rightVal = eval_tree(rightNode);

			if (interiorNode->op == ADD_OP) {

				return leftVal + rightVal;

			} else if (interiorNode->op == SUB_OP) {

				return leftVal - rightVal;

			} else if (interiorNode->op == MUL_OP) {

				return leftVal * rightVal;

			} else if (interiorNode->op == DIV_OP) {

				if (rightVal == 0) {

					fprintf(stderr, "Division by zero\n");

					return 0;

				}

				return leftVal / rightVal;

			} else if (interiorNode->op == MOD_OP) {

				if (rightVal == 0) {

					fprintf(stderr, "Divisions by zero\n");

					exit(EXIT_FAILURE);

				}

				return leftVal / rightVal;

			}

		} else {

			if (interiorNode->op == ASSIGN_OP) {

				if (leftNode->type != LEAF) {

					fprintf(stderr, "error\n");

					return 0;

				}

				char *varName = leftNode->token;

				symbol_t *sym = lookup_table(varName);

				int val = eval_tree(rightNode);

				if (sym == NULL) {

					sym = create_symbol(varName, val);

				}

				sym->val = val;

				return val;

			} else if (interiorNode->op == Q_OP) {

				int conditionVal = eval_tree(leftNode);

				interior_node_t *altVal = (interior_node_t *)rightNode->node;

				int leftVal = eval_tree(altVal->left);

				int rightVal = eval_tree(altVal->right);

				int result = conditionVal ? leftVal : rightVal;

				return result;

			}

		}

	} else {

		fprintf(stderr, "Unknown operation\n");

		return 0;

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

	if (node->type == LEAF) {

		leaf_node_t *leafNode = (leaf_node_t *)node->node;

		free(leafNode);

	} else if (node->type == INTERIOR) { //interior has two node childs

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		cleanup_tree(interiorNode->left); //recursively call for freeing left child

		cleanup_tree(interiorNode->right); //recursively call for freeing right child

		free(interiorNode);

	}

	free(node);

}
