#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

#define MAX_NUM_LEN 256

typedef enum operatortype{
	ADD,
	SUB,
	MUL,
	DIV,
	INVALID_OP
} operatortype;

operatortype as_operatortype(char *token)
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
		case '*':
			return MUL;
		default:
			return INVALID_OP;
	}
}

int calculate(stack *s, operatortype operator)
{
	int num1 = stack_get(s);
	int num2 = stack_get(s);
	int result = 0;

	switch (operator)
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
			fprintf(stderr, "Unexpected error");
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
		operatortype operator = as_operatortype(argv[i]);
		if (operator != INVALID_OP)
		{
			if (stack_length(calc_stack) < 2)
			{
				fprintf(stderr, "Invalid input syntax - Missing operand\n");
				exit(EXIT_FAILURE);
			}
			
			if (calculate(calc_stack, operator) == 1)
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


