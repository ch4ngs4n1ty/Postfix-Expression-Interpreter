//
// file: symtab.c
// description: builds a dynamic symbol table including symbols and integers as values from the user-inputted file
//
// @author: Ethan Chang
//

#include <stdio.h>

#include <string.h>

#include <stdlib.h>

#include "symtab.h"

static symbol_t *symb_tbl = NULL; //global symbol table first sets as NULL

/**
* Creates a symbol table while reading the file
*
* @param filename: the name of the file
*
* @return: symbol table containing symbols and values
*
*/
void build_table(char *filename) {

	FILE *file = fopen(filename, "r"); //opens the file the user inputs

	if (file == NULL) {

		perror(filename);

		exit(EXIT_FAILURE);

	}

	char nameVar[BUFLEN]; //variable name

	int valVar; //variable value

	while (fscanf(file, "%s", nameVar) == 1) {

		if (nameVar[0] == '#') {

		        char temp[BUFLEN];

		        fgets(temp, sizeof(temp), file);

		        continue;

		}

		if (fscanf(file, "%d", &valVar) == 1) {

		        symbol_t *new_symbol = create_symbol(nameVar, valVar);

			new_symbol->next = symb_tbl;

		        symb_tbl = new_symbol;

		}

  	}

	fclose(file);

}

/**
*
*
*
*
*
*/
void dump_table(void) {

	printf("SYMBOL TABLE:\n");

	symbol_t *curSymbl = symb_tbl;

	while (curSymbl != NULL) {

		printf("\tName: %s, Value: %d\n", curSymbl->var_name, curSymbl->val);

		curSymbl = curSymbl->next;

	}

}

/**
*
*
*
*
*
*
*/
symbol_t *lookup_table(char *variable) {

	symbol_t *curVariable = symb_tbl;

	while (curVariable != NULL) {

		if (strcmp(curVariable->var_name, variable) == 0) {

			return curVariable;

		}

		curVariable = curVariable->next;

	}

	return NULL; //when the variable is not in the table

}


/**
* Creates symbols for the symbol table
*
* @param name:
* @param val:
*
* @return: created symbols for the table
*
*/
symbol_t *create_symbol(char *name, int val) {

	symbol_t *symbol;

	symbol = (symbol_t *)malloc(sizeof(symbol_t));

	symbol->var_name = (char *)malloc(strlen(name) + 1); //plus 1 because it represents null terminator as string

	strcpy(symbol->var_name , name);

	symbol->val = val;

	return (symbol);

}

/**
*
*
*
*
*
*/
void free_table(void) {

	symbol_t *curTable = symb_tbl;

	while (curTable != NULL) {

		symbol_t *nextTable = curTable->next;

		free(curTable->var_name);

		free(curTable);

		curTable = nextTable;

	}

	symb_tbl = NULL;

}








