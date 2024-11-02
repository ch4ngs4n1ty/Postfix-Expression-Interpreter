//
// file: stack.c
// description:
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <stdlib.h>

#include "stack.h"

/**
* Creates a new stack
*
*
*/
stack_t *make_stack(void) {

	stack_t	*stack;

	stack = (stack_t *)malloc(sizeof(stack_t));

	stack->top = NULL;

	return (stack);

}

/**
* Appends a new node into the stack
*
* @param stack: pointer to the stack
* @param data: the token string
*/
void push(stack_t *stack, void *data) {

	stack_node_t *node;

	node = (stack_node_t *)malloc(sizeof(stack_node_t));

	node->data = data;

	node->next = stack->top;

	stack->top = node;

}

/**
* Gets the top stack data
*
*
*
*
*/
void *top(stack_t *stack) {

	if (empty_stack(stack)) {

		exit(EXIT_FAILURE);

	}

	return (stack->top->data);

}


/**
* Removes the top of the stack
*
*
*
*/
void pop(stack_t *stack) {

	if (empty_stack(stack)) {

		exit(EXIT_FAILURE);

	}

	stack_node_t *tmp = stack->top;

	stack->top  = stack->top->next;

	free(tmp);

}

/**
* Checks to see if the stack is empty or not
*
* @param stack: pointer to the stack
*
*/
int empty_stack(stack_t *stack) {

	return(stack->top == NULL);

}


/**
*
*
*
*
*/
void free_stack(stack_t *stack) {

	stack_node_t *current_node = stack->top; //set the node to top first

	while (current_node != NULL) { //interates the whole stack and deallocating them

		stack_node_t *next = current_node->next;

		free(current_node);

		current_node = next;

	}

	free(stack);

}


