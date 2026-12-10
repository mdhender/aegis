#include <stdio.h>
#include <version.h>


int
main(int argc, char **argv)
{
	printf("%s version %s\n", argv[0], version());
	exit(0);
}
