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

	if (filename == NULL) { //if there's no filename, an empty table will be built

		symb_tbl = NULL;

		return;

	}

	FILE *file = fopen(filename, "r"); //opens the file the user inputs

	if (file == NULL) { //if file can't be opened, then the error occurs

		fprintf(stderr, "error while reading the symbolt table file given on the command line");

		exit(EXIT_FAILURE);

	}

	char nameVar[BUFLEN]; //variable name

	int valVar; //variable value

	while (fscanf(file, "%s", nameVar) == 1) { //reading name of the symbols first


		if (nameVar[0] == '#') { //if there is # in line, it will be skipped and continues the loop

		        char temp[BUFLEN]; //temporary buffer

		        fgets(temp, sizeof(temp), file); //fgets() function used to skip the line

		        continue;

		}


		if (fscanf(file, "%d", &valVar) == 1) { //reading integers of the values next

			create_symbol(nameVar, valVar);
		        //symbol_t *newSymbol = create_symbol(nameVar, valVar); //symbol and value being created as a symbol and added to the table

			//newSymbol->next = symb_tbl; //next symbol will be NULL;

		        //symb_tbl = newSymbol;

		}

  	}

	fclose(file);

}

/**
* Outputs the symbol table including variable name and variable value
*
* @return: printed symbol table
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
* Uses the variable name and returns it with symbol_t object
*
* @variable: name of the variable
*
* @return: symbol_t object of the variable, if not found, then it returns NULL
*
*/
symbol_t *lookup_table(char *variable) {

	symbol_t *curSymbol = symb_tbl;

	while (curSymbol != NULL) {

		if (strcmp(curSymbol->var_name, variable) == 0) {

			return curSymbol;

		}

		curSymbol = curSymbol->next;

	}

	return NULL; //when the variable is not in the table

}


/**
* Creates symbols for the symbol table
*
* @param name: name of the variable
*
* @param val: value of the variable
*
* @return: created symbol_t object for the table
*
*/
symbol_t *create_symbol(char *name, int val) {

	symbol_t *existSymbol = lookup_table(name);

	if (existSymbol != NULL) {

		return existSymbol;

	}

	symbol_t *newSymbol = (symbol_t *)malloc(sizeof(symbol_t));

	newSymbol->var_name = (char *)malloc(strlen(name) + 1); //plus 1 because it represents null terminator as string

	strcpy(newSymbol->var_name , name); //copying one string into another so it can be transferable to the symbol table

	newSymbol->val = val;

	newSymbol->next = symb_tbl;

	symb_tbl = newSymbol;

	return (newSymbol);

}

/**
* Deallocates the whole symbol table and each symbol
*
* @return: deallocated symbol table
*
*/
void free_table(void) {

	symbol_t *curTable = symb_tbl;

	while (curTable != NULL) {

		symbol_t *nextTable = curTable->next;

		free(curTable->var_name); //frees the variable name

		free(curTable); //frees the symbol_t object of the variable

		curTable = nextTable;

	}

	symb_tbl = NULL;

}








