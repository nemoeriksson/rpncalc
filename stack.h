#pragma once

#include <stdlib.h>

typedef struct stack stack;

stack *create_stack(void);
int stack_length(stack *s);
int stack_is_empty(stack *s);
int stack_get(stack *s);
void stack_add(stack *s, int item);
void stack_free(stack **s);


