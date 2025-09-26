#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

typedef enum operator{
	ADD,
	SUB,
	MUL,
	DIV,
	INVALID_OP
} operator;

/**
 * Converts a string to an operator if it's valid, otherwise
 * returns INVALID_OP.
 *
 * @param token	The token to convert
 * @return		An operator type, or INVALID_OP
 */
static operator as_operatortype(char *token)
{
	if (strlen(token) != 1)
		return INVALID_OP;

	switch (token[0])
	{
		case '+':
			return ADD;
		case '-':
			return SUB;
		case '/':
			return DIV;
		case 'x':
			return MUL;
		default:
			return INVALID_OP;
	}
}

/**
 * Uses the two top elements from the stack and the
 * provided operator to do the calculation. The result
 * will be added to the top of the stack for future use.
 *
 * @param s		A stack with the values to calculate
 * @param op	The operator to use for the calculation
 *
 */
static int calculate(stack *s, operator op)
{
	int num2 = stack_get(s);
	int num1 = stack_get(s);
	int result = 0;

	switch (op)
	{
		case ADD:
			result = num1 + num2;
			break;
		case SUB:
			result = num1 - num2;
			break;
		case DIV:
			result = num1 / num2;
			break;
		case MUL:
			result = num1 * num2;
			break;
		case INVALID_OP:
			fprintf(stderr, "Unexpected operator");
			return 1;
	}

	stack_add(s, result);

	return 0;
}

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s <EXPRESSION ...>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	stack *calc_stack = create_stack();
	
	for (int i = 1; i < argc; i++)
	{
		operator op = as_operatortype(argv[i]);
		if (op != INVALID_OP)
		{
			if (stack_length(calc_stack) < 2)
			{
				fprintf(stderr, "Invalid input syntax - Missing operand\n");
				exit(EXIT_FAILURE);
			}
			
			if (calculate(calc_stack, op) == 1)
			{
				stack_free(&calc_stack);
				exit(EXIT_FAILURE);
			}
		}
		else 
			stack_add(calc_stack, atoi(argv[i]));
	}

	int result = stack_get(calc_stack);
	
	if (!stack_is_empty(calc_stack))
	{
		fprintf(stderr, "Invalid input syntax - Missing operator\n");
		stack_free(&calc_stack);
		exit(EXIT_FAILURE);
	}
	printf("Result: %d\n", result);

	stack_free(&calc_stack);
	exit(EXIT_SUCCESS);
}


