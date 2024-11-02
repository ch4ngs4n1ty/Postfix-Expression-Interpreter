//
// file: symtab.c
// description:
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <string.h>

#include <stdlib.h>

#include "symtab.h"

symbol_t *symb_tbl = NULL;

void build_table(char *filename) {

	FILE *file;

	file = fopen(filename, "r"); //opens the file the user inputs

	if (file == NULL) {

		perror(filename);

		exit(EXIT_FAILURE);

	}


	char typeVar[BUFLEN]; //variable type

	char nameVar[BUFLEN]; //variable name

	int valVar; //variable value

	while (fscanf(file, "%s %s %d", typeVar, nameVar, valVar) == 3) {


		//use creeate symbol here


	}

}

symbol_t *create_symbol(char *name, int val) {



}

