#include "../header/vector.h"

int vector_is_valid(vector *vec) {
    if (!vec) return 0;
    if (vec->elementSize == 0) return 0;
    if (vec->size > vec->capacity) return 0;
    if (vec->capacity > 0 && !vec->data) return 0;

    return 1;
}

static void vector_shrink(vector *vec) {
    size_t min_cap = INITIAL_VECTOR_CAPACITY >= 4 ? INITIAL_VECTOR_CAPACITY : 4;
    if (vec->capacity <= min_cap) return;

    size_t capacity = vec->capacity / 2;
    if (capacity < min_cap) capacity = min_cap;
    if (capacity < vec->size) capacity = vec->size;
    if (capacity == vec->capacity) return;

    void *data = realloc(vec->data, capacity * vec->elementSize);
    if (data == NULL) return;

    vec->data = data;
    vec->capacity = capacity;
}

vector vector_create(size_t elementSize) {
    vector vec = {0};

    if (elementSize == 0) return vec;

    size_t cap = (INITIAL_VECTOR_CAPACITY >= 4) ? INITIAL_VECTOR_CAPACITY : 4;
    vec.data = malloc(cap * elementSize);

    if (vec.data == NULL) return vec;

    vec.capacity = cap;
    vec.size = 0;
    vec.elementSize = elementSize;

    return vec;
}

void vector_push(vector *vec, void *element) {
    if (!vector_is_valid(vec)) return;
    if (!element) return;

    if (vec->size == vec->capacity) {
        size_t capacity = vec->capacity * 2;
        void *data = realloc(vec->data, capacity * vec->elementSize);

        if (data == NULL) return;

        vec->data = data;
        vec->capacity = capacity;
    }

    void* memory = (char*)vec->data + vec->size * vec->elementSize;
    memcpy(memory, element, vec->elementSize);

    ++vec->size;
}

void vector_push_at(vector *vec, void *element, size_t index) {
    if (!vector_is_valid(vec)) return;
    if (!element) return;
    if (index > vec->size) return;

    if (vec->size == vec->capacity) {
        size_t capacity = vec->capacity * 2;
        void *data = realloc(vec->data, capacity * vec->elementSize);

        if (data == NULL) return;

        vec->data = data;
        vec->capacity = capacity;
    }
    
    char *base = (char*)vec->data;

    memmove(base + (index + 1) * vec->elementSize, base + index * vec->elementSize, (vec->size - index) * vec->elementSize);
    memcpy(base + index * vec->elementSize, element, vec->elementSize);

	++vec->size;
}

void *vector_at(vector *vec, size_t index) {
    if (!vector_is_valid(vec)) return NULL;
    if (index >= vec->size) return NULL;

    return (char *)vec->data + index * vec->elementSize;
}

void vector_pop(vector *vec) {
    if (!vector_is_valid(vec)) return;
    if (vec->size == 0) return;

    --vec->size;
}

void vector_pop_at(vector *vec, size_t index) {
    if (!vector_is_valid(vec)) return;
    if (vec->size == 0) return;
    if (index >= vec->size) return;

    char *base = (char*)vec->data;

    memmove(base + index * vec->elementSize, base + (index + 1) * vec->elementSize, (vec->size - index - 1) * vec->elementSize);

    --vec->size;
}

void vector_pop_swap_at(vector *vec, size_t index) {
    if (!vector_is_valid(vec)) return;
    if (vec->size == 0) return;
    if (index >= vec->size) return;

    size_t last = vec->size - 1;
    if (index != last) {
        char *base = (char*)vec->data;
        memcpy(base + index * vec->elementSize, base + last * vec->elementSize, vec->elementSize);
    }

    vec->size--;
}

void vector_clear(vector *vec, destructor_fn destructor) {
    if (!vector_is_valid(vec)) return;

    if (destructor) {
        for (size_t i = 0; i < vec->size; ++i) {
            void *element = (char*)vec->data + i * vec->elementSize;
            destructor(element);
        }
    }

    vec->size = 0;

    size_t cap = (INITIAL_VECTOR_CAPACITY >= 4) ? INITIAL_VECTOR_CAPACITY : 4;
    if (vec->capacity == cap) return;

    void *data = realloc(vec->data, cap * vec->elementSize);
    if (data == NULL) return;

    vec->data = data;
    vec->capacity = cap;
}

void vector_maintenance(vector *vec) {
    if (!vector_is_valid(vec)) return;

    if (vec->size < vec->capacity / 4) {
        vector_shrink(vec);
    }
}

int vector_reserve(vector *vec, size_t capacity) {
    if (!vector_is_valid(vec)) return 0;
    if (capacity <= vec->capacity) return 1;

    if (capacity > SIZE_MAX / vec->elementSize)
        return 0;

    void *data = realloc(vec->data, capacity * vec->elementSize);

    if (!data) return 0;

    vec->data = data;
    vec->capacity = capacity;

    return 1;
}

void vector_destroy(vector *vec, destructor_fn destructor) {
    if (!vec) return;

    if (destructor) {
        for (size_t i = 0; i < vec->size; ++i) {
            void *element = (char*)vec->data + i * vec->elementSize;
            destructor(element);
        }
    }

    free(vec->data);
    vec->data = NULL;
    vec->capacity = 0;
    vec->size = 0;
    vec->elementSize = 0;
}