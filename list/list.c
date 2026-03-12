#include "list.h"
#include <stdlib.h>

List* create()
{
    List* listAttempt = (List*)malloc(sizeof(List));
    if (listAttempt == NULL) 
    {
        return NULL;
    }
    listAttempt->head = NULL;
    listAttempt->tail = NULL;
    listAttempt->size = 0;
    return listAttempt;
}
ListResult destroy(List* list)
{
    if (list == NULL) 
    {
        return LIST_ERROR;
    }
    clear(list);
    free(list);
    return LIST_SUCCESS;
}
int size(List* list)
{
    if (list == NULL) 
    {
        return -1;
    }
    return list->size;
}
ListResult push_back(List* list, void* data)
{
    if (list == NULL) 
    {
        return LIST_ERROR;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) 
    {
        return LIST_ERROR;
    }
    newNode->data = data;
    newNode->next = NULL;
    if (list->tail != NULL) 
    {
        list->tail->next = newNode;
    }
    list->tail = newNode;
    if (list->head == NULL) 
    {
        list->head = newNode;
    }
    list->size++;
    return LIST_SUCCESS;
}
ListResult push_front(List* list, void* data)
{
    if (list == NULL) 
    {
        return LIST_ERROR;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) 
    {
        return LIST_ERROR;
    }
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
    if (list->tail == NULL) 
    {
        list->tail = newNode;
    }
    list->size++;
    return LIST_SUCCESS;
}
ListResult pop_back(List* list)
{
    if (list == NULL)
    {
        return LIST_ERROR;
    }
    if (list->head == NULL)
    {
        return LIST_OUT_OF_BOUNDS;
    }
    Node* nodeToRemove = list->tail;
    if (list->size == 1)
    {
        list->head = NULL;
        list->tail = NULL;
    }
    else
    {
        Node* current = list->head;
        while (current->next != nodeToRemove)
        {
            current = current->next;
        }
        current->next = NULL;
        list->tail = current;
    }
    free(nodeToRemove);
    list->size--;
    return LIST_SUCCESS;
}
ListResult pop_front(List* list)
{
    if (list == NULL)
    {
        return LIST_ERROR;
    }
    if (list->head == NULL)
    {
        return LIST_OUT_OF_BOUNDS;
    }
    Node* nodeToRemove = list->head;
    if (list->size == 1)
    {
        list->head = NULL;
        list->tail = NULL;
    }
    else
    {
        list->head = nodeToRemove->next;
    }
    free(nodeToRemove);
    list->size--;
    return LIST_SUCCESS;
}
void* at(List* list, int index)
{
    if (list == NULL)
    {
        return NULL;
    }
    if (index <0 || index>=list->size)
    {
        return NULL;
    }
    Node* current = list->head;
    int curr = 0;
    while (curr < index)
    {
        current = current->next;
        curr++;
    }
    return current->data;
}
void* front(List* list)
{
    if (list == NULL)
    {
        return NULL;
    }
    if (list->head == NULL)
    {
        return NULL;
    }
    return list->head->data;
}
void* back(List* list)
{
    if (list == NULL)
    {
        return NULL;
    }
    if (list->tail == NULL)
    {
        return NULL;
    }
    return list->tail->data;
}
int empty(List* list)
{
    if (list == NULL) {
        return -1;
    }
    return list->size == 0;
}
ListResult clear(List* list)
{
    if (list == NULL) {
        return LIST_ERROR;
    }
    Node* current = list->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return LIST_SUCCESS;
}
int find(List* list, void* data, int (*compare)(void*, void*))
{
    if (list == NULL) {
        return -1;
    }
    Node* current = list->head;
    int index = 0;
    while (current != NULL) {
        if (compare(current->data, data) == 0) {
            return index;
        }
        current = current->next;
        index++;
    }
    return -1;
}
ListResult insertList(List* list, int index, void* data)
{
    if(list == NULL)
    {
        return LIST_ERROR;
    }
    if(index <0 || index > list->size)
    {
        return LIST_OUT_OF_BOUNDS;
    }
    if(index == 0)
    {
        return push_front(list, data);
    }
    if(index == list->size)
    {
        return push_back(list, data);
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(newNode == NULL)
    {
        return LIST_ERROR;
    }
    int currentIndex = 0;
    Node* current = list->head;
    while(currentIndex < index - 1)
    {
        current = current->next;
        currentIndex++;
    }
    newNode->data = data;
    newNode->next = current->next;
    current->next = newNode;
    list->size++;
    return LIST_SUCCESS;
}
ListResult removeList(List* list, int index)
{
    if(list == NULL)
    {
        return LIST_ERROR;
    }
    if(index <0 || index >= list->size)
    {
        return LIST_OUT_OF_BOUNDS;
    }
    if(index == 0)
    {
        return pop_front(list);
    }
    if(index == list->size - 1)
    {
        return pop_back(list);
    }
    int currentIndex = 0;
    Node* current = list->head;
    while(currentIndex < index - 1)
    {
        current = current->next;
        currentIndex++;
    }
    Node* nodeToRemove = current->next;
    current->next = nodeToRemove->next;
    free(nodeToRemove);
    list->size--;
    return LIST_SUCCESS;
}