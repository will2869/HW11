// ***
// *** You MUST modify this file
// ***

#include "list.h"

/** INTERFACE FUNCTIONS **/

PathLL* buildPaths() {
    PathLL* retval = malloc(sizeof(PathLL));
    retval->head = NULL;
    return retval;
}

// Read the comments in list.h to understand what you need to implement
// for each function.
// Remember to check for memory leak.

void freePaths(PathLL* p) {
    // Remove all nodes from a linked list, deallocate the PathLL structure.
    // TODO

	PathNode* c = p->head;

	while (c != NULL) {
		PathNode* next = c->next;
		freeNode(c);
		c = next;
	}

	free(p);
}

PathNode* buildNode(char* path) {
    // Allocate a new PathNode with path as its data, return the address.

    // WARNING: don't forget to use strcpy to copy path into the new node.
    // Don't just set them equal, otherwise if the input path changes the node
    // will have the wrong path.

    // TODO

	PathNode* node = malloc(sizeof(PathNode));

	node->path = malloc((strlen(path) + 1) * sizeof(char));

	strcpy(node->path, path);
	
	node->next = NULL;

	return node;
}

void freeNode(PathNode* p) {
    // Deallocate a pathNode
    // TODO

	free(p->path);
	free(p);

}

bool addNode(PathLL* paths, char* path) {
    // Add a path to the list of paths
    // TODO

	PathNode* newNode = buildNode(path);

	PathNode* p = NULL;
	PathNode* c = paths->head;

	while (c != NULL) {
		
		int nLen = strlen(newNode->path);
		int cLen = strlen(c->path);
		int insBefore = 0;

		if (nLen < cLen) {
			insBefore = 1;
		}
		else if (nLen == cLen) {
			int nTurns = 0;
			int cTurns = 0;
			int i;

			for (i = 1; newNode->path[i] != '\0'; i++) {
				if (newNode->path[i] != newNode->path[i-1]) {
					nTurns++;
				}
			}

			for (i = 1; c->path[i] != '\0'; i++) {
				if (c->path[i] != c->path[i-1]) {
					cTurns++;
				}
			}

			if (nTurns < cTurns) {
				insBefore = 1;
			}
			else if (nTurns == cTurns) {
				if (strcmp(newNode->path, c->path) < 0) {
					insBefore = 1;
				}
			}
		}

		if (insBefore) {
			break;
		}

		p = c;
		c = c->next;
	}

	if (p == NULL) {
		newNode->next = paths->head;
		paths->head = newNode;
	}
	else {
		newNode->next = c;
		p->next = newNode;
	}

    	return true;

}

bool removeNode(PathLL* paths, char* path) {
    // Remove a node from the list with the specified path
    // TODO
	
	PathNode* p = NULL;
	PathNode* c = paths->head;

	while (c != NULL) {
		if (strcmp(c->path, path) == 0) {
			if (p == NULL) {
				paths->head = c->next;
			}
			else {
				p->next = c->next;
			}

			freeNode(c);
			return true;
		}
		p = c;
		c = c->next;
	}

	return false;

}

bool containsNode(PathLL* paths, char* path) {
    // Return true if path exists in the list
    // TODO

	PathNode* c = paths->head;

	while (c != NULL) {
		if (strcmp(c->path, path) == 0) {
			return true;
		}
		c = c->next;
	}

	return false;

}

void printPaths(PathLL* paths, FILE* fptr) {
    PathNode* curr = paths->head;
    int i = 0;
    while (curr != NULL) {
        fprintf(fptr, "Path %2d: %s\n", i, curr->path);
        i++;
        curr = curr->next;
    }
}
