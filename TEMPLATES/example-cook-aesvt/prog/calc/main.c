#include <stdio.h>
#include <stdlib.h>


static void
usage(void)
{
        fprintf(stderr, "usage: calc [ <infile> [ <outfile> ]]\n");
        exit(1);
}


int
main(int argc, char **argv)
{
        char    *in = 0;
        char    *out = 0;
        int     j;

        for (j = 1; j < argc; ++j)
        {
                char *arg = argv[j];
                if (arg[0] == '-')
                        usage();
                if (!in)
                        in = arg;
                else if (!out)
                        out = arg;
                else
                        usage();
        }

        if (in && !freopen(in, "r", stdin))
        {
                perror(in);
                exit(1);
        }
        if (out && !freopen(out, "w", stdout))
        {
                perror(out);
                exit(1);
        }

        gram_parse();
        return 0;
}
