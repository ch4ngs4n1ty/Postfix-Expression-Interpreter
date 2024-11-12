//
// file:
// description:
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <stdlib.h>

#include "stack.h"

#include "symtab.h"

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

	char postExp[100];

	printf("Enter postfix expressions (CTRL-D to exit): ");

	while (fgets(postExp, sizeof(postExp), stdin) != NULL) {


	}


	return EXIT_SUCCESS;


}
