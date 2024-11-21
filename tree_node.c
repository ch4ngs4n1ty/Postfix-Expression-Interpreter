//
// file: tree_node.c
// description: implementation of the tree node data types that can either be interior or symbol
//
// @author: Ethan Chang
//
//

#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "tree_node.h"

/**
* Builds an interior node with memory allocation.
*
* @param op: the operation of the node
*
* @param token: the token of the node
*
* @param left: pointer of the left child of the node
*
* @param right: pointer of the right child of the node
*
* @return: an Interior node but NULL if error
*
*/
tree_node_t *make_interior(op_type_t op, char *token, tree_node_t *left, tree_node_t *right) {

	tree_node_t *node = (tree_node_t *)malloc(sizeof(tree_node_t));

	if (node == NULL) { //if node is null, it returns NULL
			
        return NULL;
    
	}

	node->type = INTERIOR; //set the node as INTERIOR

	node->token = token; // set token to the node

	interior_node_t *nodeInterior = (interior_node_t *)malloc(sizeof(interior_node_t));

	if (nodeInterior == NULL) {

    	free(node); //must deallocate node if nodeInterior fails to make memory allocation
        
		return NULL;

    }

	nodeInterior->op = op;

	nodeInterior->left = left;

	nodeInterior->right = right;

	node->node = (void *)nodeInterior;

	return node;

}

/**
* Builds a leaf node with memory allocation
*
* @param exp_type: operation type, will either be an integer or symbol
*
* @param token: the token of the node
*
* @return: a Leaf node but NULL if error
*
*/
tree_node_t *make_leaf(exp_type_t exp_type, char *token) {

	tree_node_t *node = (tree_node_t *)malloc(sizeof(tree_node_t));

	if (node == NULL) { //if node is null, it returns NULL
			
    	return NULL;
    
	}

	node->type = LEAF; //set node type to LEAF

	node->token = token; //set token to node

	leaf_node_t *nodeLeaf = (leaf_node_t *)malloc(sizeof(leaf_node_t));

	if (nodeLeaf == NULL) {

    	free(node); //must deallocate node if nodeLeaf fails to make memory allocation
        
		return NULL;

    }

	nodeLeaf->exp_type = exp_type;

	node->node = (void*)nodeLeaf;

	return node;

}
