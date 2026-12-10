#include "var.h"

static double memory[26];


void
assign(int name, double value)
{
	if (name >= 0 && name < 26)
        	memory[name] = value;
}


double
recall(int name)
{
	if (name >= 0 && name < 26)
        	return memory[name];
	return 0;
}
