#ifndef VECTOR_H
#define VECTOR_H

#include <stdlib.h>
#include <string.h>

#define INITIAL_VECTOR_CAPACITY     4

typedef void (*destructor_fn)(const void *);

// last element vector.size - 1
typedef struct vector {
    void *data;                     // указател към паметта, raw memory buffer
    size_t capacity;                // колко елемента могат да се поберат в момента без преоразмеряване
    size_t size;                    // колко елемента има в момента
    size_t elementSize;             // размер на един елемент
} vector;

// returns if a vector is valid and usable
int vector_is_valid(vector *vec);
// constructs a vector with given capacity and element type size, destructor is optional - NULL, destructor for a struct
vector vector_create(size_t elementSize);
// adds element at the back of the vector memory
void vector_push(vector *vec, void *element);
// adds element at given index inside the vector memory
void vector_push_at(vector *vec, void *element, size_t index);
// returns element at given index value from a vector
void *vector_at(vector *vec, size_t index);
// removes last element from a vector
void vector_pop(vector *vec);
// removes element at given index inside the vector memory
void vector_pop_at(vector *vec, size_t index);
// replaces element with the end of the vector memory and removes the element
void vector_pop_swap_at(vector *vec, size_t index);
// erase all elements and reset the vector to initial state
void vector_clear(vector *vec, destructor_fn destructor);
// causes shrinking of the vector in order to free memory
void vector_maintenance(vector *vec);
// reserve memory for N-capacity
int vector_reserve(vector *vec, size_t capacity);
// frees the memory occupied by the vector
void vector_destroy(vector *vec, destructor_fn destructor);

#endif