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

#include <ctype.h> //used for isalpha() and isdigit() function

#include "stack.h"

#include "symtab.h"

#include "tree_node.h"

#include "parser.h"

parse_error_t parseError = PARSE_NONE; //global variable representing parsing errors, starts with no errors in beginning

eval_error_t evalError = EVAL_NONE; //global variable representing evaluating errors, starts with no errors in beginning

void parse_error_message(parse_error_t error) {

	if (error == TOO_FEW_TOKENS) {

		fprintf(stderr, "Invalid expression, not enough tokens\n"); //not enough tokens to handle

	} else if (error == TOO_MANY_TOKENS) {

		fprintf(stderr, "Invalid expression, too many tokens\n"); //too many tokens to handle

	} else if (error == ILLEGAL_TOKEN) {

		fprintf(stderr, "Illegal token\n"); //when the token can't be parsed

	} else if (error == INVALID_ASSIGNMENT) {

		fprintf(stderr, "Invalid assignment\n"); //attemping to assing left side that's not a symbol

	}

}

/**
* Helper function to output specific evaluation error message
*
* @param error: eval_error_t object of specific error
*
* @return: error message of specific error
*
*/
void eval_error_message(eval_error_t error) {

	if (error == DIVISION_BY_ZERO) {

		fprintf(stderr, "Division by zero\n"); //can't divide by 0

	} else if (error == INVALID_MODULUS) {

		fprintf(stderr, "Division by zero\n"); //can't modulus by 0

	} else if (error == UNDEFINED_SYMBOL) {

		fprintf(stderr, "Undefined symbol\n"); //when user looks up symbol that's not in symbol table

	} else if (error == UNKNOWN_OPERATION) {

		fprintf(stderr, "Unknown operation\n"); //when user inputs unknown operation

	} else if (error == UNKNOWN_EXP_TYPE) {

		fprintf(stderr, "Unknown node type\n"); //the type of the node is unknown

	} else if (error == MISSING_LVALUE) {

		fprintf(stderr, "Missing l-value\n"); //missing the left node

	} else if (error == INVALID_LVALUE) {

		fprintf(stderr, "Invalid l-value\n"); //left node value is invalid

	} else if (error == SYMTAB_FULL) {

		fprintf(stderr, "No room in symbol table\n"); //if there's no memory space for symbol table

	}

}

/**
* Reads the expression, evaluates the expression, and outputs it in a loop
*
* @param exp: an expression the user inputs
*
* @return: output of the infix expression
*
*/
void rep(char *exp) {

	parseError = PARSE_NONE;

	tree_node_t *parseTree = make_parse_tree(exp);

	if (parseError != PARSE_NONE) { //if there's an error while parsing expression

		parse_error_message(parseError);

		cleanup_tree(parseTree); //deallocates the tree and nodes

	} else {

		evalError = EVAL_NONE; //setting eval error to none everytime the loop occurs

		int result = eval_tree(parseTree);

		if (evalError != EVAL_NONE) { //if there are errors, error message will pop up

			eval_error_message(evalError);

			cleanup_tree(parseTree); //deallocates the tree and nodes

		} else if (parseError != PARSE_NONE) { //parse error only used to handle invalid assignment

			parse_error_message(parseError); 

			cleanup_tree(parseTree);

		} else { //if no errors, normal output will occur

			print_infix(parseTree);

			printf(" = %d\n", result); //results come after the = sign

			cleanup_tree(parseTree); //deallocates the tree and nodes

		}

	}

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
* Parsing the stack to build a parse tree
*
* @param stack: a stack of tokens that will be parsed
*
* @return: the root of parse tree
*
*/
tree_node_t *parse(stack_t *stack) {

	if (empty_stack(stack)) { //parse is called with recursion, so it should be checked

		parseError = TOO_FEW_TOKENS;

		return NULL; //when returned null, it will catch error of not enough token

	}

	char *tokenParse = top(stack); //root of the stack

	pop(stack); //must remove token in the stack

	op_type_t opParse = op_check(tokenParse);

	if (opParse != NO_OP && opParse != Q_OP) {

		tree_node_t *rightNode = parse(stack);

		tree_node_t *leftNode = parse(stack);

		if (rightNode == NULL || leftNode == NULL) {

			cleanup_tree(rightNode);

			cleanup_tree(leftNode);

			return NULL; //terminates the parsing phase

		}

		return make_interior(opParse, tokenParse, leftNode, rightNode);

	} else if (opParse == Q_OP) { // ternary operation: a ? b : c

		tree_node_t *falseNode = parse(stack); //a expression

		tree_node_t *trueNode = parse(stack); //c expression, true

		tree_node_t *testNode = parse(stack); //b expression, false

		if (testNode == NULL || trueNode == NULL || falseNode == NULL) {

			cleanup_tree(falseNode);

			cleanup_tree(trueNode);

			cleanup_tree(testNode);

			return NULL; //terminates the parsing phase

		}

		tree_node_t *altNode = make_interior(ALT_OP, ":", trueNode, falseNode); //alternative node that represents right field of ternary node

		tree_node_t *ternaryNode = make_interior(Q_OP, Q_OP_STR, testNode, altNode); //sets alternative node as the right node of ternary node

		return ternaryNode;

	} else {  //if token isn't an operation, token is a decimal integer, symbol, or literal

		exp_type_t expNode;

		if (tokenParse[0] == '-') {

			parseError = ILLEGAL_TOKEN;

		}

		if (isdigit(tokenParse[0])) {

			for (int i = 1; tokenParse[i] != '\0'; i++) { //loop for each characer

				if (!isdigit(tokenParse[i])) { //if there's non-digit char, then it's not an integer

		    		parseError = ILLEGAL_TOKEN;

				}

			}
			
    		expNode = INTEGER;

		} else if (isalpha(tokenParse[0])) {

			for (int i = 1; tokenParse[i] != '\0'; i++) { //loop for each character

					if (!isalnum(tokenParse[i])) { //checks the symbol with alphanumeric characters

						parseError = ILLEGAL_TOKEN;

					}

			}

			expNode = SYMBOL;

		}

		if (parseError == ILLEGAL_TOKEN) {

			return NULL; //if token is illegal

		}

		return make_leaf(expNode, tokenParse);

	}

	evalError = ILLEGAL_TOKEN;

	return NULL;

}

/**
* Builds the parse tree from building a stack
*
* @param expr: an expression as a C string inputted by the user
*
* @return: root of an parse tree
*
*/
tree_node_t *make_parse_tree(char *expr) {

	stack_t *stackParse = make_stack(); //builds a stack

	char *tokenParse = strtok(expr, " ");

	while (tokenParse) { //iterates each token and pushing it into the stack

		push(stackParse, tokenParse);

		tokenParse = strtok(NULL, " ");

	}

	tree_node_t *rootParse = parse(stackParse); //parse function used later

	if (rootParse == NULL) {

		if (parseError == TOO_FEW_TOKENS) {

			free_stack(stackParse);

			return NULL;

		}

	}

	if (!empty_stack(stackParse)) { //checks if stack is not empty and see if there's too many tokens

		parseError = TOO_MANY_TOKENS; //too many tokens to be parsed

		free_stack(stackParse);

		return NULL;

	}

	free_stack(stackParse);

	return rootParse;

}

/**
* Evaluates the parse tree and gets the result
*
* @param node: tree_node_t object of the node that's in the parse tree
*
* @return: an integer result that's evaluated
*
*/
int eval_tree(tree_node_t *node) {

	if (node == NULL) {

		evalError = MISSING_LVALUE; //when a node is missing

		return 0;

	}

	if (node->type == LEAF) {

		leaf_node_t *leafNode = (leaf_node_t *)node->node;

		if (leafNode->exp_type == INTEGER) {

			char *ptr = NULL;

			int leafVal = strtol(node->token, &ptr, 10); //extracts string token into an integer

			if (*ptr != '\0') { //used to check if this integer is valid or not

				evalError = INVALID_LVALUE;

				return 0;

			}

			return leafVal;

		} else if (leafNode->exp_type == SYMBOL) {

			symbol_t *symbolVal = lookup_table(node->token);

			if (symbolVal == NULL) {

				evalError = UNDEFINED_SYMBOL; //symbol is undefined

				return 0;

			}

			return symbolVal->val;

		}

	} else if (node->type == INTERIOR) {

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		tree_node_t *leftNode = interiorNode->left; //left node

		tree_node_t *rightNode = interiorNode->right; //right node

		if (interiorNode->op != ASSIGN_OP && interiorNode->op != Q_OP) { //only of operator is not assignment or ternary

			int leftVal = eval_tree(leftNode); //value of left node

			int rightVal = eval_tree(rightNode); //value of right node

			if (interiorNode->op == ADD_OP) {

				return leftVal + rightVal;

			} else if (interiorNode->op == SUB_OP) {

				return leftVal - rightVal;

			} else if (interiorNode->op == MUL_OP) {

				return leftVal * rightVal;

			} else if (interiorNode->op == DIV_OP) {

				if (rightVal == 0) { //if rightVal is 0, it means division by 0

					evalError = DIVISION_BY_ZERO;

					return 0;

				}

				return leftVal / rightVal;

			} else if (interiorNode->op == MOD_OP) {

				if (rightVal == 0) { //if rightval is 0, it means modulus by 0

					evalError = INVALID_MODULUS;

					return 0;

				}

				return leftVal % rightVal;

			}

		} else {

			if (interiorNode->op == ASSIGN_OP) {

				leaf_node_t *leftType = (leaf_node_t *)leftNode->node; //added individual variable to make it easier to read

				if (leftType->exp_type != SYMBOL) { //left node must be symbol for assignment

					parseError = INVALID_ASSIGNMENT;

					return 0;

				}

				char *varName = leftNode->token;

				symbol_t *sym = lookup_table(varName); //symbol name

				int val = eval_tree(rightNode); //value the user assigns for the symbol

				if (sym == NULL) {

					sym = create_symbol(varName, val);

					if (sym == NULL) {

						evalError = SYMTAB_FULL; //if there's no room in symbol table

						return 0;

					}

				}

				sym->val = val;

				return val;

			} else if (interiorNode->op == Q_OP) { //ternary operation

				int conditionVal = eval_tree(leftNode);

				tree_node_t *altNode = rightNode;

				interior_node_t *altVal = (interior_node_t *)altNode->node;

				if (conditionVal) {

					return eval_tree(altVal->left); //true condition of ternary operation

				} else {

					return eval_tree(altVal->right); //false condition of ternary operation

				}

			}

		}

	} else {

		evalError = UNKNOWN_EXP_TYPE; //if it isn't leaf or interior, then unknown expression type gets thrown

		return 0;

	}

	return 0;

}

/**
* Outputs the infix expression from the tree including the parentheses
*
* @param node: tree_node_t object of the tree
*
* @return: the output of the infix including parentheses
*
*/
void print_infix(tree_node_t *node) {

	//example: "a" "b" "+" "c" "*" "7" "+" =  (((a+b)*c)+7)

	if (node->type == LEAF) { //either integer or symbol

		printf("%s", node->token);

	} else if (node->type == INTERIOR) { //operations like +, -, /, *

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		printf("(");

		print_infix(interiorNode->left); //left node recursive call

		printf("%s", node->token);

		print_infix(interiorNode->right); //right node recursive call

		printf(")");

	}

}

/**
* Deallocates the dynamic memory of the expression tree
*
* @param node: tree_node_t object of the current node
*
* @return: free dynamic memory of the tree
*
*/
void cleanup_tree(tree_node_t * node) {

	if (node == NULL) { //to only check if node is null, otherwise no point deallocating it

		return;

	}

	if (node->type == LEAF) {

		leaf_node_t *leafNode = (leaf_node_t *)node->node; //only deallocates the leaf node since it only has node in the struct

		free(leafNode);

	} else if (node->type == INTERIOR) { //interior has two node childs

		interior_node_t *interiorNode = (interior_node_t *)node->node;

		cleanup_tree(interiorNode->left); //recursively call for freeing left child

		cleanup_tree(interiorNode->right); //recursively call for freeing right child

		free(interiorNode);

	}

	free(node);

//	free(node->node);

}
