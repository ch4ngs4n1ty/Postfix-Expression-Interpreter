//
// file: tree_node.c
// description:
//
// @author: Ethan Chang
//
//

#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "tree_node.h"


/**
*
*
*
*
*
*/
tree_node_t *make_interior(op_type_t op, char *token, tree_node_t *left, tree_node_t *right) {

	tree_node_t *node = (tree_node_t *)malloc(sizeof(tree_node_t));

	node->type = INTERIOR; //set the node as INTERIOR

	node->token = stdup(token); //duplicating the string

	interior_node_t *nodeInterior = (interior_node_t *)malloc(sizeof(interior_node_t));

	nodeInterior->op = op;

	nodeInterior->left = left;

	nodeInterior->right = right;

	node->node = (void *)nodeInterior;

	return node;

}


/**
*
*
*
*
*
*/
tree_node_t *make_leaf(exp_type_t exp_type, char *token) {

	tree_node_t *node = (tree_node_t *)malloc(sizeof(tree_node_t));

	node->type = LEAF;

	node->token = stdup(token);

	leaf_node_t *nodeLeaf = (leaf_node_t *)malloc(sizeof(leaf_node_t));

	nodeLeaf->exp_type = exp_type;

	node->node = (void*)nodeLeaf;

	return node;

}
