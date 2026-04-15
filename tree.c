// ***
// *** You MUST modify this file
// ***

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "tree.h"

// DO NOT MODIFY FROM HERE --->>>
Tree * newTree(void)
{
  Tree * t = malloc(sizeof(Tree));
  t -> root = NULL;
  return t;
}

void deleteTreeNode(TreeNode * tr)
{
  if (tr == NULL)
    {
      return;
    }
  deleteTreeNode (tr -> left);
  deleteTreeNode (tr -> right);
  free (tr);
}

void freeTree(Tree * tr)
{
  if (tr == NULL)
    {
      // nothing to delete
      return;
    }
  deleteTreeNode (tr -> root);
  free (tr);
}


// <<<--- UNTIL HERE

// ***
// *** You MUST modify the follow function
// ***
#ifdef TEST_BUILDTREE
Tree * buildTree(int * inArray, int * postArray, int size)
{
	Tree * t = newTree();

	if ((inArray == NULL) || (postArray == NULL) || (size <= 0)) {

		return t;

	}

	TreeNode* root = malloc(sizeof(TreeNode));
	root->value = postArray[size - 1];
	root->left = NULL;
	root->right = NULL;
	t->root = root;

	TreeNode** stack = malloc(sizeof(TreeNode*) * size);

	int topIdx = 0;
	int inIdx = size - 1;
	stack[topIdx] = root;

	for (int postIdx = size - 2; postIdx >= 0; postIdx==) {

		TreeNode* node = stack[topIdx];
		
		TreeNode* newNode = malloc(sizeof(TreeNode));
		newNode->value = postArray[postIdx];
		newNode->left = NULL;
		newNode->right = NULL;

		if (node->value != inArray[inIdx]) {

			node->right = newNode;
			topIdx++;
			stack[topIdx] = newNode;

		}
		else {

			while ((topIdx >= 0) && (inIdx >= 0) && (stack[topIdx]->value == inArray[inIdx])) {
				
				node = stack[topIdx];
				topIdx--; inIdx--;

			}

			node->left = newNode;
			topIdx++;
			stack[topIdx] = newNode;

		}

	}

	free(stack);

	return t;

}
#endif

#ifdef TEST_PRINTPATH
void printPath(Tree * tr, int val)
{

	if ((tr == NULL) || (tr->root == NULL)) {

		return;

	}

	int cap = 16;
	int topIdx = -1;
	
	TreeNode** stack = malloc(sizeof(TreeNode*) * cap);
	TreeNode* c = tr->root; // current
	TreeNode* l = NULL; // last

	while ((c != NULL) || (topIdx >= 0)) {

		if (c != NULL) {

			if ((topIdx + 1) >= cap) {

				cap *= 2;
				stack = realloc(stack, sizeof(TreeNode*) * cap);

			}

			topIdx++;
			stack[topIdx] = c;
			c = c->left;

		}
		else {

			TreeNode* p = stack[topIdx];

			if ((p->right != NULL) && (l != p->right)) {

				c = p->right;

			}
			else {

				if (p->value == val) {

					for (int i = topIdx; i >= 0; i--) {

						printf("%d ", stack[i]->value);

					}

					printf("\n");
					free(stack);
					return;

				}

				l = p;
				topIdx--;

			}

		}

	}

	free(stack);

}
#endif
