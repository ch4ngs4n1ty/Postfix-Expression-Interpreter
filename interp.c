//
// file:
// description:
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "stack.h"

#include "symtab.h"


void read_eval_print() {

	char input[100];

	printf("Enter postfix expressions (CTRL-D to exit):\n");

	while (1) {

		printf("> ");

		if (!fgets(input, sizeof(input), stdin)) {

			break; //it will stop when user types CTRL-D

		}

		printf("%s", input);

	}

}



int main(int argc, char *argv[]) {

	if (argc != 2) {

		fprintf(stderr, "Usage: interp [sym-table]\n");

		return EXIT_FAILURE;

	}

//	printf("%s", argv[1]);

	char *filename = argv[1];

//	printf("%s", filename);

	build_table(filename);

	dump_table();

	read_eval_print();


	return EXIT_SUCCESS;


}
