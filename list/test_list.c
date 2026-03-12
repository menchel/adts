#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "list.h"

#define STRESS_OPS 100000
#define LARGE_TEST 50000

//-----------------------------------
// Helpers
//-----------------------------------

int* new_int(int x)
{
    int* p = malloc(sizeof(int));
    assert(p != NULL);
    *p = x;
    return p;
}

int int_compare(void* a, void* b)
{
    int A = *(int*)a;
    int B = *(int*)b;

    if (A == B) return 0;
    if (A < B) return -1;
    return 1;
}

void free_list_data(List* list)
{
    while (!empty(list))
    {
        void* data = front(list);
        free(data);
        pop_front(list);
    }
}

//-----------------------------------
// Basic tests
//-----------------------------------

void test_create_destroy()
{
    List* l = create();

    assert(l != NULL);
    assert(size(l) == 0);
    assert(empty(l));

    destroy(l);
}

void test_push_back_basic()
{
    List* l = create();

    push_back(l,new_int(1));
    push_back(l,new_int(2));
    push_back(l,new_int(3));

    assert(size(l)==3);
    assert(*(int*)front(l)==1);
    assert(*(int*)back(l)==3);

    free_list_data(l);
    destroy(l);
}

void test_push_front_basic()
{
    List* l = create();

    push_front(l,new_int(1));
    push_front(l,new_int(2));
    push_front(l,new_int(3));

    assert(size(l)==3);

    assert(*(int*)front(l)==3);
    assert(*(int*)back(l)==1);

    free_list_data(l);
    destroy(l);
}

//-----------------------------------
// Pop tests
//-----------------------------------

void test_pop_front()
{
    List* l = create();

    for(int i=0;i<10;i++)
        push_back(l,new_int(i));

    for(int i=0;i<10;i++)
    {
        int* v = front(l);
        assert(*v == i);

        free(v);
        pop_front(l);
    }

    assert(empty(l));

    destroy(l);
}

void test_pop_back()
{
    List* l = create();

    for(int i=0;i<10;i++)
        push_back(l,new_int(i));

    for(int i=9;i>=0;i--)
    {
        int* v = back(l);
        assert(*v == i);

        free(v);
        pop_back(l);
    }

    assert(empty(l));

    destroy(l);
}

//-----------------------------------
// Access tests
//-----------------------------------

void test_at()
{
    List* l = create();

    for(int i=0;i<20;i++)
        push_back(l,new_int(i));

    for(int i=0;i<20;i++)
        assert(*(int*)at(l,i)==i);

    free_list_data(l);
    destroy(l);
}

void test_front_back()
{
    List* l = create();

    push_back(l,new_int(10));
    push_back(l,new_int(20));

    assert(*(int*)front(l)==10);
    assert(*(int*)back(l)==20);

    free_list_data(l);
    destroy(l);
}

//-----------------------------------
// Insert tests
//-----------------------------------

void test_insert_middle()
{
    List* l = create();

    push_back(l,new_int(1));
    push_back(l,new_int(3));

    insertList(l,1,new_int(2));

    assert(*(int*)at(l,0)==1);
    assert(*(int*)at(l,1)==2);
    assert(*(int*)at(l,2)==3);

    free_list_data(l);
    destroy(l);
}

void test_insert_edges()
{
    List* l = create();

    insertList(l,0,new_int(2));
    insertList(l,0,new_int(1));
    insertList(l,2,new_int(3));

    assert(*(int*)at(l,0)==1);
    assert(*(int*)at(l,1)==2);
    assert(*(int*)at(l,2)==3);

    free_list_data(l);
    destroy(l);
}

//-----------------------------------
// Remove tests
//-----------------------------------

void test_remove_middle()
{
    List* l = create();

    for(int i=0;i<5;i++)
        push_back(l,new_int(i));

    int* removed = at(l,2);
    free(removed);
    removeList(l,2);

    assert(*(int*)at(l,0)==0);
    assert(*(int*)at(l,1)==1);
    assert(*(int*)at(l,2)==3);
    assert(*(int*)at(l,3)==4);

    free_list_data(l);
    destroy(l);
}

void test_remove_edges()
{
    List* l = create();

    for(int i=0;i<3;i++)
        push_back(l,new_int(i));

    int* a = at(l,0);
    free(a);
    removeList(l,0);

    int* b = at(l,1);
    free(b);
    removeList(l,1);

    assert(size(l)==1);
    assert(*(int*)front(l)==1);

    free_list_data(l);
    destroy(l);
}

//-----------------------------------
// Find tests
//-----------------------------------

void test_find()
{
    List* l = create();

    push_back(l,new_int(10));
    push_back(l,new_int(20));
    push_back(l,new_int(30));

    int x = 20;

    int idx = find(l,&x,int_compare);

    assert(idx == 1);

    free_list_data(l);
    destroy(l);
}

//-----------------------------------
// Clear test
//-----------------------------------

void test_clear()
{
    List* l = create();

    for(int i=0;i<100;i++)
        push_back(l,new_int(i));

    free_list_data(l);
    clear(l);

    assert(empty(l));
    assert(size(l)==0);

    destroy(l);
}

//-----------------------------------
// Large sequential test
//-----------------------------------

void test_large_sequence()
{
    List* l = create();

    for(int i=0;i<LARGE_TEST;i++)
        push_back(l,new_int(i));

    for(int i=0;i<LARGE_TEST;i++)
        assert(*(int*)at(l,i)==i);

    for(int i=0;i<LARGE_TEST;i++)
    {
        int* v = front(l);
        free(v);
        pop_front(l);
    }

    assert(empty(l));

    destroy(l);
}

//-----------------------------------
// Random stress test
//-----------------------------------

void test_random_stress()
{
    List* l = create();

    for(int i=0;i<STRESS_OPS;i++)
    {
        int op = rand()%6;

        switch(op)
        {
            case 0:
                push_back(l,new_int(rand()));
                break;

            case 1:
                push_front(l,new_int(rand()));
                break;

            case 2:
                if(!empty(l))
                {
                    int* v = front(l);
                    free(v);
                    pop_front(l);
                }
                break;

            case 3:
                if(!empty(l))
                {
                    int* v = back(l);
                    free(v);
                    pop_back(l);
                }
                break;

            case 4:
                if(size(l)>0)
                {
                    int idx = rand()%size(l);
                    at(l,idx);
                }
                break;

            case 5:
                if(size(l)>0)
                {
                    int idx = rand()%size(l);

                    int* v = at(l,idx);
                    free(v);
                    removeList(l,idx);
                }
                break;
        }
    }

    free_list_data(l);
    destroy(l);
}

//-----------------------------------
// Main
//-----------------------------------

int main()
{
    srand(0);

    test_create_destroy();

    test_push_back_basic();
    test_push_front_basic();

    test_pop_front();
    test_pop_back();

    test_at();
    test_front_back();

    test_insert_middle();
    test_insert_edges();

    test_remove_middle();
    test_remove_edges();

    test_find();

    test_clear();

    test_large_sequence();

    test_random_stress();

    printf("ALL TESTS PASSED\n");

    return 0;
}