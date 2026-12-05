#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#include "tad.h"

// #define STACK_SIZE 4 part1
#define STACK_SIZE 10000


struct s_stack {
	int top;
	int stack[STACK_SIZE]; 
};

Stack* create_stack(void) {
	Stack* s = malloc(sizeof(struct s_stack));
	s->top=-1;
	return s;
}

void delete_stack(Stack ** s) {
	free (*s);
	*s = NULL;
}

Stack* stack_push(Stack* s, int e) {
	assert(s->top < STACK_SIZE);
	s->stack[++(s->top)] = e;
	return s;
}

bool stack_empty(const Stack* s) {
	return s->top == -1;
}

Stack* stack_pop(Stack* s) {
	assert(!stack_empty(s));
	--(s->top);
	return s;
}

int stack_top(const Stack* s) {
	assert(!stack_empty(s));
	return s->stack[s->top];
}

