#include "binary_trees.h"

/**
 * tree_size - Counts the nodes of a binary tree
 * @tree: Pointer to the root node
 *
 * Return: Number of nodes, 0 if tree is NULL
 */
static size_t tree_size(const heap_t *tree)
{
	if (!tree)
		return (0);
	return (1 + tree_size(tree->left) + tree_size(tree->right));
}

/**
 * get_node - Gets the node at a given level-order index (1-based)
 * @root: Pointer to the root node
 * @index: Level-order index of the wanted node
 *
 * Return: Pointer to the node, NULL if not found
 */
static heap_t *get_node(heap_t *root, size_t index)
{
	size_t mask = 1;

	while ((mask << 1) <= index)
		mask <<= 1;
	mask >>= 1;
	while (root && mask)
	{
		if (index & mask)
			root = root->right;
		else
			root = root->left;
		mask >>= 1;
	}
	return (root);
}

/**
 * sift_down - Restores the Max Heap property from a node downward
 * @node: Pointer to the starting node
 */
static void sift_down(heap_t *node)
{
	heap_t *max;
	int tmp;

	while (node)
	{
		max = node;
		if (node->left && node->left->n > max->n)
			max = node->left;
		if (node->right && node->right->n > max->n)
			max = node->right;
		if (max == node)
			break;
		tmp = node->n;
		node->n = max->n;
		max->n = tmp;
		node = max;
	}
}

/**
 * heap_extract - Extracts the root node of a Max Binary Heap
 * @root: Double pointer to the root node of the heap
 *
 * Return: Value stored in the root node, 0 on failure
 */
int heap_extract(heap_t **root)
{
	heap_t *last;
	size_t size;
	int value;

	if (!root || !*root)
		return (0);
	value = (*root)->n;
	size = tree_size(*root);
	if (size == 1)
	{
		free(*root);
		*root = NULL;
		return (value);
	}
	last = get_node(*root, size);
	if (!last || !last->parent)
		return (0);
	(*root)->n = last->n;
	if (last->parent->left == last)
		last->parent->left = NULL;
	else
		last->parent->right = NULL;
	free(last);
	sift_down(*root);
	return (value);
}
