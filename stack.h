#pragma once

#include <stdlib.h>

typedef struct stack stack;

/**
 * Creates an empty stack.
 *
 * @return	An empty stack
 */
stack *create_stack(void);

/**
 * Gets the amount of elements in a stack.
 *
 * @param s A stack
 * @return	The length of the stack
 */
int stack_length(stack *s);

/**
 * Checks if the stack is empty.
 *
 * @param s A stack
 * @return	1 if stack is empty, else 0
 */
int stack_is_empty(stack *s);

/**
 * Gets and removed the top element from the stack.
 *
 * @param s A stack
 * @return	The element from inside the stack
 */
int stack_get(stack *s);

/**
 * Adds an element to the top of the stack.
 *
 * @param s		A stack
 * @param item The element to add
 */
void stack_add(stack *s, int item);

/**
 * Frees all dynamically allocated memory that's
 * used by a stack. Will not free any memory for
 * the elements inside the stack.
 *
 *
 * @param s	A pointer to a stack. Will be set to NULL
 */
void stack_free(stack **s);


