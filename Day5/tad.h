#ifndef __TAD_H__
#define __TAD_H__

#include <stdbool.h>

typedef struct s_stack Stack;

Stack* create_stack(void);

void delete_stack(Stack ** s);

Stack* stack_push(Stack* s, int e);

bool stack_empty(const Stack* s);

Stack* stack_pop(Stack* s);

int stack_top(const Stack* s);

#endif