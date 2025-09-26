#include "stack.h"

#define STACK_START_SIZE 32

typedef struct stack {
	int *values;
	int elements;
	int capacity;
} stack;

stack *create_stack(void)
{
	stack *s = malloc(sizeof(*s));
	s->elements = 0;
	s->capacity = STACK_START_SIZE;
	s->values = calloc(s->capacity, sizeof(*s->values));

	return s;
}

int stack_length(stack *s)
{
	return s->elements;
}

int stack_is_empty(stack *s)
{
	return s->elements == 0;
}

int stack_get(stack *s)
{
	if (stack_is_empty(s))
		return 0;

	s->elements--;
	return s->values[s->elements];
}

void stack_add(stack *s, int item)
{
	if (s->capacity <= s->elements+1)
		s->values = realloc(s->values, sizeof(s->values)*2);

	s->values[s->elements] = item;
	s->elements++;
}

void stack_free(stack **s)
{
	free((*s));
	*s = NULL;
}

