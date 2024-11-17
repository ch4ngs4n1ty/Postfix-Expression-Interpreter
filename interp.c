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

#include "tree_node.h"

#include "parser.h"

void rep(char *exp); //skeleton of read eval loop

/**
*
*
*
*
*
*/
void read_eval_print() {

	char input[100];

	printf("Enter postfix expressions (CTRL-D to exit):\n");


	while (printf("> "), fgets(input, sizeof(input), stdin) != NULL) {

		int i = 0;

		while (input[i] != '\0') {

			if (input[i] == '\n') {

				input[i] = '\0';

				break;
			}

		        i++;

        	}

		char *hashtag = strchr(input, '#');

		if (hashtag != NULL) {

			*hashtag = '\0';

		}

		if (strlen(input) == 0) {

			continue;

		}

		rep(input);

/*
		char *varName = strtok(input, " ");


		while (varName != NULL) {

			symbol_t *value = lookup_table(varName);

			if (value != NULL) {

				printf("%s = %d\n", varName, value->val);

			} else {

				printf("Undefined symbol!\n");

			}

			varName = strtok(NULL, " ");

		}

*/

	}

	printf(" <-- user entered CTRL-D\n");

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

	dump_table();

	return EXIT_SUCCESS;


}
