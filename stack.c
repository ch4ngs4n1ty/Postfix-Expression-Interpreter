//
// file: stack.c
//
// @author: Ethan Chang
//

#include <stdio.h>

#include "stack.h"

/**
* Creates a new stack
*
*
*/
stack_t *make_stack(void) {

	stack_t *stack;

	*stack= (stack_t *)malloc(sizeof(stack_t);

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

	stack_node_t node;

	node = (stack_node_t)malloc(sizeof(stack_node_t);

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

	free(stack);

	stack->next->data = stack->top->data;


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






}


