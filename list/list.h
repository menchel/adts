#ifndef LIST_H
#define LIST_H

/*

List doesn't manage the memory of the data it holds.
The user is responsible for allocating and freeing memory for the data.
The list only manages the memory for its nodes.
(thus possible to enter &10 into the list, but not possible to enter 10 directly)

*/
// Linked list implementation
typedef struct Node 
{
    void* data;
    struct Node* next;
} Node;

typedef struct List 
{
    Node* head;
    Node* tail;
    int size;
} List;

typedef enum {
    LIST_SUCCESS,
    LIST_ERROR,
    LIST_OUT_OF_BOUNDS
} ListResult;

// functions
// returns either Result or data, depending on the function

// create a new list and return a pointer to it
List* create();
// destroy the list and free all memory
ListResult destroy(List* list);
// return the size of the list
int size(List* list);
// add a new node to the end of the list
ListResult push_back(List* list, void* data);
// add a new node to the front of the list
ListResult push_front(List* list, void* data);
// remove the last node from the list
ListResult pop_back(List* list);
// remove the first node from the list
ListResult pop_front(List* list);
// return the data at the specified index
void* at(List* list, int index);
// return the data at the front of the list
void* front(List* list);
// return the data at the back of the list
void* back(List* list);
// check if the list is empty
int empty(List* list);
// clear the list and free all memory
ListResult clear(List* list);
// find the first occurrence of the specified data and return its index
int find(List* list, void* data, int (*compare)(void*, void*)); 
// insert a new node at the specified index
ListResult insertList(List* list, int index, void* data);
// remove the node at the specified index
ListResult removeList(List* list, int index);

#endif // LIST_H