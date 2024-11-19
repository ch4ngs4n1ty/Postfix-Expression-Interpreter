//
// file: interp.c
// description: main file that opens the file, build symbol table, takes user inputs, parse expressions, evaluate, and print the postfix of the expression.
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "stack.h"

#include "symtab.h"

#include "tree_node.h"

#include "parser.h"

#define MAX_BUFFER 256

void rep(char *exp); //skeleton of read eval loop

/**
* Enters a read-eval-print loop and will ask the user for an expression
* Calls the rep() function to read each expression, evaluate it, and then print the infix
*
* @return: print infix of the expression
*
*/
void read_eval_print() {

	char user_input[MAX_BUFFER]; //user input buffer

	printf("Enter postfix expressions (CTRL-D to exit):\n");

	while (printf("> "), fgets(user_input, sizeof(user_input), stdin) != NULL) { //everytime the user does standard input, the "> " will be printed before picking up user_input

		char *newline = strchr(user_input, '\n'); // '\n' means when the user clicks enter on the keyboard

		if (newline != NULL) {

			*newline = '\0'; //when the user clicks enter on keyboard, you can null terminate the entire expression

		}

		char *hashtag = strchr(user_input, '#');

		if (hashtag != NULL) {

			*hashtag = '\0'; //null terminates the hashtag when user inputs hashtag in the stdin

		}

		if (strlen(user_input) == 0) {

			continue; //if no input, it continues the loop

		}

		rep(user_input); //calls the read, evaluate, print function

	}

	printf(" <-- user entered CTRL-D\n");

}

/**
* Main function of the interp.c file
*
* Uses functions from different files
*
* @param argc: number of arguements in command line
*
* @param argv: array of strings that are command arguments
*
* @return: EXIT_SUCCESS when program sucessfully compiles and executes
*
*/
int main(int argc, char *argv[]) {

	if (argc >  2) { //argc must be less than 2 or error will be occur

		fprintf(stderr, "Usage: interp [sym-table]\n");

		return EXIT_FAILURE;

	}

	char *filename = argv[1];

	build_table(filename);

	dump_table(); //outputs the beginning symbol table

	read_eval_print();

	dump_table(); //outputs the final symbol table

	free_table();

	return EXIT_SUCCESS;


}
