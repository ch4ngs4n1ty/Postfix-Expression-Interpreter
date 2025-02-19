//
// file: stack.c
// description: builds a dynamic memory stack using a linked list, holding tokenized elements
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <stdlib.h>

#include "stack.h"

/**
* Creates a new stack
*
* @return: a new created stack
*/
stack_t *make_stack(void) {

	stack_t	*stack = (stack_t *)malloc(sizeof(stack_t)); //memory allocation of the stack

	stack->top = NULL; //always start with NULL

	return (stack);

}

/**
* Appends a new node into the stack
*
* @param stack: pointer to the stack
* @param data: the token string
*
* @return: push a new node inside the stack
*
*/
void push(stack_t *stack, void *data) {

	stack_node_t *newNode = (stack_node_t *)malloc(sizeof(stack_node_t));

	newNode->data = data; //set new node data

	newNode->next = stack->top; //set new next node as the top

	stack->top = newNode; //new node represents the top

}

/**
* Gets the top stack data
*
* @param stack: pointer to the stack
*
* @return: the top element of the stack
*
*/
void *top(stack_t *stack) {

	if (empty_stack(stack)) { //if stack is empty, it exits with failure

		fprintf(stderr, "attempt to retrieve the top of an empty stack\n");

		exit(EXIT_FAILURE);

	}

	return (stack->top->data);

}

/**
* Removes the top of the stack
*
* @param stack: pointer to the stack
*
* @return: the removed element of the stack
*
*/
void pop(stack_t *stack) {

	if (empty_stack(stack)) { //if stack is empty, it exits with failure

		fprintf(stderr, "attempt to pop from an empty stack");

		exit(EXIT_FAILURE);

	}

	stack_node_t *tmpNode = stack->top; //temporary node which is the top

	stack->top  = stack->top->next; //the next node will become the top

	free(tmpNode); //deallocates the memory of the node that's being removed

}

/**
* Checks to see if the stack is empty or not
*
* @param stack: pointer to the stack
*
* @return: 1 if the stack is empty, 0 if the stack is not empty
*
*/
int empty_stack(stack_t *stack) {

	return(stack->top == NULL);

}

/**
* Deallocates the memory of the stack
*
* @param stack: pointer to the stack
*
* @return: deallocates entire stack
*
*/
void free_stack(stack_t *stack) {

	stack_node_t *curNode = stack->top; //set the node to top first

	while (curNode != NULL) { //iterates the whole stack and deallocating them

		stack_node_t *nextNode = curNode->next;

		free(curNode); //deallocates the current node before getting the next node

		curNode = nextNode;

	}

	free(stack);

}


